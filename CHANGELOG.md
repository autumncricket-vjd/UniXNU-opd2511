# CHANGELOG — UniXNU-opd2512 与上游 `iceland` 同步更新日志

本文件记录 **OPPO Pad 5 Pro（`OPD2512`）** 独立设备仓与上游姊妹机仓库 [`UniXNU/UniXNU-iceland`](https://github.com/UniXNU/UniXNU-iceland)（`OPD2513` / 一加平板 3 Pro）的同步基线、已继承提交、待同步提交与 `OPD2512` 本地适配差异。

> **英文简介 / English note**: Tracks upstream `UniXNU/UniXNU-iceland` (`upstream/main`) and companion `UniXNU/uefi-iceland` (`upstream/iceland`) sync baselines, inherited commits, pending upstream commits, and `OPD2512`-specific overrides.

---

## 1. 当前同步基线（截至 2026-12-29）

| 仓库 | 本地分支 / 基线 | 上游远端（`upstream`） | 公共祖先（`merge-base`） | 当前远端 HEAD | 状态说明 |
| --- | --- | --- | --- | --- | --- |
| `UniXNU-opd2512` | `main`（分叉自 `319bb6c`） | `UniXNU/UniXNU-iceland` (`main`) | `4600ec2` | `f77b02b` | 上游 `main` 曾发生 force-push（历史已整理压缩），领先/分叉 **25** 条待评估同步提交 |
| `uefi-opd2512` | `opd2512`（分叉自 `76af4c5b`） | `UniXNU/uefi-iceland` (`iceland`) | `76af4c5b` | `4972f097` | 线性落后 **1** 条待评估提交（见 `uefi-opd2512` 的 `Platforms/OPPO/opd2512Pkg/CHANGELOG.md`） |

> **分叉提示**：`UniXNU-opd2512` 从本地 `319bb6c` 分叉（含 `4600ec2..319bb6c` 共 32 条提交），而上游 `UniXNU/UniXNU-iceland` `main` 已重写历史至 `f77b02b`。后续同步请先 `git fetch upstream` 并结合 `git diff 319bb6c..upstream/main` 按需合入或 cherry-pick，切勿盲目覆盖 `board.toml`、`configs/opd2512_macos_defconfig`、`dts/opd2512.dts`、`porting.toml` 与 `svooc=0` 安全默认项。

---

## 2. `opd2512` 同步操作记录

| 日期 | `opd2512` 提交 | 对应 `upstream` 基线 / 范围 | 同步 / 变更内容 | `OPD2512` 本地适配差异 | 真机验证 |
| --- | --- | --- | --- | --- | --- |
| 2026-12-29 | `3f0b048` | `UniXNU-iceland@319bb6c` | 初始化方案 B 独立设备仓（保留完整 Git 历史与 `package/`、`patches/xnu-12377/`、`scripts/` 结构） | `board.toml` 改为 `opd2512` / `OPD2512ESP` / `[userdata]` 置 `0` / 加 `svooc=0`；`configs/opd2512_macos_defconfig` 占位 UUID；`dts/opd2512.dts` 改型号与 `compatible`；清理 `OPD2513` 日志并新增 `evidence/README.md`、`local.toml.example`；`porting.toml` 如实设为 `implemented` | 待实机（`porting-record` CI 已通过） |
| 2026-12-29 | *(本提交)* | `upstream/main` fetched -> `f77b02b` | 新增本同步更新日志并记录上游 `UniXNU-iceland` force-push 分叉及 25 条待同步提交（未修改驱动代码） | 仅新增 `CHANGELOG.md` 并更新 `README.md` 链接 | 文档更新 |

---

## 3. 待同步：上游 `UniXNU/UniXNU-iceland` 新增提交（`4600ec2..f77b02b`，未合入）

以下 25 条提交来自 `2026-12-29` `git fetch upstream` 实测；注意 `8206748` / `ae02a6b` 为上游整理压缩后的大提交，可能与本地 `319bb6c` 存在部分重叠：

| 日期 | 提交 | 上游变更摘要 | 状态 |
| --- | --- | --- | --- |
| 2026-12-28 | `f77b02b` | docs: note BSD-2-Clause-Patent license in README | 待同步 |
| 2026-12-28 | `8682103` | porting.toml: add LICENSE evidence record | 待同步 |
| 2026-12-28 | `80a1ef6` | LICENSE: preserve original line breaks from UniXNU BSD-2-Clause-Patent | 待同步 |
| 2026-12-28 | `607a0e7` | Add BSD-2-Clause-Patent LICENSE and fix changelog timezone to CST | 待同步 |
| 2026-12-28 | `688da7c` | Add CHANGELOG.zh-CN.md and show Chinese changelog entries in PadUpdater | 待同步 |
| 2026-12-28 | `1def2ae` | porting.toml: record PadUpdater changelog card and HUD UI refresh | 待同步 |
| 2026-12-28 | `b4edba8` | PadUpdater: add GitHub changelog card and 860x640 HUD frosted-glass UI | 待同步 |
| 2026-12-28 | `0ed1bbb` | ci(cloud-build): switch runner from macos-15 to macos-26 | 待同步 |
| 2026-12-28 | `d0016a4` | tools(PadUpdater): add Keychain PAT, fork cloud-build trigger, and artifact download | 待同步 |
| 2026-12-28 | `5feb3b3` | ci(cloud-build): add fork-ready workflow_dispatch build for companion apps | 待同步 |
| 2026-12-28 | `5d8cef9` | docs(porting): record tools/PadUpdater standalone staging updater | 待同步 |
| 2026-12-28 | `4acf304` | tools(PadUpdater): add standalone GitHub HTTPS staging updater (safe mode) | 待同步 |
| 2026-12-27 | `38dd211` | docs: add GitHub handles for referenced and upstream projects in README | 待同步 |
| 2026-12-27 | `cec0e9b` | docs: summarize roles of referenced and upstream projects in README | 待同步 |
| 2026-12-27 | `137dee1` | porting: record PR #10 display build compatibility update | 待同步 |
| 2026-12-27 | `6787e6c` | Merge PR #10 (includes #2): pogo keyboard/trackpad, cover sleep/wake, and acknowledgements | 待评估合入（需确认 `OPD2512` 磁吸键盘协议一致） |
| 2026-12-27 | `a92e94f` | porting: register tools/** under configuration area | 待同步 |
| 2026-12-27 | `6d367f3` | porting,tools: update defconfig record and remove hardcoded helper path | 待同步 |
| 2026-12-27 | `88c40d9` | docs: add installation guide and update recent changes in README | 待同步 |
| 2026-12-27 | `16d3851` | tools: add PadMonitor, PadAudio, PadFpsHud, and PadSwitchAndroid source | 待同步 |
| 2026-12-27 | `ae02a6b` | iceland: update DPU 4-layer/DFPS, GPU/CPU DVFS and thermal curves, PSCI telemetry, and XNU patches | 待与 `319bb6c` 做 diff 比对 |
| 2026-12-27 | `cce9804` | iceland: coordinate pogo cover input and platform sleep wake | 待评估合入 |
| 2026-12-24 | `b32286b` | iceland: add opt-in pogo keyboard and trackpad support | 待评估合入 |
| 2026-12-22 | `ed9dc17` | docs(readme): update bilingual README with UBWC 6.0, 144Hz DFPS, DP, camera, video, mic, sleep, ACM, and Wi-Fi/BT updates | 待参考 |
| 2026-12-22 | `8206748` | iceland: sync OPD2513 source updates (display/UBWC/144Hz, Wi-Fi/BT, power/sleep, audio/mic, camera, video, DP, touch, ACM, USB) | 待与 `319bb6c` 做 diff 比对 |

---

## 4. 已继承基线：本地分叉点 `319bb6c` 前的上游 `iceland` 提交（`4600ec2..319bb6c`，共 32 条）

| 日期 | 提交 | 变更摘要 |
| --- | --- | --- |
| 2026-12-26 | `319bb6c` | power(iceland): align SM8850P 3nm GPU die thermal curve (94/97/101C) while preserving battery limits |
| 2026-12-25 | `943162e` | power(iceland): prevent migrating single-thread CPU DVFS/BW drop via cluster sumUtil and 500ms hold |
| 2026-12-25 | `c0de4c7` | power(iceland): smooth SM8850P 3nm CPU thermal curve and extend GPU DCVS burst/idle hold |
| 2026-12-24 | `81b3e03` | power(iceland): apply balanced CPU/GPU thermal guard, OPP discovery, and 144Hz floor tuning |
| 2026-12-24 | `d5bb14b` | xnu(iceland): add CCIDX cache info, P-cluster preference, and ARMv8 crypto ext patches |
| 2026-12-21 | `1679774` | display(ubwc): re-enable per-surface E1 fence query for UBWC 6.0 slots |
| 2026-12-21 | `10b6870` | display(dfps): add live 120/144 Hz dual-DSI DFPS with PROG_FETCH_START recalculation |
| 2026-12-21 | `c2eed42` | display(ubwc): wait on global GPU fence for owned UBWC companion BOs |
| 2026-12-21 | `1c4d777` | wifi(iceland): restore WPA2-PSK PMK derivation and fix boot guard toggle lockout |
| 2026-12-21 | `596cea9` | display(dpu): add Phase 2b WindowServer UBWC 6.0 direct scanout (default OFF) |
| 2026-12-21 | `498604a` | display(dpu): support REC0 OP_MODE override in live UBWC test and verify FLIP_UD=0x4000 |
| 2026-12-21 | `b581fee` | display(dpu): add Phase 2a live GPU UBWC 6.0 test hook and verify 0x103e |
| 2026-12-21 | `6d26c0e` | display(dpu): add read-only UBWC 6.0 snapshot and dpu-ubwc=1/2 static selftest |
| 2026-12-20 | `0e5e392` | power(cpufreq): tighten thermal hysteresis and cap boot boost to curb transient spikes |
| 2026-12-20 | `4773c63` | power(cpufreq,sleep): park CPU clocks on sleep, remove blind wake boost, and tighten thermal clamp |
| 2026-12-20 | `0201041` | bluetooth: tune BLE connection interval and UART RX latency for smoother HID mouse |
| 2026-12-19 | `0930659` | feat(power,touch,music): screen-off SuperVOOC 67W standby, cap non-VOOC probes to 2 tries, 120Hz touch MOVE dedup/pacing, and AM sleep-wake recovery |
| 2026-12-19 | `aa2c1e2` | feat(music,audio): fix multi-device conflict, restore animated blurred lyrics backdrop, and boost 6-speaker bass |
| 2026-12-18 | `01c73d1` | feat(music): add in-process Widevine EME+MSE playback bridge for macOS 27.3 |
| 2026-12-18 | `454c75e` | iceland: fix touch drag cutout threshold and speed up Wi-Fi Normal-NC DMA sync |
| 2026-12-18 | `bfb161f` | iceland: fix AppCryptex/Chrome internal storage, shutdown watchdog, and UI GPU/CPU DVFS |
| 2026-12-17 | `15a70c2` | Fix Wi-Fi WPA3-SAE passphrase passthrough, RX stall watchdog, and periodic Wi-Fi diagnostics |
| 2026-12-17 | `d10f2a0` | Add full 5 GHz UNII-2A/2C DFS channels and 40/80 MHz channel info to IcelandWifiNet |
| 2026-12-17 | `cc9c149` | Drop AppleTopCaseDriverV2/IcelandMtpDevice to fix IOPMrootDomain sleep/wake and reboot stalls |
| 2026-12-17 | `8730fcf` | Revert ath12k section rewrite; place DP timing tables in `__DATA,__const` and trim Wave 2 log strings |
| 2026-12-17 | `7807d05` | Port touch noise filter, macOS thermal pressure/LPM, and BLE link-ready assist |
| 2026-12-17 | `c364ced` | feat(prelink): include AppleTopCaseDriverV2 for IcelandMtpDevice trackpad matching |
| 2026-12-17 | `8ec7235` | fix(patch): correct hunk line count in iceland-vmm-hide-appleid.patch |
| 2026-12-17 | `2c3691a` | feat(iceland): port read-only SysCfg service and MTCompactV7 2+ finger trackpad gestures |
| 2026-12-17 | `64179fa` | chore(iceland): checkpoint pre-porting state (67W SVOOC, DP, camera, video, mic, sleep, ACM, shutdown/sysctl fixes) |
| 2026-12-08 | `8517ba1` | SM8850P |
| 2026-12-08 | `6f2b2c7` | SM8850P |

---

## 5. 后续每次同步更新步骤

```sh
git fetch upstream
git log --date=short --format='%h | %ad | %s' HEAD..upstream/main
git diff --stat 319bb6c..upstream/main
# 确认差异后按需 merge / cherry-pick，保留 svooc=0、OPD2512 配置与 DTS
python3 ../UniXNU/scripts/porting-record.py check --device .
```

每次同步完成后，请在**第 2 节表格顶部**新增一行（注明日期、本地提交、`upstream` SHA 范围、冲突/本地保留项及真机验证状态），并同步更新**第 1 节基线**与**第 3 节待同步列表**。
