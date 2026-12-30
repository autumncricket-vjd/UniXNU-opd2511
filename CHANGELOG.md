# CHANGELOG — UniXNU-opd2511 与上游 `iceland` 同步更新日志

本文件记录 **OPPO Pad 5 Pro 国行版（`OPD2511`，海外版同平台为 `OPD2512`）** 独立设备仓与上游姊妹机仓库 [`UniXNU/UniXNU-iceland`](https://github.com/UniXNU/UniXNU-iceland)（`OPD2513` / 一加平板 3 Pro）的同步基线、已同步内容、本地差异与待同步项。

> **英文简介 / English note**: Tracks upstream `UniXNU/UniXNU-iceland` (`upstream/main`) and companion `UniXNU/uefi-iceland` (`upstream/iceland`) sync baselines, synced source changes, `OPD2511`-specific overrides (global variant: `OPD2512`), and pending upstream items.

---

## 1. 当前同步基线（截至 2026-12-29）

| 仓库 | 本地分支 / 同步点 | 上游远端（`upstream`） | 当前远端 HEAD | 状态说明 |
| --- | --- | --- | --- | --- |
| 2026-12-30 | `v2026.12.30` | `UniXNU-iceland@v2026.12.30` | 同步 UFS3、VPU `vpufix9`、DPU/DP、GPU/CPU 功耗温控、ALS、Wi-Fi/BT、Pogo 更新；移除 `PadUpdater` 并补充苹果在线服务暂不提供声明 | 保持零二进制与 `opd2511` 专属配置 | 待实机 |
| `UniXNU-opd2511` | `main`（代码已同步至 `f77b02b`） | `UniXNU/UniXNU-iceland` (`main`) | `f77b02b` | **源码已追平上游 `f77b02b`**（跳过 3 个二进制 `.icns` 图标；保留 `OPD2511` 配置、`svooc=0`、`scripts/package.sh`、`package.yml`） |
| `uefi-opd2511` | `opd2511`（分叉自 `76af4c5b`） | `UniXNU/uefi-iceland` (`iceland`) | `4972f097` | 线性落后 **1** 条待评估提交（`4972f097`：仅限 16 GB RAM，待确认实机容量后合入） |

> **分叉历史说明**：上游 `UniXNU/UniXNU-iceland` `main` 曾发生 force-push（公共祖先 `4600ec2`）。已通过检出上游 `f77b02b` 的 `package/`、`patches/`、`tools/`（跳过 `.icns`）与 `.github/workflows/cloud-build.yml` 并对齐 `board.toml`、`configs/opd2511_macos_defconfig` 完成追平。

---

## 2. `opd2511` 同步与变更记录

| 日期 | 提交 | 对应 `upstream` 基线 | 同步 / 变更内容 | 本地适配差异 / 保留项 | 真机验证 |
| --- | --- | --- | --- | --- | --- |
| 2026-12-29 | `3f0b048` | `UniXNU-iceland@319bb6c` | 初始化方案 B 独立设备仓（初版误用海外型号 `opd2512`） | `board.toml`、`[userdata]` 置 `0`、`svooc=0`、占位 UUID、`evidence/README.md`、`local.toml.example` | 待实机 |
| 2026-12-29 | `508f201` | `upstream/main` fetched -> `f77b02b` | 新增同步更新日志并记录上游 force-push 分叉 | 文档更新 | 文档更新 |
| 2026-12-29 | `810a94e` | UniXNU 社区规范对齐 | 新增 `BSD-2-Clause-Patent LICENSE`、`scripts/package.sh`、`.github/workflows/package.yml` 与 `porting.toml` `cellular` 区域 | 14 区域 CI 校验全绿 | `porting-record` 通过 |
| 2026-12-29 | `333faad` | `UniXNU-iceland@f77b02b` | **源码追平 `upstream/main`（`f77b02b`）**：同步 `package/`（含 PR #10 `pogo/`、DPU/DFPS/GPU/CPU/Touch/Power/Audio/Video/DP，移除 `music-bridge/`）、`patches/xnu-12377/`（新增 `iceland-vm16k.patch`，移除 `music-bridge-inject` 与 `vmm-hide-appleid`）、`tools/` 纯源码与 `cloud-build.yml` | 跳过 3 个 `.icns` 二进制图标并加入 `.gitignore`；移除 `vmm-hide=appleid`；启用 `ICELAND_VM16K=1`；保留 `svooc=0`、`LICENSE`、`scripts/package.sh`、`package.yml` | 待实机 |
| 2026-12-29 | *(本提交)* | 型号纠正 | **统一更名 `opd2512` → `opd2511`**（国行 OPPO Pad 5 Pro 正确型号为 `OPD2511`，67W SUPERVOOC + 67W UFCS；`OPD2512` 为海外版） | 同步重命名 GitHub 仓库、`configs/opd2511_macos_defconfig`、`dts/opd2511.dts`、`OPD2511ESP`、`package.yml`、`cloud-build.yml`、`porting.toml`、`README.md`、`AGENTS.md` 与 `uefi-opd2511` | 待实机（`porting-record` + `dtc` + `status` 校验） |

---

## 3. 已同步的上游 `UniXNU/UniXNU-iceland` 提交摘要（`4600ec2..f77b02b`）

| 日期 | 提交 | 上游变更摘要 | 同步状态 |
| --- | --- | --- | --- |
| 2026-12-28 | `f77b02b` / `8682103` / `80a1ef6` / `607a0e7` | `BSD-2-Clause-Patent LICENSE` 与 README 声明 | 已覆盖（原样 `UniXNU/LICENSE`） |
| 2026-12-28 | `688da7c` / `1def2ae` / `b4edba8` / `0ed1bbb` / `d0016a4` / `5feb3b3` / `5d8cef9` / `4acf304` | `PadUpdater` 与 `macos-26` `cloud-build.yml` | 源码已同步并适配 `opd2511`（保留本仓独立 `CHANGELOG.md`） |
| 2026-12-27 | `38dd211` / `cec0e9b` / `6d367f3` / `88c40d9` | README 与 defconfig 记录更新 | 已对齐 `opd2511_macos_defconfig` |
| 2026-12-27 | `137dee1` / `6787e6c` / `cce9804` / `b32286b` | PR #10：pogo 磁吸键盘/触控板与保护套休眠唤醒 | 源码已同步（待 `OPD2511` 实机验证） |
| 2026-12-27 | `a92e94f` | `porting.toml`: register `tools/**` under `configuration` | 已同步 |
| 2026-12-27 | `16d3851` | `tools/`: `PadMonitor` / `PadAudio` / `PadFpsHud` / `PadSwitchAndroid` | 纯源码已同步（**跳过 3 个 `.icns` 二进制图标**） |
| 2026-12-27 | `ae02a6b` | DPU 4-layer/DFPS、GPU/CPU DVFS 与温控曲线、PSCI 遥测、XNU 补丁 | 源码与补丁已同步 |
| 2026-12-22 | `ed9dc17` / `8206748` | 显示/UBWC/144Hz、Wi-Fi/BT、电源/休眠、音频/麦、相机、视频、DP、触控、ACM、USB | 源码已同步 |

---

## 4. 跳过与有意保留的差异

- **跳过二进制图标**：`tools/{PadFpsHud,PadMonitor,PadSwitchAndroid}/AppIcon.icns`（严格零二进制规范，`cloud-build.yml` 含 `[[ -f ... ]]` 保护）。
- **保留 `OPD2511` 专属文件**：`board.toml`（`name`/`kit`/`OPD2511ESP`/`svooc=0`/`[userdata]` 置 `0`）、`configs/opd2511_macos_defconfig`（占位 UUID）、`dts/opd2511.dts`（`compatible` 首项 `oppo,opd2511`，兼容 `oppo,opd2512`）、`feeds.toml`、`local.toml.example`、`proprietary-files.txt`、`porting.toml`、`README.md`、`AGENTS.md`、`CHANGELOG.md`、`evidence/README.md`。
- **保留社区规范文件**：`LICENSE`、`scripts/package.sh`（原样 `UniXNU/templates/package.sh`）、`.github/workflows/package.yml`。
- **配套 `uefi-opd2511` 待确认项**：`upstream/iceland` 提交 `4972f097`（`iceland: expose full 16GB LPDDR5X memory map regions`）尚未合入 `uefi-opd2511`。

---

## 5. 后续每次同步更新步骤

```sh
git fetch upstream
git log --date=short --format='%h | %ad | %s' f77b02b..upstream/main
git diff --stat f77b02b..upstream/main -- package patches tools .github/workflows/cloud-build.yml
python3 ../UniXNU/scripts/porting-record.py check --device .
```
