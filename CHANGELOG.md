# CHANGELOG — UniXNU-opd2512 与上游 `iceland` 同步更新日志

本文件记录 **OPPO Pad 5 Pro（`OPD2512`）** 独立设备仓与上游姊妹机仓库 [`UniXNU/UniXNU-iceland`](https://github.com/UniXNU/UniXNU-iceland)（`OPD2513` / 一加平板 3 Pro）的同步基线、已同步内容、本地差异与待同步项。

> **英文简介 / English note**: Tracks upstream `UniXNU/UniXNU-iceland` (`upstream/main`) and companion `UniXNU/uefi-iceland` (`upstream/iceland`) sync baselines, synced source changes, `OPD2512`-specific overrides, and pending upstream items.

---

## 1. 当前同步基线（截至 2026-12-29）

| 仓库 | 本地分支 / 同步点 | 上游远端（`upstream`） | 当前远端 HEAD | 状态说明 |
| --- | --- | --- | --- | --- |
| `UniXNU-opd2512` | `main`（代码已同步至 `f77b02b`） | `UniXNU/UniXNU-iceland` (`main`) | `f77b02b` | **源码已追平上游 `f77b02b`**（跳过 3 个二进制 `.icns` 图标；保留 `OPD2512` 配置、`svooc=0`、`scripts/package.sh`、`package.yml`） |
| `uefi-opd2512` | `opd2512`（分叉自 `76af4c5b`） | `UniXNU/uefi-iceland` (`iceland`) | `4972f097` | 线性落后 **1** 条待评估提交（`4972f097`：仅限 16 GB RAM，待确认实机容量后合入） |

> **分叉历史说明**：上游 `UniXNU/UniXNU-iceland` `main` 曾发生 force-push（公共祖先 `4600ec2`）。本次同步通过检出上游 `f77b02b` 的 `package/`、`patches/`、`tools/`（跳过 `.icns`）与 `.github/workflows/cloud-build.yml` 并手工对齐 `board.toml`、`configs/opd2512_macos_defconfig` 完成追平。

---

## 2. `opd2512` 同步操作记录

| 日期 | `opd2512` 提交 | 对应 `upstream` 基线 | 同步 / 变更内容 | `OPD2512` 本地适配差异 / 保留项 | 真机验证 |
| --- | --- | --- | --- | --- | --- |
| 2026-12-29 | `3f0b048` | `UniXNU-iceland@319bb6c` | 初始化方案 B 独立设备仓 | `board.toml` 改为 `opd2512` / `OPD2512ESP` / `[userdata]` 置 `0` / 加 `svooc=0`；`opd2512_macos_defconfig` 占位 UUID；`dts/opd2512.dts`；`evidence/README.md`；`local.toml.example` | 待实机 |
| 2026-12-29 | `508f201` | `upstream/main` fetched -> `f77b02b` | 新增本同步更新日志并记录上游 force-push 分叉 | 文档更新 | 文档更新 |
| 2026-12-29 | `810a94e` | UniXNU 社区规范对齐 | 新增 `BSD-2-Clause-Patent LICENSE`、`scripts/package.sh`、`.github/workflows/package.yml` 与 `porting.toml` `cellular` 区域 | 14 区域 CI 校验全绿 | `porting-record` 通过 |
| 2026-12-29 | *(本提交)* | `UniXNU-iceland@f77b02b` | **源码追平 `upstream/main`（`f77b02b`）**：同步 `package/`（含 PR #10 `pogo/`、DPU/DFPS/GPU/CPU/Touch/Power/Audio/Video/DP 更新，移除 `music-bridge/`）、`patches/xnu-12377/`（新增 `iceland-vm16k.patch`，移除 `iceland-music-bridge-inject.patch` 与 `iceland-vmm-hide-appleid.patch`）、`tools/`（`PadAudio`/`PadFpsHud`/`PadMonitor`/`PadSwitchAndroid`/`PadUpdater` 纯源码）与 `.github/workflows/cloud-build.yml` | **跳过 3 个二进制图标**（`tools/{PadFpsHud,PadMonitor,PadSwitchAndroid}/AppIcon.icns`，并加入 `.gitignore`）；`cloud-build.yml` 改为 `OPD2512` 标识；`board.toml` 移除 `vmm-hide=appleid` 但保留 `svooc=0` 等 `OPD2512` 专属字段；`opd2512_macos_defconfig` 新增 `CONFIG_XNU_ARM64_16K_PAGES=n`、`CONFIG_XNU_NATIVE_CS_HASH_CACHE=n`、`ICELAND_VM16K=1`（保留占位 UUID）；保留 `scripts/package.sh`、`package.yml`、`LICENSE` | 待实机（`porting-record` + `dts` + `status` 校验） |

---

## 3. 本次从上游 `f77b02b` 同步涵盖的提交（`4600ec2..f77b02b`）

| 日期 | 提交 | 上游变更摘要 | 同步状态 |
| --- | --- | --- | --- |
| 2026-12-28 | `f77b02b` | docs: note BSD-2-Clause-Patent license in README | 已覆盖 |
| 2026-12-28 | `8682103` | porting.toml: add LICENSE evidence record | 已覆盖（`opd2512` 独立记录） |
| 2026-12-28 | `80a1ef6` | LICENSE: preserve original line breaks from UniXNU BSD-2-Clause-Patent | 已覆盖（原样 `UniXNU/LICENSE`） |
| 2026-12-28 | `607a0e7` | Add BSD-2-Clause-Patent LICENSE and fix changelog timezone to CST | 已覆盖 |
| 2026-12-28 | `688da7c` | Add CHANGELOG.zh-CN.md and show Chinese changelog entries in PadUpdater | 源码已同步（保留 `opd2512` 独立 `CHANGELOG.md`） |
| 2026-12-28 | `1def2ae` | porting.toml: record PadUpdater changelog card and HUD UI refresh | 源码已同步 |
| 2026-12-28 | `b4edba8` | PadUpdater: add GitHub changelog card and 860x640 HUD frosted-glass UI | 源码已同步 |
| 2026-12-28 | `0ed1bbb` | ci(cloud-build): switch runner from macos-15 to macos-26 | 已同步并适配 `opd2512` |
| 2026-12-28 | `d0016a4` | tools(PadUpdater): add Keychain PAT, fork cloud-build trigger, and artifact download | 源码已同步 |
| 2026-12-28 | `5feb3b3` | ci(cloud-build): add fork-ready workflow_dispatch build for companion apps | 已同步并适配 `opd2512` |
| 2026-12-28 | `5d8cef9` | docs(porting): record tools/PadUpdater standalone staging updater | 源码已同步 |
| 2026-12-28 | `4acf304` | tools(PadUpdater): add standalone GitHub HTTPS staging updater (safe mode) | 源码已同步 |
| 2026-12-27 | `38dd211` / `cec0e9b` | docs: reference upstream projects in README | 文档保留 `opd2512` 结构 |
| 2026-12-27 | `137dee1` / `6787e6c` | Merge PR #10 (includes #2): pogo keyboard/trackpad, cover sleep/wake | 源码已同步（待 `OPD2512` 实机验证磁吸协议） |
| 2026-12-27 | `a92e94f` | porting: register `tools/**` under configuration area | 已同步 |
| 2026-12-27 | `6d367f3` / `88c40d9` | defconfig / README updates | 已对齐 `opd2512_macos_defconfig` |
| 2026-12-27 | `16d3851` | tools: add PadMonitor, PadAudio, PadFpsHud, and PadSwitchAndroid source | 纯源码已同步（**跳过 3 个 `.icns` 二进制图标**） |
| 2026-12-27 | `ae02a6b` | iceland: update DPU 4-layer/DFPS, GPU/CPU DVFS and thermal curves, PSCI telemetry, and XNU patches | 源码与补丁已同步 |
| 2026-12-27 | `cce9804` | iceland: coordinate pogo cover input and platform sleep wake | 源码已同步 |
| 2026-12-24 | `b32286b` | iceland: add opt-in pogo keyboard and trackpad support | 源码已同步 |
| 2026-12-22 | `ed9dc17` / `8206748` | iceland: sync OPD2513 source updates (display/UBWC/144Hz, Wi-Fi/BT, power/sleep, audio/mic, camera, video, DP, touch, ACM, USB) | 源码已同步 |

---

## 4. 跳过与有意保留的差异

- **跳过二进制图标**：`tools/PadFpsHud/AppIcon.icns`、`tools/PadMonitor/AppIcon.icns`、`tools/PadSwitchAndroid/AppIcon.icns`（严格零二进制规范；`cloud-build.yml` 含 `[[ -f ... ]]` 保护，无图标仍可正常编译打包）。
- **保留 `OPD2512` 专属文件**：`board.toml`（`name`/`kit`/`OPD2512ESP`/`svooc=0`/`[userdata]` 置 `0`）、`configs/opd2512_macos_defconfig`（占位 UUID）、`dts/opd2512.dts`、`feeds.toml`、`local.toml.example`、`proprietary-files.txt`、`porting.toml`、`README.md`、`AGENTS.md`、`CHANGELOG.md`、`evidence/README.md`。
- **保留社区规范文件**：`LICENSE`、`scripts/package.sh`（原样 `UniXNU/templates/package.sh`）、`.github/workflows/package.yml`。
- **配套 `uefi-opd2512` 待确认项**：`upstream/iceland` 提交 `4972f097`（`iceland: expose full 16GB LPDDR5X memory map regions`）尚未合入 `uefi-opd2512`。

---

## 5. 后续每次同步更新步骤

```sh
git fetch upstream
git log --date=short --format='%h | %ad | %s' f77b02b..upstream/main
git diff --stat f77b02b..upstream/main -- package patches tools .github/workflows/cloud-build.yml
# 确认无二进制（如 *.icns）后按需同步，保留 OPD2512 配置与 svooc=0
python3 ../UniXNU/scripts/porting-record.py check --device .
```
