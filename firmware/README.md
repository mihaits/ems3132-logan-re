# Firmware images (inputs to the RE)

Untrusted third-party data, read-only. **None of these is a read of the owner's own car ECU.** The analysed image is a
free stock full image whose calibration matches the stock 1.6 8V calibration; a read of the car's own ECU still has to
be taken before any modification (see `../projects/dumper_flasher/`).

| Folder | Contents |
| --- | --- |
| `extracted/` | the three full 256 KB images; **`logan16_S110140023A_E3_full.bin` (the owner's version) is analysed in `../re/e3/`**, `logan16_S110140011A_E2_full.bin` in `../re/e2/` |
| `archives/` | the original .rar downloads of those images |
| `reference/` | three stock 32 KB calibration-only files (E2/E3/E4), used for cross-checking |


## reference/ — 32 KB calibration files

All three are free stock **32 KB calibration** files (not full flash) from reflashecu.com's free section, `https://reflashecu.com/wp-content/uploads/2023/09/<name>.bin`, downloaded 4 Dec 2026. They are untrusted data.

| File | Cal ID | Emissions | Header string | SHA-256 |
| --- | --- | --- | --- | --- |
| s110140011a_8200488276.bin | S110140011A | E2 | `...S120146075E0F0` | 67449e5c…10103d |
| s110140023a_8201010375.bin | S110140023A | E3 | `RE043043…144315AA  43` | f2cc3757…ee9ebf |
| s110140025a_8201096253.bin | S110140025A | E4 | `RE043044…168066AA  44` | 448694be…a9d73 |

- Data fills 0x0000–0x37FF (E3/E4) or 0x0000–0x2FFF (E2); the rest is erased (0xFF).
- E3 and E4 share a layout. E2 is shifted: the same structures sit about 0x1C0–0x203 bytes later, so **addresses are per-version and must be found by pattern, not copied**.
- Bytes that differ: E2 vs E3 12,211; E3 vs E4 6,999.

## extracted/ and archives/ — full 256 KB images (free, chiptuner.ru "serial firmware")

Downloaded 4 Dec 2026 from https://chiptuner.ru/content/fw_renault/ (direct links under `https://chiptuner.ru/download/serecu/renault/`). The archives are in `archives/`; the renamed images are in `extracted/`.

| Image (renamed) | Archive | SHA-256 (first 16) | Engine fit | Complete? |
| --- | --- | --- | --- | --- |
| logan16_S110140011A_E2_full.bin | logan16_s110140011a_1.rar | 3e6b1cb317de85cc | Calibration at 0x8000 is **100 % identical** to the stock 1.6 8V calibration 8200488276 | Yes: boot, vectors, immobilizer and calibration areas all present |
| logan16_S110140023A_E3_full.bin | logan16_s110140023a_1.rar | 05ace5c712f176ee | Calibration is 99.9 % identical to stock 8201010375. 26 bytes differ: the ID string, part number 8200915312 (sibling revision), 8 trim bytes and the word at **0xF7F0** (probably the calibration checksum) | Yes |
| logan16_S110140025A_E4_10168066AA_full.bin | Logan16_S110140025A.rar | 1a4d3bf5cbb38469 | Calibration **100 % identical** to stock 8201096253 | No: 0x0000–0x7FFF is blank (vectors and boot area missing; probably an OBD read) |

All three calibrations match files sold as Logan **1.6 8V (K7M)**, not the 1.4 K7J (8200488271), so the images fit the engine. The program code differs between E2, E3 and E4 (different software versions), so **offsets and patches must be redone on the car's own read**.

Hardware ID strings: E2 `S120161004A2S110140011A…` and E3 `S120161004A5S110140023A…` at 0x3F74.


## Ghidra setup (machine-specific)

- Linux (current): Ghidra 12.2 in `~/tools/ghidra_12.2_PUBLIC` with the keyhana C166 module v1.2.4 (in `Ghidra/Extensions/`) and Temurin JDK 25.0.5.1 in `~/tools/jdk-25.0.5.1+2`; project `~/tools/ghidra-projects/logan_ems3132` with programs `E2.bin` and `E3.bin`, built by `../re/tools/ghidra/run.sh --import <image> <program>`. Windows (original E2 work):

- Ghidra 12.2 in `C:\Users\mihai\tools\ghidra_12.2_PUBLIC`, with the keyhana C166 module v1.2.4 and a portable JDK 25 (`C:\Users\mihai\tools\jdk-25.0.5.1+2`, set in `support\launch.properties`).
- Project `C:\Users\mihai\tools\ghidra-projects\logan_ems3132`: E2 and E3 images, language `C166:CS:LE:16:default`, base 0x100000, set up by `SetupEMS3132.java` (copy of all Ghidra scripts in `../re/tools/ghidra/`) (segment-0 mirror, DPP values, vector labels).
- When Ghidra is started from inside the Claude app, Windows redirects AppData. Headless runs from there need `JAVA_TOOL_OPTIONS=-Dapplication.settingsdir=C:/Users/mihai/tools/ghidra-settings`. Normal launches don't.

## Place in the 256 KB flash (from public sources, not yet verified)

- 32 KB calibration is pasted at **0x8000** in the full flash dump ([chiptung.narod.ru](https://chiptung.narod.ru/logan_EMS3132.html)). So file offset X here = flash offset 0x8000 + X.
- 0x4000–0x7FFF: immobilizer and engine-sync data.
- 0x3F80: hardware ID string (E2 dumps); 0x3DA0: calibration part number; 0x8040 calibration version, 0x10040 program version ([chiptuner.ru thread](https://chiptuner.ru/forum/showthread.php?t=68992)).
- The DTC enable tables are outside the calibration, in the program area ([ecuedit](https://www.ecuedit.com/siemens-ems3132-t23308)).
- No public source gives the checksum algorithm or any map addresses.

