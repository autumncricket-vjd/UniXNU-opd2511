# AGENTS.md — UniXNU-opd2511

## 简体中文
- **目标硬件**：**OPPO Pad 5 Pro 国行版（`OPD2511`）**，高通 `SM8850P`（第五代骁龙 8 至尊版），13.2" `3392×2400`，8/12/16 GB RAM，256/512 GB UFS 4.1，67W SUPERVOOC + 67W UFCS（同平台海外版为 `OPD2512`）。
- **目标系统**：上游 `macos-27.3-26C5035r`（`arm64e`）。
- **同步策略（方案 B）**：本仓以姊妹机仓库 `UniXNU/UniXNU-iceland`（`OPD2513`，已追平至 `f77b02b`）作为 `upstream` remote。为保证后续同步低成本，**不要随意重命名 `package/`、`patches/xnu-12377/`、`scripts/` 下的共享驱动文件名与符号**；仅在 `OPD2511` 实机验证存在硬件差异时做最小化覆盖或拆分。
- **硬件真值与安全规则**：
  - 当前 `dts/opd2511.dts`、`MemoryMapLib`、`rawdump` LBA 与部分固件哈希仍沿用 `OPD2513` 16 GB / 512 GB 基线；在 `OPD2511` 完成 Phase 0 实采（`live.dts`、`iomem.txt`、`ufs_lun_gpt.txt`、`pac_el0_probe.json`、原厂备份）前，**严禁假设 8/12 GB 或 256 GB 机型可直接启动，也严禁在 `porting.toml` 中虚报 `device-verified`**。
  - `board.toml` 默认包含 `svooc=0`；在核实 `OPD2511` 实机充电泵、OVP/OCP 阈值与 `WCD939x` 接线前不得开启 SuperVOOC 充电泵写入。
  - 实机刷写/测试前必须确认 Bootloader 解锁状态与活跃 A/B 槽位备份。
- **严禁提交二进制**：所有闭源固件、IPSW、DMG、AEA、kernelcache、`data.dbr`、`.icns` 图标、编译产物与备份必须保留在 Git 之外。
- **社区规范与必读文档**：
  - 修改前请阅读 [UniXNU 贡献与仓库规范](https://unixnu.com/zh/contributing/repository)、[设备仓库规范](https://unixnu.com/zh/porting/device-repository)、[移植记录规范](https://unixnu.com/zh/porting/records)、[打包脚本规范](https://unixnu.com/zh/porting/packaging) 与本仓 [porting.toml](porting.toml) / [CHANGELOG.md](CHANGELOG.md)。
  - `scripts/package.sh` 为 `UniXNU/templates/package.sh` 原样副本，**严禁手工修改**（板级差异只改 `board.toml`）。
  - 涉及 GPU/显示改动时须先阅读并同步更新 [UniXNU/LLM-Docs](https://github.com/UniXNU/LLM-Docs)。
  - 提交信息遵循 `<prefix>(<area>): <subject>`（`feat` / `fix` / `docs` / `build` / `chore`）；安全漏洞（trust cache / 代码签名 / 启动策略）私下报告维护者，勿开公开 Issue。
  - 代码许可协议：`BSD-2-Clause-Patent`（见 [LICENSE](LICENSE)）。

## English
- Target hardware: **OPPO Pad 5 Pro CN (`OPD2511`)**, Qualcomm `SM8850P` / Snapdragon 8 Elite Gen 5, 13.2" `3392×2400`, 8/12/16 GB RAM, 256/512 GB UFS 4.1, 67W SUPERVOOC + 67W UFCS (global variant: `OPD2512`).
- OS profile: upstream `macos-27.3-26C5035r` (`arm64e`).
- Sync strategy (Option B): tracks sister repository `UniXNU/UniXNU-iceland` (`OPD2513`, synced to `f77b02b`) as the `upstream` remote. Keep shared driver file names and symbols under `package/`, `patches/xnu-12377/`, and `scripts/` intact.
- Ground truth & safety:
  - `dts/opd2511.dts`, UEFI `MemoryMapLib`, `rawdump` LBAs, and GPU/touch firmware hashes currently inherit the `OPD2513` 16 GB / 512 GB baseline. Do not boot unverified 8/12 GB or 256 GB layouts, and do not mark areas `device-verified` in `porting.toml` without actual `OPD2511` logs.
  - `board.toml` keeps `svooc=0` by default until `OPD2511` charging IC, OVP/OCP, and `WCD939x` wiring are verified from live hardware dumps.
  - Confirm bootloader unlock status and back up stock A/B partitions before flashing or modifying GPT.
- Keep all proprietary blobs, IPSWs, DMGs, kernelcaches, `data.dbr`, `.icns` binary icons, build outputs, and backups strictly outside Git.
- Community guidelines & required reading:
  - Read [Repository layout](https://unixnu.com/contributing/repository), [Device repository](https://unixnu.com/porting/device-repository), [Porting records](https://unixnu.com/porting/records), [Packaging](https://unixnu.com/porting/packaging), [porting.toml](porting.toml), and [CHANGELOG.md](CHANGELOG.md) before changing code.
  - `scripts/package.sh` is a verbatim copy of `UniXNU/templates/package.sh`; never edit it (put board settings in `board.toml`).
  - For GPU or display work, read and update [UniXNU/LLM-Docs](https://github.com/UniXNU/LLM-Docs) first and cross-link PRs.
  - Use conventional commit prefixes (`feat(<area>)`, `fix(<area>)`, `docs`, `build(<area>)`, `chore`). Report security issues privately.
  - License: `BSD-2-Clause-Patent` (see [LICENSE](LICENSE)).
