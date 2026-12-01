# 阶段 5：PG 快照重导重灌与一致性核对（relay-05of06-stage5-pg）

- 会话：`mvs_0db7541ed3d1403b841985bc3ae66df3`（链锁合法持锁人，adopt 自上一环）
- 派工会话：`mvs_5fcaaf57353e4b25ae85046162b5a904`
- 开工基线（盘上现读）：台账 sha256 `9252A3BD3680197A04EAF5DAF826763A07F22CFE5353DF39063BB8DAA19FC3EB`，status=running / current_stage=5 / stages=4；git HEAD `7d9e755ac9f6e7c842e900f7ee71cd50925883ce` == kizemo 远端。
- 日期：2026-12-01（北京时间）

## 1. 目标与判据（docs/plan-relay.md §2 逐字口径）

切读硬前置二：把生产 D1 的最新快照重导重灌进 ECS 自建 PG（`fluxing_sync` 库），并核对一致性。

1. 9 表行数与 D1 逐表一致（8 张业务表 + 迁移表：D1 `d1_migrations` ↔ PG `schema_migrations`）。
2. 孤儿行 = 0（4 条 FK 全指向 users(id)：devices / refresh_tokens / sync_items / sync_buckets）。
3. Σ`item_count` 一致（sync_buckets）。
4. 迁移 0001–0004 四行齐。
5. `GET /health` 预期 404（路由本不存在，非故障）。

幂等前提 = 目标表先清空。PG 只是镜像，D1 仍是唯一现役写入端，本段不改客户端指向。

## 2. 授权边界

- 写集 = ECS PG `fluxing_sync` 数据面（8 张业务表 TRUNCATE + 重灌，单事务原子换装）。plan §2 明文授权。
- 生产 D1 / R2 / Cloudflare 只读（wrangler d1 export / execute 均为读操作）。
- 不动 ECS 服务配置 / env / systemd（不 stop/restart fluxing-sync.service）；不动 PG 监听与公网收口（未授权）。
- 不动用户词典数据；桶相位冻结（不设置 FLUXING_CLOUD_SYNC_BUCKET_PHASE）；不杀 WeaselServer。
- 凭据值不落盘不进日志（SSH key 走 ssh config，PG 走 sudo -n -u postgres 免口令）。

## 3. 方法与工具链（复用 2026-11-26 首灌四步，handoff §AC-4）

1. 导出：`cloud\fluxing-sync` 目录下 `npx --no-install wrangler d1 export fluxing-sync --remote --output=tmp\d1dump\d1-full-<stamp>.sql`（新文件名，保留 11-26 旧转储）。
2. 转换：`node tmp\d1dump\d1-to-pg.mjs <in> <out>`（盘上已读确认：跳过 d1_migrations/sqlite_sequence；char(n)→chr(n)；FK 序 users→devices→refresh_tokens→email_verifications→password_resets→mail_outbox→sync_items→sync_buckets；BEGIN..COMMIT；setval 覆盖 sync_items/sync_buckets/mail_outbox 三表；ANALYZE；stdout 输出逐表行数 JSON 摘要 = 转储快照口径的地面真相）。
3. 注入 TRUNCATE：在产物 `BEGIN;` 之后注入一条 `TRUNCATE users, devices, refresh_tokens, email_verifications, password_resets, mail_outbox, sync_items, sync_buckets;`（全部被引用表同句 ⇒ 无需 CASCADE；与 INSERT 同事务 ⇒ 失败整体回滚、原子换装）。`schema_migrations` 不清空只核验。
4. 传送 + 装载：scp → `/tmp/d1-pg-stage5.sql`；`ssh ubuntu@124.223.115.201 'sudo -n -u postgres /www/server/pgsql/bin/psql -h /tmp -d fluxing_sync -v ON_ERROR_STOP=1 -q -f /tmp/d1-pg-stage5.sql'`。

漂移对策（recon K2：导出期间 D1 仍在写）：
- D1 三次现读（导出前 / 导出后 / 装载后），每次 = 9 表行数 + Σitem_count + Σcipher_len + max(id)×3 + max(updated_at)×2。
- 判据双口径：① 装载完整性 = PG 逐表行数 == 转换器摘要（转储快照）精确相等；② 一致性 = PG == 装载后新鲜 D1 读数（行数 + 7 项聚合指纹）。
- ①成立②不成立 = 漂移 ⇒ 幂等重导重灌，最多 3 次尝试抓静默窗；仍漂移则如实登记 DRIFT_PARTIAL 与差值，不抄旧值不改判据。
- 结构性失败（①不成立 / 孤儿≠0 / 迁移不齐）不重试，直接登记 FAIL。

## 4. 执行记录（2026-12-01 18:10 回填，全部盘上回读）

- 尝试次数 = 1（无漂移重试）；stamp = `20261201-180546`；全程 18:05:47–18:06:42 ≈ 55 秒。
- 时间线（run.log 逐字）：
  - 18:05:47 STAGE5_START；18:05:48 PG_PRE（旧快照基线：users=4 / devices=25 / refresh_tokens=242 / email_verifications=8 / password_resets=2 / mail_outbox=4 / sync_items=40076 / sync_buckets=1000 / schema_migrations=4）。
  - 18:05:54 D1_PRE1：sync_items=60179 / sync_buckets=1024 / sum_ic=94589（9 表标量 counts，见下方根因修复）。
  - 18:06:17 EXPORT_OK：bytes=25,117,732，sha256=`DDFDEB441DD8EF97D099355A3D1FB3D2242AA5362805740B9EA72F45949E0258`。
  - 18:06:22 D1_POSTEXP1：与导出前完全一致（零漂移）。
  - 18:06:24 CONVERT_OK：stmtCount=61,811，outBytes=23,695,590，hex=[]，warn=[]（convert-summary.json）。
  - 18:06:25 TRUNCATE_INJECTED（单语句，注入 BEGIN; 之后，与 INSERT 同事务）。
  - 18:06:35 LOAD_OK attempt=1，LOAD_EXIT=0（scp + psql 单事务 ≈ 10 秒，原子换装）。
  - 18:06:41 D1_FINAL1：与导出前一致；CHECK dumpMatch=True d1Match=True orphans=0 migOk=True seqOk=True mailBsn=0。
  - 18:06:42 HEALTH=404（预期）；STAGE5_DONE verdict=PASS attempts=1。
- D1 只读证据：导出前 / 导出后 / 装载后三次现读，wrangler 回包 meta.rows_written 均 = 0，size_after=28,770,304 不变。
- 根因修复（前两次 runner 失败闭环）：D1 预读 counts 原 9 支 UNION ALL 被 D1 拒 `too many terms in compound SELECT: SQLITE_ERROR [code: 7500]`（本上下文 7500 = SQLITE_ERROR 通用包装，**不是额度耗尽**，无需等 UTC 午夜）。判别探针：p1（2 支 UNION）成功；p2（9 支，与 runner 逐字相同）在 PS5.1 与 pwsh7 两壳同败（错误 JSON len=425）；p3（标量子查询单行 9 列）成功 ⇒ D1 compound SELECT 上限 <9，非传参损坏、非瞬时故障。最小修复 = `$sqlCounts` 标量化（单引号 PS 字符串、无内嵌引号）+ 解析改单行 9 列；第三次 runner 一次通过。探针判绿坑：`IndexOf('[')` 对错误 JSON 假绿（`"notes": [` 也含 `[`），判绿必须读内容。

## 5. 判据裁定（回填，来源 = verdict.txt / comparison-attempt1.txt / pg-post*.txt）

三列对照（PG == 转储快照 == 装载后新鲜 D1，逐表全等）：

| 表 | PG | 转储 | D1 终读 |
| --- | --- | --- | --- |
| users | 5 | 5 | 5 |
| devices | 26 | 26 | 26 |
| refresh_tokens | 554 | 554 | 554 |
| email_verifications | 9 | 9 | 9 |
| password_resets | 2 | 2 | 2 |
| mail_outbox | 4 | 4 | 4 |
| sync_items | 60179 | 60179 | 60179 |
| sync_buckets | 1024 | 1024 | 1024 |
| schema_migrations ↔ d1_migrations | 4 | —（转换器跳过） | 4 |

- 聚合 7 项全等：sum_ic=94,589 / sum_cl=27,075,156 / max_b=5,710 / max_i=93,022 / max_m=8 / upd_b=1,795,771,800 / upd_i=1,796,117,250。
- 孤儿行 = 0（devices / refresh_tokens / sync_items / sync_buckets 四条 FK 全指向 users(id)）。
- 迁移四行齐：0001_init / 0002_password_resets / 0003_sync_items_updated_index / 0004_sync_buckets（ok=True）。
- 序列 seqOk=True：sync_items 93022|93022 / sync_buckets 5710|5710 / mail_outbox 8|8（setval 回读相等）。
- mail_outbox：nl_rows=4，literal_bsn=0（strpos 口径，无字面 `\n` 污染）。
- GET /health = 404（预期，路由本不存在，非故障）。
- **STAGE5_VERDICT=PASS，attempts=1** ⇒ 阶段 5 验收成立。PG 镜像由 2026-11-26 23:36 旧快照刷新为 2026-12-01 18:06 快照；D1 仍是唯一现役写入端，客户端指向未变，桶相位未动。

## 6. 未闭环项与阶段 6 移交（回填）

1. 判据④仍 RED（bucket_older=10，本地超前行数 134 未再扩大；以盘上 handoff ## AR / ## AZ.5 为准）⇒ 阶段 6 放行前必须重过该闸；cutoff 前移 = 人工裁定。
2. AC-09 仍 FAIL（不得改记）；AC-212 / AC-215② 未判定；AC-213 / AC-214 永久退役。
3. C5 可解密回读未判定（服务端无密钥材料、结构性不可行）⇒ 留阶段 6 客户端真机轮。
4. 规则 1 盲区未修 ⇒ 桶相位 3/4 仍禁。
5. 三项人工裁定未拍板：api.jury.xin 放行范围（只放行 api.jury.xin，不放行 *.jury.xin）/ ECS 5432 公网收口授权 / 两条历史探针账号清理。
6. 本环唯一写 = ECS PG fluxing_sync 数据面（8 张业务表 TRUNCATE + 重灌，单事务）；schema_migrations 只核验不清空；未 stop/restart fluxing-sync.service；D1 / R2 / Cloudflare 零写入；用户词典未动；WeaselServer 未杀未重启。
7. 生产计数会漂移（sync_items 等）⇒ 阶段 6 一律现读，禁止把本文数字当基线抄。

**阶段 6 不得放行切读**（plan §2 阶段 6 硬前置未全部满足）。

## 7. 证据索引（reports/** 不入库）

- `reports\relay-stage5-pg\stage5-pg.ps1`（runner）/ `probe51.ps1` / `probe-p2-counts9.json` / `probe-p3-scalar.json`（根因探针）
- `reports\relay-stage5-pg\run.log` / `heartbeat.txt` / `verdict.txt` / `comparison-attempt1.txt`
- `reports\relay-stage5-pg\d1-*-counts.json` / `d1-*-agg.json`（wrangler 原始回包）
- `reports\relay-stage5-pg\convert-summary.json` / `pg-pre.txt` / `pg-post*.txt` / `export.log` / `load-attempt*.log`
- 转储产物：`tmp\d1dump\d1-full-20261201-180546.sql` / `d1-pg-20261201-180546.sql`（tmp/** 不入库）
