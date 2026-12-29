# AGENTS.md — UniXNU-opd2512

## 简体中文
- **目标硬件**：**OPPO Pad 5 Pro**（`OPD2512`，高通 `SM8850P` 第五代骁龙 8 至尊版，13.2" `3392×2400`，8/12/16 GB RAM，256/512 GB UFS 4.1）。
- **目标系统**：上游 `macos-27.3-26C5035r`（`arm64e`）。
- **同步策略（方案 B）**：本仓以姊妹机仓库 `UniXNU/UniXNU-iceland`（`OPD2513`，基线提交 `319bb6c`）作为 `upstream` remote。为保证 `git fetch upstream && git merge upstream/main` 无冲突同步，**不要随意重命名 `package/`、`patches/xnu-12377/`、`scripts/` 下的共享驱动文件名与符号**；仅在 `OPD2512` 实机验证存在硬件差异时做最小化覆盖或拆分。
- **硬件真值与安全规则**：
  - 当前 `dts/opd2512.dts`、`MemoryMapLib`、`rawdump` LBA 与部分固件哈希仍沿用 `OPD2513` 16 GB / 512 GB 基线；在 `OPD2512` 完成 Phase 0 实采（`live.dts`、`iomem.txt`、`ufs_lun_gpt.txt`、`pac_el0_probe.json`、原厂备份）前，**严禁假设 8/12 GB 或 256 GB 机型可直接启动，也严禁在 `porting.toml` 中虚报 `device-verified`**。
  - `board.toml` 默认包含 `svooc=0`；在核实 `OPD2512` 实机充电泵、OVP/OCP 阈值与 `WCD939x` 接线前不得开启 SuperVOOC 充电泵写入。
  - 实机刷写/测试前必须确认 Bootloader 解锁状态与活跃 A/B 槽位备份。
- **严禁提交二进制**：所有闭源固件、IPSW、DMG、AEA、kernelcache、`data.dbr`、编译产物与备份必须保留在 Git 之外。

## English
- Target hardware: **OPPO Pad 5 Pro** (`OPD2512`, Qualcomm `SM8850P` / Snapdragon 8 Elite Gen 5, 13.2" `3392×2400`, 8/12/16 GB RAM, 256/512 GB UFS 4.1).
- OS profile: upstream `macos-27.3-26C5035r` (`arm64e`).
- Sync strategy (Option B): tracks sister repository `UniXNU/UniXNU-iceland` (`OPD2513`, baseline `319bb6c`) as the `upstream` remote. Keep shared driver file names and symbols under `package/`, `patches/xnu-12377/`, and `scripts/` intact so `git fetch upstream && git merge upstream/main` stays clean.
- Ground truth & safety:
  - `dts/opd2512.dts`, UEFI `MemoryMapLib`, `rawdump` LBAs, and GPU/touch firmware hashes currently inherit the `OPD2513` 16 GB / 512 GB baseline. Do not boot unverified 8/12 GB or 256 GB layouts, and do not mark areas `device-verified` in `porting.toml` without actual `OPD2512` logs.
  - `board.toml` keeps `svooc=0` by default until `OPD2512` charging IC, OVP/OCP, and `WCD939x` wiring are verified from live hardware dumps.
  - Confirm bootloader unlock status and back up stock A/B partitions before flashing or modifying GPT.
- Keep all proprietary blobs, IPSWs, DMGs, kernelcaches, `data.dbr`, build outputs, and backups strictly outside Git.
