#!/usr/bin/env python3
"""Simulated K-line with the car's three diagnostic nodes, for testing the raw-cable tools without the car.

SimLine stands in for the pyserial port of a raw KKL cable (`KLineKwp(path="sim")`, logger `--port kkl:sim`):
break_condition drives the line low, write() puts bytes on it (echoed back, as the real cable does), read() returns
what the nodes answer, in real time at 10400 Bd. The wake-ups are decoded from the break edges:

| Node | Address | Wake-up | Behaviour (as measured on the car 2026-12-05..09) |
| --- | --- | --- | --- |
| engine ECU | 0x7A | 5-baud: 55 D0 8F, ~KB2, ~addr | answers in ~8 ms; accepts a request with no gap; session ends after 5 s silence or `82`; keeps its session while other nodes are addressed; `21 E1 04` repeats the E1 block every ~48 ms until `21 E1 05` (car, ddli_dump.py); it refuses a plain `21 E1` with NRC 12, as the car does (`e1_plain=True` makes it answer once) |
| UCH | 0x26 | fast init: C1 D0 8F | answers in ~30 ms; **drops its session on any frame to another node or on a 5-baud wake-up** |
| ABS | 0x01 | fast init | refuses `10 C0` (NRC 11), reads in the default session; front-right wheel drops out for 0.3 s every 4 s; drops its session like the UCH (`abs_drops`, not measured) |

Answers are plausible data only (the ECU's come from the logger's mock_ecu_data); nothing here knows the real
firmware. `node_p3_min` makes the UCH / ABS ignore a request that comes sooner than that after their last answer,
to exercise the logger's timing fallback.
"""
import math
import time

BYTE_S = 10 / 10400                  # one byte on the wire, 8N1
TESTER = 0xF1
ECU, UCH, ABS = 0x7A, 0x26, 0x01

UCH_DATA = {                         # 21 xx answers (after `61 xx`); 80 = the car's ident read 2026-12-09
    0x80: bytes.fromhex("82 00 29 63 28 09 30 30 31 01 18 52 20 07 05 22 05 00 04 00 05 25 79 45"),
    0xDC: bytes.fromhex("81 01 21 00 02 02"), 0xDD: bytes.fromhex("00 80 00 00 00 00"),
    0xDE: bytes([0] * 12 + [180] + [0] * 7), 0x94: bytes(17), 0xD0: bytes.fromhex("08 50 0c 29"), 0xD1: bytes(56),
}
ABS_DATA = {
    0x80: bytes.fromhex("77 01 05 91 38 18 30 33 37 19 05 21 81 08 6f aa 12 09 00 00 91 40 01 01"),
    0xB0: bytes.fromhex("05 05 12 ff ff ff"), 0xD1: b"\x01", 0x02: bytes.fromhex("07 66 06 72 07 71 f4"),
    0xE0: b"\x00", 0xC2: bytes([0xAF, 0x60]),
}


class Node:
    def __init__(self, addr, p2, drops, five_baud=False):
        self.addr, self.p2, self.drops, self.five_baud = addr, p2, drops, five_baud
        self.live = False
        self.t_seen = 0.0                # last frame to this node (P3max = 5 s)
        self.t_answer = 0.0

    def alive(self, now):
        if self.live and now - self.t_seen > 5.0:
            self.live = False
        return self.live


class SimLine:
    def __init__(self, ecu_data, abs_drops=True, node_p3_min=0.0, e1_plain=False):
        self.port = "sim"
        self.dtr = self.rts = False
        self.timeout = 0.02
        self.ecu_data = ecu_data         # fn(request bytes) -> answer bytes (service level)
        self.node_p3_min = node_p3_min
        self.e1_plain = e1_plain
        self.stream = None               # periodic 21 E1 04: time of the next frame
        self.nodes = {ECU: Node(ECU, 0.008, drops=False, five_baud=True), UCH: Node(UCH, 0.030, drops=True),
                      ABS: Node(ABS, 0.025, drops=abs_drops)}
        self.rx = []                     # [(time the byte is complete, byte)]
        self._brk = False
        self.edges = []                  # break edges of the current wake-up: [(t, low)]
        self.fast_pending = False
        self.wait_kb2 = None             # node waiting for ~KB2 after a 5-baud wake-up
        self.t0 = time.monotonic()

    # ---- pyserial surface used by KLineKwp
    def set_low_latency_mode(self, on):
        pass

    @property
    def in_waiting(self):
        self._pump()
        now = time.monotonic()
        return sum(1 for t, _ in self.rx if t <= now)

    def reset_input_buffer(self):
        self._decode_5baud()
        self._pump()
        now = time.monotonic()
        self.rx = [(t, b) for t, b in self.rx if t > now]

    def read(self, n=1):
        end = time.monotonic() + self.timeout
        while True:
            self._decode_5baud()
            self._pump()
            now = time.monotonic()
            ready = [x for x in self.rx[:n] if x[0] <= now]
            if ready or now >= end:
                break
            time.sleep(0.001)
        self.rx = self.rx[len(ready):]
        return bytes(b for _, b in ready)

    def close(self):
        pass

    @property
    def break_condition(self):
        return self._brk

    @break_condition.setter
    def break_condition(self, low):
        if low == self._brk:
            return
        now = time.monotonic()
        if low and (not self.edges or now - self.edges[0][0] > 2.5):   # a new wake-up starts
            self.edges = []
        self.edges.append((now, low))
        self._brk = low
        if not low and len(self.edges) == 2 and now - self.edges[0][0] < 0.1:
            self.fast_pending = True     # 25 ms low: a fast-init wake-up; StartCommunication follows
            self.edges = []

    def write(self, data):
        now = max(time.monotonic(), self.rx[-1][0] if self.rx else 0)
        for i, b in enumerate(data):     # the cable echoes every byte
            self.rx.append((now + (i + 1) * BYTE_S, b))
        t_end = now + len(data) * BYTE_S
        if self.wait_kb2 is not None and len(data) == 1:
            node, self.wait_kb2 = self.wait_kb2, None
            if data[0] == 0x8F ^ 0xFF:
                node.live, node.t_seen = True, t_end
                self._send(t_end + 0.025, bytes([node.addr ^ 0xFF]))
            return len(data)
        if len(data) < 4 or sum(data[:-1]) & 0xFF != data[-1] or data[2] != TESTER:
            return len(data)
        tgt, payload = data[1], bytes(data[3:-1])
        for a, other in self.nodes.items():          # traffic to someone else ends a dropping node's session
            if a != tgt and other.drops:
                other.live = False
        node = self.nodes.get(tgt)
        if node is None:
            return len(data)
        if self.fast_pending:
            self.fast_pending = False
            if payload == b"\x81" and not node.five_baud:
                node.live, node.t_seen = True, t_end
                self._frame(node, t_end + node.p2, bytes([0xC1, 0xD0, 0x8F]))
            return len(data)
        if not node.alive(t_end) or t_end - node.t_answer < self.node_p3_min and not node.five_baud:
            return len(data)                         # no session, or too soon: silence
        node.t_seen = t_end
        ans = self._answer(node, payload)
        if ans:
            self._frame(node, t_end + node.p2, ans)
        if payload[:1] == b"\x82":
            node.live = False
        return len(data)

    # ---- internals
    def _pump(self):
        """The ECU's periodic E1 frames: one every 48 ms (~29 ms frame + ~17 ms gap) while the stream runs."""
        now = time.monotonic()
        while self.stream is not None and self.stream <= now:
            self._frame(self.nodes[ECU], self.stream, bytes(self.ecu_data(b"\x21\xE1")))
            self.nodes[ECU].t_seen = self.stream             # the repeat keeps the session alive
            self.stream += 0.048

    def _send(self, t, data):
        for i, b in enumerate(data):
            self.rx.append((t + (i + 1) * BYTE_S, b))

    def _frame(self, node, t, data):
        f = bytes([0x80 | len(data), TESTER, node.addr]) + data
        f += bytes([sum(f) & 0xFF])
        self._send(t, f)
        node.t_answer = t + len(f) * BYTE_S

    def _decode_5baud(self):
        """A 2 s wake-up (start bit, 8 data bits LSB first, stop bit at 200 ms each) once it is complete."""
        if not self.edges or not self.edges[0][1]:
            return
        t0 = self.edges[0][0]
        now = time.monotonic()
        if now < t0 + 1.95 or self._brk:
            return
        bits = []
        for i in range(10):
            ts, low = t0 + 0.1 + 0.2 * i, False
            for t, lv in self.edges:
                if t <= ts:
                    low = lv
            bits.append(0 if low else 1)
        self.edges = []
        for n in self.nodes.values():                 # a 5-baud wake-up ends the fast-init sessions
            if n.drops:
                n.live = False
        if bits[0] != 0 or bits[9] != 1:
            return
        addr = sum(b << i for i, b in enumerate(bits[1:9]))
        node = self.nodes.get(addr)
        if node and node.five_baud:
            self._send(t0 + 2.0 + 0.03, bytes([0x55, 0xD0, 0x8F]))
            self.wait_kb2 = node

    def _answer(self, node, p):
        sid = p[0]
        if node.addr == ECU:
            if p == b"\x21\xE1" and not self.e1_plain:
                return bytes([0x7F, 0x21, 0x12])
            if p == b"\x21\xE1\x04":
                self.stream = time.monotonic() + 0.048
                return bytes(self.ecu_data(b"\x21\xE1"))
            if p == b"\x21\xE1\x05":
                self.stream = None
            return bytes(self.ecu_data(p))
        if sid == 0x10:
            return b"\x50" if node.addr == UCH else bytes([0x7F, 0x10, 0x11])
        if sid in (0x3E, 0x82):
            return bytes([sid + 0x40])
        if node.addr == ABS and p == b"\x17\xFF\x00":
            return b"\x57\x00"
        if sid == 0x21 and len(p) == 2:
            if node.addr == ABS and p[1] == 0xC0:
                return b"\x61\xC0" + self._wheels()
            table = UCH_DATA if node.addr == UCH else ABS_DATA
            if p[1] in table:
                d = table[p[1]]
                if node.addr == UCH and p[1] == 0xDC and int(time.monotonic() - self.t0) % 2:
                    d = bytes([d[0], d[1], d[2] | 0x08] + list(d[3:]))     # left indicator switch, 1 s on / off
                return bytes([0x61, p[1]]) + d
        return bytes([0x7F, sid, 0x12])

    def _wheels(self):
        k = time.monotonic() - self.t0
        v = max(0.0, 45 + 25 * math.sin(k / 6))
        w = [v * 1.002, v, v * 0.998, v * 0.999]
        if k % 4 < 0.3:
            w[1] *= 0.4                              # front-right dropout
        return b"".join(int(x * 100).to_bytes(2, "big") for x in w + [v])
