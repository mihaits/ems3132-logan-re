"""Calibration catalog for the tuner app: every table and scalar the E2 code reads, with names, notes and scaling,
read from and written to a 256 KB image of the car.

Sources (nothing is guessed here):
  re/e2/tables/tables.json   266 tables found by following the code (type, cell size, axes, inputs, call sites)
  re/e2/tables/TABLES.md     index rows: group name, confidence, notes
  re/e2/tables/scalars.json  1388 scalar constants the code reads directly (cal offset, width)
  re/e2/tables/doc_notes.json  input variables (RAM) and their meaning
  re/e2/tables/units.json    value scaling, computed axis inputs and purpose of every table, traced from the code
  re/e2/names/merged.tsv     names and descriptions of calibration addresses
Addresses are E2 (the car's code). File offset = 0x8000 + cal offset. Only bytes inside cal 0x0000-0x7FEF can be
edited (0x7FE0-0x7FE1 is the CRC stamp, recomputed on save; 0x7FF0-0x7FFF belongs to the boot loader).
"""
import json
import os
import re

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
TABLES = os.path.join(ROOT, "re", "e2", "tables")
CAL = 0x8000
EDIT_LO, EDIT_HI = 0x8000, 0xFFE0          # editable file range [lo, hi); the cal stamp and boot flags follow

# physical scaling: phys = raw * scale + offset (signed: raw - 128 first). Sources: re/e2/FIRMWARE.md §6
# (deg BTDC = 0.375 raw - 23, high step / med offset), TABLES.md input table (RPM forms, high).
SPARK = {"scale": 0.375, "offset": -23.0, "unit": "deg BTDC", "dp": 2}
SIGNED = {"kind": "s128", "scale": 1.0, "offset": 0.0, "unit": "signed", "dp": 0}
RPM = {"scale": 1.0, "offset": 0.0, "unit": "rpm", "dp": 0}
MAP_KPA = {"scale": 92 / 256, "offset": 10.0, "unit": "kPa", "dp": 0}
DEG_C = {"scale": 0.625, "offset": -40.0, "unit": "°C", "dp": 0}
AXIS_CONV = {
    "0xe43e": {"scale": 0.125, "offset": 0.0, "unit": "rpm", "dp": 0},
    "0xe438": RPM,
    "0xe169": {"scale": 32.0, "offset": 0.0, "unit": "rpm", "dp": 0},
    "0xe16a": {"scale": 16.0, "offset": 800.0, "unit": "rpm", "dp": 0},
    "0xe232": {"scale": 32 / 3, "offset": 640.0, "unit": "rpm", "dp": 0},       # clamp(3 rpm/32 - 60)
    # MAP: raw ADC/4 bytes; kPa = raw*92/256 + 10 is the ECU's own OBD PID 0x0B conversion (FIRMWARE §8.2: high that
    # the ECU reports this, physical sensor accuracy is §18 item 1)
    "0xe26c": MAP_KPA, "0xf76d": MAP_KPA, "0xe164": MAP_KPA,
    # coolant / IAT: °C = 0.625 raw - 40 (FIRMWARE §8.2, med-high: OBD PIDs 0x05/0x0F use it)
    "0xe225": DEG_C, "0xe224": DEG_C, "0xe1e3": DEG_C,
    "0xe2bf": {"scale": 0.3125, "offset": -20.0, "unit": "°C", "dp": 0},        # clamp(2 E1E3 - 64)
}
GROUPS = [  # (name prefix, group)
    ("ign_base", "Spark: base maps"), ("ign_", "Spark: corrections"), ("dwell", "Spark: dwell"),
    ("knock", "Knock"), ("fuel_cut", "Limiters and fuel cut"), ("fuel_revlim", "Limiters and fuel cut"),
    ("fuel_", "Fuel"), ("inj", "Fuel"), ("lam", "Lambda"), ("o2", "Lambda"), ("idle", "Idle"), ("isc", "Idle"),
    ("stepper", "Idle"), ("crank", "Start and crank"), ("start", "Start and crank"), ("vss", "Vehicle speed"),
    ("sens_", "Sensors"), ("extmod", "Torque (CAN)"), ("out_heater", "Heater / aux"), ("aux_", "Heater / aux"),
    ("knk", "Knock"), ("misf", "Diagnostics"), ("monitor", "Diagnostics"), ("cat", "Catalyst"), ("ac_", "A/C"), ("fan", "Cooling fan"), ("cool", "Temperatures"), ("iat", "Temperatures"),
    ("tps", "Throttle"), ("thr", "Throttle"), ("obd", "Diagnostics"), ("diag", "Diagnostics"), ("dtc", "Diagnostics"),
    ("cks", "Checksums"), ("immo", "Immobilizer"), ("can", "CAN"), ("kline", "K-line"), ("canister", "Purge"),
    ("purge", "Purge"), ("cat", "Catalyst"), ("torq", "Torque"), ("airflow", "Air model"), ("air", "Air model"),
    ("map_", "Air model"), ("load", "Air model"), ("batt", "Battery"), ("os_", "System"), ("cal_", "System"),
]
# Scalars worth a shortcut (cal offset: (label, conv)), from re/e2/FIRMWARE.md §7 and projects/two_step/README.md §2
FAVOURITES = {
    0x2744: ("Rev limit (normal)", RPM), 0x2746: ("Rev limit (warm path A)", RPM),
    0x2748: ("Rev limit (warm path B)", RPM), 0x2742: ("Second rev limit (FD50.0, two-step)", RPM),
    0x274A: ("Rev limit hysteresis", RPM), 0x23E2: ("Spark-cut limit (two-step --cut spark)", RPM),
    0x033A: ("Option byte (bit 7 = second limit enabled)", None),
    0x22ED: ("Two-step: N/V ratio to set (0xFE = stopped only)", None),
    0x22EE: ("Two-step: N/V ratio to keep", None),
}
FAV_TABLES = {"039c": "Base spark map", "086f": "Fuel / load map", "07bb": "Spark map under FD50.0 (two-step)",
              "0722": "Coolant spark correction", "066c": "Spark: RPM correction", "0b7a": "Full-load threshold"}
_cache = {}


def group_of(name):
    for p, g in GROUPS:
        if name.startswith(p):
            return g
    return "Unidentified" if name.startswith("unident") or name.startswith("cal_0x") else "Other"


def _names():
    out = {}
    for line in open(os.path.join(ROOT, "re", "e2", "names", "merged.tsv")):
        f = line.rstrip("\n").split("\t")
        if len(f) >= 4 and f[0] == "cal":
            out[int(f[1], 16)] = (f[2], f[3])
    return out


def _index_rows():
    """TABLES.md table index: cal addr -> (name, conf, notes)."""
    out = {}
    for line in open(os.path.join(TABLES, "TABLES.md")):
        if not line.startswith("| [0x"):
            continue
        f = [x.strip() for x in line.strip().strip("|").split("|")]
        m = re.match(r"\[0x([0-9A-Fa-f]+)\]", f[0])
        nm = re.match(r"`([^`]+)` \((\w+)\)", f[7])
        out[int(m.group(1), 16)] = (nm.group(1) if nm else "", nm.group(2) if nm else "low", f[8] if len(f) > 8 else "")
    return out


def _conv(u):
    """units.json scaling -> app conversion {kind, scale, offset, unit, dp}"""
    if not u or u.get("scale") is None:
        return None
    return {"kind": u.get("kind", "u"), "scale": float(u["scale"]), "offset": float(u.get("offset") or 0),
            "unit": u.get("unit") or "", "dp": int(u.get("dp") if u.get("dp") is not None else 2)}


def _axis(ax, vars_, traced=None):
    if not ax:
        return None
    kind = ax.get("kind", "equidistant")
    inp = ax.get("input", "")
    label = vars_.get(inp, [inp])[0] if inp in vars_ else ("computed (%s)" % inp if inp else "")
    conv = AXIS_CONV.get(inp)
    if traced:                                      # computed / unnamed input resolved in units.json
        label = traced.get("desc") or label
        conv = _conv(traced) or conv
    a = {"len": len(ax["points"]), "input": inp, "label": label, "conv": conv}
    if kind in ("w", "b"):
        a.update(kind="bp_" + kind, off=ax["flash"])
    else:
        a.update(kind="eq", points=ax["points"])
    return a


def catalog():
    """JSON-able catalog: {"tables": [...], "scalars": [...]}."""
    if "cat" in _cache:
        return _cache["cat"]
    tj = json.load(open(os.path.join(TABLES, "tables.json")))["tables"]
    notes = json.load(open(os.path.join(TABLES, "doc_notes.json")))
    vars_ = notes["vars"]
    names, idx = _names(), _index_rows()
    up = os.path.join(TABLES, "units.json")
    units = json.load(open(up, encoding="utf-8"))["tables"] if os.path.exists(up) else {}
    tables, in_table = [], set()
    for key, t in sorted(tj.items()):
        cal = int(key, 16)
        inm, conf, note = idx.get(cal, ("", "low", ""))
        nm = names.get(cal, ("", ""))[0] or inm or "unidentified_%04x" % cal     # names list first: TABLES.md lags
        u = units.get(key) or {}
        row, col = _axis(t["row_axis"], vars_, u.get("row_input")), _axis(t["col_axis"], vars_, u.get("col_input"))
        rows, cols = (row["len"] if row else 1), (col["len"] if col else 1)
        w = 2 if t["cell"] == "word" else 1
        off = t["flash"]
        n = rows * cols * w
        conv = _conv(u.get("value")) or (SPARK if nm.startswith("ign_base_map") else
                                         SIGNED if "value-128" in note or "(value - 128)" in note else None)
        tables.append({"id": key, "cal": cal, "off": off, "name": nm, "title": FAV_TABLES.get(key, ""),
                       "group": group_of(nm), "fav": key in FAV_TABLES, "conf": conf, "notes": note,
                       "type": t["type"], "word": w == 2, "rows": rows, "cols": cols, "row_axis": row,
                       "col_axis": col, "conv": conv, "editable": EDIT_LO <= off and off + n <= EDIT_HI,
                       "what": u.get("desc", ""), "value_note": u.get("value_note", ""),
                       "unit_conf": u.get("conf", ""), "evidence": u.get("evidence", ""),
                       "functions": t.get("functions", [])})
        in_table.update(range(off, off + n))
    scalars = []
    for s in json.load(open(os.path.join(TABLES, "scalars.json"))):
        off = CAL + s["cal"]
        nm, desc = names.get(s["cal"], ("", ""))
        fav = FAVOURITES.get(s["cal"])
        scalars.append({"cal": s["cal"], "off": off, "word": s["width"] == 2, "name": nm or "cal_%04x" % s["cal"],
                        "title": fav[0] if fav else "", "fav": bool(fav), "desc": desc,
                        "group": group_of(nm) if nm else "Unnamed", "conv": fav[1] if fav else None,
                        "functions": s.get("functions", [])[:6],
                        "editable": EDIT_LO <= off and off + s["width"] <= EDIT_HI and off not in in_table})
    _cache["cat"] = {"tables": tables, "scalars": scalars}
    return _cache["cat"]


def _rd(img, off, word):
    return img[off] | img[off + 1] << 8 if word else img[off]


def values(img):
    """Current raw values of every table (data and breakpoint axes) and scalar in img."""
    cat = catalog()
    out = {"tables": {}, "scalars": {}}
    for t in cat["tables"]:
        w = 2 if t["word"] else 1
        data = [_rd(img, t["off"] + i * w, t["word"]) for i in range(t["rows"] * t["cols"])]
        axes = []
        for ax in (t["row_axis"], t["col_axis"]):
            if not ax:
                axes.append(None)
            elif ax["kind"] == "eq":
                axes.append(ax["points"])
            elif ax["kind"] == "bp_w":
                axes.append([_rd(img, ax["off"] + 2 + 2 * i, True) for i in range(ax["len"])])
            else:
                axes.append([img[ax["off"] + 1 + i] for i in range(ax["len"])])
        out["tables"][t["id"]] = {"data": data, "row": axes[0], "col": axes[1]}
    for s in cat["scalars"]:
        out["scalars"]["%04x" % s["cal"]] = _rd(img, s["off"], s["word"])
    return out


def apply_edits(img, edits):
    """edits: [{"off": file offset, "bytes": [..]}]. Checks the editable range; returns the list of touched offsets."""
    touched = []
    for e in edits:
        off, b = int(e["off"]), bytes(int(x) & 0xFF for x in e["bytes"])
        if not (EDIT_LO <= off and off + len(b) <= EDIT_HI):
            raise ValueError("offset 0x%05X outside the editable calibration (cal 0x0000-0x7FDF)" % off)
        img[off:off + len(b)] = b
        touched += range(off, off + len(b))
    return touched


def describe_diff(a, b):
    """Which catalog items differ between images a and b (calibration only): [{kind, id, name, cells}]."""
    cat = catalog()
    diff = {o for o in range(EDIT_LO, 0x10000) if a[o] != b[o]}
    out, seen = [], set()
    for t in cat["tables"]:
        w = 2 if t["word"] else 1
        r = set(range(t["off"], t["off"] + t["rows"] * t["cols"] * w)) & diff
        if r:
            out.append({"kind": "table", "id": t["id"], "name": t["title"] or t["name"], "cells": len(r) // w or 1})
            seen |= r
    for s in cat["scalars"]:
        r = set(range(s["off"], s["off"] + (2 if s["word"] else 1))) & diff
        if r - seen:
            out.append({"kind": "scalar", "id": "%04x" % s["cal"], "name": s["title"] or s["name"], "cells": 1})
            seen |= r
    stamp = {0xFFE0, 0xFFE1} & diff
    if stamp:
        out.append({"kind": "stamp", "id": "", "name": "calibration CRC stamp (recomputed)", "cells": 1})
    rest = sorted(diff - seen - stamp)
    if rest:
        out.append({"kind": "bytes", "id": "", "name": "bytes outside the catalog", "cells": len(rest),
                    "offsets": ["cal 0x%04X" % (o - CAL) for o in rest[:12]]})
    return out
