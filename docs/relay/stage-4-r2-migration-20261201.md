# 阶段 4「R2 对象体核对与搬运」· 搬运与回滚方案（正式落文档）

> 接力链第 4 代（2026-12-01）阶段 4。本文件 = handoff `## AT.4` 的正式落地版（设计来源：第 3 代链阶段 4 停链环 `## AT.4` / `## AT.5`）。
> 执行会话 = `mvs_5fcaaf57353e4b25ae85046162b5a904`（relay-04of06）。主工具 = `reports\relay-stage4-r2\stage4-r2.ps1`（四模式 recon / migrate / verify / rollback）。
> 阶段判据（`docs\plan-relay.md` §2 阶段 4，逐字）：**逐 key 存在性核对 + 可解密回读；缺项清单落盘；R2 与 ECS 两端 key 集合差分 = 0（缺项以清单形式留证，不静默补写）**。

## 0. 授权边界（先划清，再动手）

| 动作 | 授权 | 依据 |
|---|---|---|
| 生产 D1 只读回读（`sync_buckets` / `sync_items`） | **已授权** | 本批红线：生产 D1/R2/Cloudflare 默认只读 |
| 生产 R2 只读取回（`wrangler r2 object get --remote`） | **已授权** | 同上 |
| ECS 对象目录 **写入** `/var/lib/fluxing-sync/objects` | **已授权（明文）** | `docs\plan-relay.md` §2 阶段 4 目标「核对…内容未核对 / 未搬运 ⇒ 切读必空」+ 判据要求两端差分 = 0 ⇒ 搬运在授权面内 |
| ECS **其余**位置写入（服务配置、env、DB、systemd） | **未授权** | plan 红线；本阶段一律不做 |
| 写 D1 / R2 / Cloudflare（补写 / 删除 / 改绑定 / 改 env + deploy） | **人工检查点，未授权 ⇒ 不做** | `docs\plan-relay.md` §★「仍属人类检查点」 |
| 动本地用户词典数据 / 清 `HKCU\Software\Fluxing` / 清 `HKLM\Software\Fluxing\Weasel` | **未授权 ⇒ 不做** | plan 红线 5 |
| 启用 `FLUXING_CLOUD_SYNC_BUCKET_PHASE` = 3 / 4 | **永不启用** | 规则 1 盲区未修 ⇒ 不得切读（桶相位 ≠ 接力阶段） |

> 「不静默补写」的含义 = **每次写入都留证 + 可回滚**，不是禁止搬运。

## 1. 搬运前状态（基线）

- ECS = `ubuntu@124.223.115.201`；对象根 `FLUXING_OBJECT_ROOT = /var/lib/fluxing-sync/objects`。
- **对象根当前为空**：recon 枚举 `ecs_files_before = 0`，`ecs-before.txt` 内容为空 ⇒ 其 sha256 = `E3B0C44298FC1C149AFBF4C8996FB92427AE41E4649B934CA495991B7852B855`（空内容指纹）。
- ⇒ **回滚删除不伤存量**：本轮新增的全部文件都是本轮造的，删掉即回到「空目录」基线。
- 远端账号 / 权限（只读预检，已实测）：`fluxing` 用户存在（uid=997, gid=997）；`sudo -n` 免密可用（`SUDO_OK`）；根分区 61 G 可用（47% 使用）。
- D1 期望集（recon 刷新，本轮盘上值）：`sync_buckets` = **1,024 行** / Σ`item_count` = **94,589** / Σ`cipher_len` = **27,075,156 B**（≈25.8 MiB ⇒ 单 tar 可行）；`sync_items` = **60,179 行**（**≠** 冻结基线 40,069 ⇒ 持续漂移中，属 phase-0 老端点正常增量，未归因；本阶段判据 = R2↔ECS 两端一致，不是特定行数 ⇒ 不影响判据；但**阶段 5 重灌 / 阶段 6 云端条数前置必须用新鲜值，不得再抄 40,069 / 40,061**）。
- R2 单对象取回冒烟（只读，已实测）：抽样 key `b/d42756f4-…/…/…` 取回 size = **22,975 B** == D1 `cipher_len` **22,975** ⇒ **size 口径成立、通道可用**。

## 2. 搬运步骤（`stage4-r2.ps1 -Mode migrate`）

1. **前置一致性校验（硬闸）**：重新枚举 ECS 对象根 → 与 recon 时的 `ecs-before.txt` **逐字节相等**才继续；不等 ⇒ 抛 `ECS_STATE_CHANGED` 并在任何写入前中止（防并发写入者）。
2. **逐 key 存在性核对 + 下载（throttle 4）**：对 1,024 个 `r2_key` 并行 `wrangler r2 object get fluxing-sync/<key> --remote --file=<staging 下同名相对路径>`；
   - 逐件断言 **下载件 size == D1 `cipher_len`**，并落盘 sha256（每件一份 `results\<id>.json`，失败件另落 `.err.txt`）；
   - **全部 1,024 件下载成功才允许上传**；任一失败 ⇒ `MIGRATE_VERDICT=FAIL_DOWNLOAD no upload performed` ⇒ **硬判据不成立 ⇒ 停链回问**（不猜、不补写、不跳过）。
3. **打包 + 传输**：`tar -cf` 单个 tar（staging 目录树整体，含 `b/<uuid>/<sha>/<sha>` 层级）→ `scp` 到 ECS `/tmp/`。
4. **远端落盘**：`sudo -n tar -xf` 到对象根 → `sudo -n chown -R fluxing:fluxing` → 目录 `chmod 755` / 文件 `chmod 644`。
5. **当场自检**：重新枚举 ECS + `sha256sum` 全量 → 生成 `compare.csv`（**1,024 行 + 1 行表头**），每行 `id,key,expected_bytes,dl_bytes,dl_sha256,ecs_bytes,ecs_sha256,match`；
   - `expected_bytes` = D1 `cipher_len`；`dl_bytes/dl_sha256` = R2 下载件；`ecs_bytes/ecs_sha256` = ECS 落盘件；
   - `match` = 三项全等（ECS size == cipher_len 且 ECS sha256 == 下载件 sha256 且下载件 size == cipher_len）。
6. **两端 key 集合差分**：`missing_after = 期望 − ECS 实际`；`extras_after = ECS 实际 − 期望`；**判绿 = `mismatch = 0` 且 `missing_after = 0` 且 `extras_after = 0`**。
7. **留证**：`added-keys.txt`（本轮新增的 key 清单，供回滚用）、`ecs-after.txt`、`ecs-sha.txt`、`compare.csv`、`migrate-verdict.json`。

## 3. 回滚方案（可一键执行）

- **回滚目标**：把 ECS 对象根恢复到搬运前基线（空目录）。
- **回滚动作**：`stage4-r2.ps1 -Mode rollback` ⇒ 只删除 `added-keys.txt` 所列文件（`scp` 该清单到 ECS → `cd $objRoot && sudo -n xargs -a <清单> rm -f --`）⇒ **不碰任何其它路径**。
- **回滚判据**：`ecs-rollback.txt` 与 `ecs-before.txt` **逐字节相等** ⇒ `ROLLBACK_VERDICT=PASS`；不等 ⇒ FAIL。
- **回滚安全前提**：搬运前对象根为空（已留证 `ecs-before.txt` 空内容指纹）⇒ 删除只作用于本轮新增文件，**不伤存量**。
- **回滚不需要人工授权**（只删除本轮自己新增、且有清单覆盖的文件）；**但若在回滚前发生了非本轮的并发写入**，回滚会误删他人文件 ⇒ 故 migrate 的前置闸门强制「ECS 枚举与 recon 逐字节相等」，并在回滚前必须复核 `ecs-rollback.txt` 与 `ecs-before.txt` 逐字相等。

## 4. 独立 verify（`stage4-r2.ps1 -Mode verify`）

migrate 之后**重新枚举 + 重新取 sha256**（不复用 migrate 的内存结果），用 `results\<id>.json` 的下载件 sha256 作期望值，逐 key 断言 `ECS size == cipher_len` 且 `ECS sha256 == 下载件 sha256`，并重算 `missing / extras` ⇒ 判绿条件同 §2.6。**两端差分必须 = 0**。

## 5. 诚实边界（不得自称 PASS）

- **「可解密回读」子判据 = 未判定（结构性不可行）**：服务端无解密密钥（E2E，`AUTH_PEPPER` 只用于 verifier 且**生产值不可获得**）⇒ 服务端一侧**永远**做不了解密回读 ⇒ 留待**阶段 6 客户端真机轮**判定。**本阶段主判据 = 密文完整性**（size == `cipher_len` + sha256(R2 下载件) == sha256(ECS 落盘件)）+ **两端 key 集合差分 = 0**。
- **D1 `sync_items` 漂移未归因**：60,179 ≠ 冻结 40,069；本阶段不判定其成因（不影响两端一致性判据），但阶段 5/6 必须用新鲜值。
- **「R2 侧逐 key 存在性」以本阶段下载结果为准**：上一环只做了「D1 期望 vs ECS 实际」差分（missing=1,024 全量），R2 对象体是否逐 key 真实存在 = 本阶段下载阶段逐件断言的结果（任一失败 ⇒ 停链回问）。
- 本阶段**不触碰**客户端代码、桶相位、本地词典、WeaselServer 进程（pid 64536，1.3.15.0，**绝不杀 / 不重启**）。
