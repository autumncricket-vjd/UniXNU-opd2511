# SPDX-License-Identifier: BSD-2-Clause-Patent
"""Build helper for OnePlus Pad 3 Pro (OPD2513) SM8850P Wi-Fi (Phase 1-3: PCIe0 + WCN7860 + SMMU + Ath12kWifi + en0)."""
import os
import struct
from pathlib import Path


def _relocate_text_const(src: Path, dst: Path) -> bool:
    """Copy a Mach-O 64-bit relocatable object, moving (__TEXT, __const) -> (__DATA, __const)
    so large Wi-Fi lookup tables do not crowd the fixed __PRELINK_TEXT hole."""
    data = bytearray(src.read_bytes())
    moved = False
    if len(data) >= 32:
        magic, _, _, _, ncmds, _, _, _ = struct.unpack_from('<8I', data, 0)
        if magic == 0xfeedfacf:
            off = 32
            for _ in range(ncmds):
                if off + 8 > len(data):
                    break
                cmd, cmdsize = struct.unpack_from('<2I', data, off)
                if cmd == 0x19 and off + 72 <= len(data):  # LC_SEGMENT_64
                    nsects = struct.unpack_from('<I', data, off + 64)[0]
                    for s in range(nsects):
                        so = off + 72 + s * 80
                        if so + 32 > len(data):
                            break
                        sect = data[so:so + 16].rstrip(b'\0')
                        seg = data[so + 16:so + 32].rstrip(b'\0')
                        if seg == b'__TEXT' and sect == b'__const':
                            data[so + 16:so + 32] = b'__DATA'.ljust(16, b'\0')
                            moved = True
                if cmdsize == 0:
                    break
                off += cmdsize
    dst.write_bytes(data)
    return moved


def build_wifi_objects(*, pkg: Path, out: Path, compile_c, compile_cpp):
    _ = compile_c
    wifi_dir = pkg / 'wifi'
    wifi_out = out / 'wifi'
    wifi_out.mkdir(parents=True, exist_ok=True)
    ath_stage = wifi_out / 'ath12k'
    ath_stage.mkdir(parents=True, exist_ok=True)

    ws_root = pkg.parents[2]
    sheng_pkg = ws_root / 'checkouts/UniXNU-sheng/package'
    ath_inc = ws_root / 'checkouts/UniXNU-sheng/drivers/Ath12kWifi/include'
    ath_env = os.environ.get('ICELAND_ATH12K_OBJS_DIR')
    if ath_env:
        ath_objs_dir = Path(ath_env)
    else:
        cand = next((p / 'ath12k-wifi-macos27' for p in out.parents if (p / 'ath12k-wifi-macos27').is_dir()), None)
        default_out = Path(os.environ.get('UNIXNU_OUT', str(Path.home() / 'unixnu-out')))
        ath_objs_dir = cand if cand is not None else (default_out / 'iceland/ath12k-wifi-macos27')
    raw_ath_objs = sorted(ath_objs_dir.glob('*.o'))
    assert raw_ath_objs, f'Missing compiled Ath12kWifi objects in {ath_objs_dir}'

    ath_objs = []
    moved_n = 0
    for src in raw_ath_objs:
        dst = ath_stage / src.name
        if _relocate_text_const(src, dst):
            moved_n += 1
        ath_objs.append(dst)

    inc_flags = ('-DXNU_TARGET_OS_OSX=1', '-I', str(wifi_dir), '-I', str(sheng_pkg), '-I', str(ath_inc))
    runtime_o = wifi_out / 'IcelandWifiRuntime.o'
    net_o = wifi_out / 'IcelandWifiNet.o'
    compile_cpp(wifi_dir / 'IcelandWifiRuntime.cpp', runtime_o, inc_flags)
    compile_cpp(wifi_dir / 'IcelandWifiNet.cpp', net_o, inc_flags)
    print(f'SUCCESS IcelandWifi Phase 1-3 PCIe0+WCN7860+SMMU+Ath12kWifi+IcelandWifiNet (26C5035r): {2 + len(ath_objs)} objects ({moved_n} __const relocated)')
    return [runtime_o, net_o, *ath_objs]
