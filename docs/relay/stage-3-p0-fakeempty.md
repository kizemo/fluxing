# 阶段 3 — P0「假空」机制定性（ADR 0082）

- 批次：BR-①g 接力链 · 阶段 3
- 会话：`mvs_74e39a2099ac4e51ac73595e3753479e`
- 日期：2026-11-29
- 产出 ADR：`docs/adr/0082-userdict-snapshot-freshness-and-ownership-guards.md`
- 行号口径：**本文件所引行号 = 阶段 3 落码后的盘上行号**（`git diff` 已核对）；引 librime 上游行号时单独标注。

## 0. 一句话结论

**「67 条 vs 92,353 条」不是本地词典被读空**，而是两套口径被混用（远端语义一致数 vs 本地条目数）；
**ADR 0078 的四道空内容护栏（D2/D3/D4/D5）现码闭合**；
**唯一未闭合的可达路径 = 导出侧挑快照用「候选存在即用」，没有新鲜度/归属校验**
⇒ 可能把**上一轮**的陈旧快照当成本轮导出结果（空的那轮即「假空」）。
阶段 3 据此落码修复（ADR 0082），并补 12 条可单测断言 + 短路鉴别力实验。

## 1. 口径订正（先读这节，否则后面全是误判）

### 1.1 `matched=67` 是什么、不是什么

- 语义（`WeaselServer/Cloud/CloudSyncService.cpp:1419-1431`）：`matched` **只在「远端存在该条目 且 `SemanticFingerprint` 与本地相等」时 ++**。
- ⇒ `matched = 67` = **远端语义一致的条目数**；**不是**本地词典条数，**更不是**导出 TSV 的行数。
- ⇒ 早期表述「本地只有 67 条 / 本地词典被读成空」**作废**。

### 1.2 reconcile 三个计数的口径

| 计数 | 含义 | 是否计入 `local_entries` |
|---|---|---|
| `matched` | 远端存在且语义指纹相等 | 是 |
| `deferred` | 远端缺失、侧车有基线 ⇒ 沿用旧 HLC、**零计数** | 是 |
| `divergent` | 远端存在但语义指纹不等（本地改动） | 是 |

- ⇒ `local_entries.size() ≥ matched + deferred = 67 + 1,310 = 1,377`。
- ⇒ 三个计数之和 **≠** `local_entries.size()`（`CloudSyncService.cpp:1455-1462` 存在「零计数」分支）。

### 1.3 三套行数必须分开记

| 口径 | 数值 | 来源（盘上回读） |
|---|---|---|
| 本地快照 TSV data 行 | 94,605（meta 6） | `D:\Program Files\fluxing\user1\fluxing\sync\adbd9f3b-d5b9-4dfc-9929-85eac8509db6\rime_ice.userdb.txt` |
| 侧车 `row` 行 | 94,589 | `D:\Program Files\fluxing\user1\fluxing\fluxing-cloud-sync.state` |
| 侧车 `brow` 行 | 1,024 | 同上 |
| 云端 `sync_buckets` | 1,000 行 / 92,353 条 | 生产 D1 **只读**回读（2026-11-26） |
| 云端 `sync_items` | 40,069 行 | 同上 |

⚠️ 侧车 `row` 按 `item_key` 归并、快照按 TSV 原始行 ⇒ **两侧键空间不同**；
94,605 与 94,589 的差值 16 **未逐条归因**，**不得**直接相减、也不得当作「少同步了 16 条」。

### 1.4 「67 vs 92,353」差异归因（正式回答）

**差异 = 口径混用（远端语义一致数 vs 云端全量条目）+ 远端库存未证实（本地条目尚未全部上云），不是「本地读空」。**

- 67 是「远端有、且语义一致」的那部分；92,353 是云端桶里的全量条目；
- 两者分母不同，不构成矛盾；
- **无任何一条证据指向本地词典内容为空**：本地快照 data 行 94,605、侧车 94,589 行，均远大于 67。

## 2. 假空可达路径清单

| # | 路径 | 触发条件 | 现有护栏 | 结论 |
|---|---|---|---|---|
| P1 | 导出侧读本地词典为空（真空） | 本地 leveldb 无条目 | D2 | **已闭合** |
| P2 | 导出侧有行但内容全为空段 | 快照里有行、内容为空 | `FilterUserDictTextsByContent` + D2 | **已闭合** |
| P3 | **导出侧用了「上一轮」的陈旧快照** | 本轮 `backup_user_dict` 失败/没落到候选文件，而旧快照仍在 | **无**（旧口径「候选存在即用」） | **未闭合 ⇒ 本批修复对象** |
| P4 | 还原侧收到空快照 | 云端回传空内容 | D3 | **已闭合** |
| P5 | 服务层把空聚合当成功 | — | D4 / D5 | **已闭合** |

### 2.1 P3 为什么不是理论问题

导出链的真实形状（`WeaselServer/Cloud/CloudRimeUserDictBackend.cpp`）：

1. `ExportUserDict`（L365）逐词典调 `SafeBackupUserDict`（L431，实现 L151）⇒ librime 写快照文件；
2. 快照落点 = `Deployer::user_data_sync_dir()` = `<user_data_dir>/sync/<uid>/<dict>.userdb.txt`
   （librime `deployer.cc:20` `sync_dir("sync")`；`deployer.cc:149-151` `user_data_sync_dir() = sync_dir / user_id`；
   `lever/user_dict_manager.cc:51-71` `UserDictManager::Backup`；
   `dict/user_db.cc:114` `UserDbHelper::UniformBackup` 每次用 `TsvWriter` **重写**快照文件
   ⇒ 「本轮是否被改写」是**可判定的客观事实**）；
3. 导出再从快照读回内容。

**旧实现只要快照文件存在就采用**（`SnapshotCandidates` L179-215 + 旧 `FindSnapshotFile`）：
本轮 backup 失败（返回 false）而旧快照仍在 ⇒ 导出把**上一轮的内容**当成本轮结果：

- 上一轮恰好为空 ⇒ **空内容绕过 D2**（「假空」）；
- 上一轮非空 ⇒ **陈旧内容被当成新内容上云**（写放大）。

### 2.2 归属（ownership）为什么也要查

快照目录带 `<uid>` 段 ⇒ 同机换用户、或 `sync\` 下残留旧 uid 目录时，候选列表可能混入**不属于当前用户**的快照文件。
本机 uid = `adbd9f3b-d5b9-4dfc-9929-85eac8509db6`（`SnapshotCandidates` 会拼 `sync\<uid>\` 与 `sync_dir` 两个候选）。

### 2.3 反例尝试记录（结论必须可证伪）

| 反例 | 试图证明什么 | 做法 | 结果 |
|---|---|---|---|
| R1 | 「护栏是死代码，短路后仍判成功」 | 短路 ADR 0078 的 `FilterUserDictTextsByContent`（放行空段） | **用例 ⑥⑦ 变红** ⇒ D2/D3 确实生效 |
| R2 | 「陈旧快照能被当成本轮导出」 | 用例 ②（before==after ⇒ 陈旧）③（备份后文件不存在）⑤（陈旧但内容非空 ⇒ 不判成功） | **用例变红** ⇒ 新口径拦得住 |
| R3 | 「跨 uid 快照会被采用」 | 用例 ④（路径含 `sync\<uid>\` / 不含 uid 段 / uid 为空） | **用例变红** ⇒ 归属判定生效 |
| R4 | 「本地词典确实被读空」 | 只读取证：本地快照 94,605 data 行、侧车 94,589 行、reconcile `local_entries ≥ 1,377` | **未能复现** ⇒ 「读空」结论不成立（§1） |
| R5 | 「空快照会清空本机词典」 | 读 librime `UserDictManager::Restore` / `UserDbMerger::Put` 语义 | **不成立**（§4） |

R1–R3 的**短路实验为本地实验，短路标记不入提交**；R4/R5 为只读取证。

## 3. 四道护栏的现码位置（落码后行号）

| 护栏 | 位置 | 作用 |
|---|---|---|
| D2 导出侧 | `WeaselServer/Cloud/CloudRimeUserDictBackend.cpp`（`ExportUserDict` L365；过滤 L455） | 备份文本 0 数据行 ⇒ 该词典导出失败 |
| D3 还原侧 | 同文件（`ImportUserDict` L480；过滤 L511） | 某段 0 数据行 ⇒ 拒绝送进 restore |
| D4 服务层 | `WeaselServer/Cloud/CloudSyncService.cpp:1526-1545` | 聚合侧空结果不判成功 |
| D5 服务层 | 同文件 `:1205-1212` | 拉取侧空内容不判成功 |
| 单一真相源 | `WeaselServer/Cloud/CloudUserDictIo.cpp`（`CountUserDictDataRows` / `FilterUserDictTextsByContent`；声明 `CloudUserDictIo.h:149`） | 两侧共用同一口径 |

## 4. 还原语义订正（**覆盖旧表述**）

- librime `lever/user_dict_manager.cc:73-105`：`UserDictManager::Restore` = **临时 db + `UserDbMerger`** ⇒ **合并**语义；
- librime `dict/user_db.cc` `UserDbMerger::Put`：commits 取大 / dee 取大 / tick = max_tick_。
- ⇒ **空快照不会清空本机词典**；旧表述「覆盖式还原会把整库读成空 / 清空本机词典」**作废**。
- ⇒ 真正的风险不是「清空」，而是「把陈旧 / 空内容合并进去」⇒ 这正是 ADR 0082 要堵的。

## 5. 10 条红行的归因（**回答阶段 2 移交问题**）

**结论 = 真实内容变更；不是假空、也不是快照链路副作用导致的重锚或重分配。**

证据链（全部盘上回读）：

1. 10 条红行归因全为 `RED_bucket_hlc_exceeds_cutoff`；`local_hlc` 全为 `1795831246978`（2026-11-28 10:00:46.978），`bucket_hlc` 全为 `1795771282333`（2026-11-27 17:21:22.333），两侧 device 段均 `c7cc011f1b29de53`。
2. 当前侧车恰有 **10 行** `hlc_ms = 1795831246978`（文本键 `rime_ice\t{地,得,打折,知识地图,血糖,记得,谁,调,这,这几轮}`）⇒ 与红行一一对应。
3. 用 `SemanticFingerprint` 口径重算本地快照行指纹 vs 当前侧车 `s2:` ⇒ **10/10 MATCH**
   ⇒ 这 10 条**内容确实变了**（指纹变了）；若只是 HLC 被重锚，指纹应不变。
4. 与 2026-11-27 副本 `tmp\relay03\sidecar-copy-good.state` 全量差分：
   `s2_changed=16 / hlc_changed=16 / both=16 / only_cur=0 / only_old=0`
   ⇒ 全库只有 16 条发生变更、**无新增无删除**，其中 10 条落在本轮 ms 桶。
5. ⇒ 判红归因 `RED_bucket_hlc_exceeds_cutoff` **维持，不改判**；「10 条本地前进」是真实内容变更的正常后果。

⚠️ 该结论**不**解除阶段 6 的闸：判据④（`bucket_older=10`）当前**判红**，是否随最新桶批次前移属**人工裁定**，链内环不得自行改裁定文本。

## 6. 修复落码（ADR 0082）

写集：`WeaselServer/Cloud/**` + `test/TestFluxingCloud/**`。落码 4 文件、+258 行。

1. **纯函数下沉**（`WeaselServer/Cloud/CloudUserDictIo.h:163-185`）：
   `UserDictSnapshotProbe` / `IsUserDictSnapshotFreshened` / `IsUserDictSnapshotOwnedByUserId` / `IsUserDictExportAcceptable`。
   判定与 Windows API 解耦 ⇒ 可在 `test/TestFluxingCloud` 直接做**好样本 / 坏样本各跑一次**。
2. **导出侧双探测**（`CloudRimeUserDictBackend.cpp`）：
   备份前采集探测值（L422 前的采集）→ `SafeBackupUserDict`（L431）→ 备份后再采集
   → `FindFreshenedSnapshotIndex`（L249）挑**本轮真被改写**的候选，多个时**优先取归属当前 uid 的那个**（L270）。
   **无合格候选 ⇒ 导出侧判失败**，并记 `userdict snapshot_stale_skipped=<n>`（L468）；**不回退**到旧候选。
3. **删除 `FindSnapshotFile`**（旧「候选存在即用」是缺陷源头，唯一调用点已同步改）。
4. **未做的事**（明示，避免被误读为修复）：未提阈值、未吞异常、未跳过断言、未放宽比较、未用「只加日志」充数；
   ADR 0078 的 D2/D3/D4/D5 **一行未动**。

## 7. 门禁与鉴别力

### 7.1 判绿（本轮实测）

| 判据 | 值 | 结论 |
|---|---|---|
| 门禁 `RESULT` | `PASS=1059 FAIL=0`（基线 1047 ⇒ **+12**） | ✔ |
| 门禁 `VERDICT` | `ALL PASS` | ✔ |
| `UFFFD_COUNT` | `0` | ✔ |
| `CLANGFORMAT_HUNK_DRIFT` | `0` | ✔ |
| `CLANGFORMAT_WHOLEFILE_DRIFT` | `3`（HEAD 存量 · **不参与判绿**；修复前为 5，格式化顺带收敛 2 个文件） | 不判 |
| 判绿下限 | `PASS ≥ 951` 且含新增用例 | ✔（新增 `P0-S3 ①`–`⑦` 共 12 条断言） |

### 7.2 防假绿三件套

- **exe 内容探针**：门禁 exe = `F:\soft\00selfmade\rime_claude\Release\TestFluxingCloud.exe`
  （mtime `2026-11-29T11:14:46`、size `1,094,656`）；门禁输出内可见 `[PASS] P0-S3 ①`–`⑦` 全部 **12 条**断言行
  ⇒ 探针确实执行到新用例，**不是**上一轮旧 exe 假绿。
- **mtime**：exe mtime `2026-11-29T11:14:46` 晚于 4 个源文件的最后一次改动（`clang-format --force` 之后重新编译）⇒ 排除旧 exe。
- **结论面零命中**：门禁日志 `[FAIL]` 0 条、`RESULT: PASS=1059 FAIL=0`。
- **工程面**：门禁工程在 `weasel.sln` 之外 ⇒ 本轮**单独 msbuild** `test\TestFluxingCloud\TestFluxingCloud.vcxproj`
  并显式带 `/p:SolutionDir=F:\soft\00selfmade\rime_claude\`，且跑前设 `$env:FLUXING_CLOUD_SYNC_BUCKET_PHASE='0'`。

### 7.3 短路鉴别力实验（本地实验 · 短路标记**不入提交**）

实验方式：`tmp\stage3-patch.ps1 -Mode short` 同时短路 A、B 两点 → 单独重编门禁工程 → 跑门禁；
随后 `-Mode unshort` 恢复 → 重编 → 复绿。日志：
`tmp\relay03\gate-test-short-20261129.log`（红）/ `tmp\relay03\gate-test-20261129.log`（绿）。

| 短路点 | 短路内容 | 期望变红 | **实测变红** |
|---|---|---|---|
| A | `IsUserDictSnapshotFreshened` 恒真 | ② ③ ⑤ | **`P0-S3 ②`**、**`P0-S3 ③`**、**`P0-S3 ⑤：陈旧快照即便内容非空 ⇒ 导出侧不判成功`** ✔ |
| B | `FilterUserDictTextsByContent` 放行空段（ADR 0078 D2/D3 护栏） | ⑥ ⑦ | **`P0-S3 ⑥`**、**`P0-S3 ⑦`** ✔ |

**实测总结果：`RESULT: PASS=1050 FAIL=9`、`VERDICT: FAILED`**（绿态 `PASS=1059 FAIL=0` ⇒ 恰好少 9 条）。

除 5 条新用例外，既有 ADR 0078 用例同步变红 4 条（`P0 ②：只保留 1 段` / `P0 ②：2 段被判为空（计数正确）` /
`P0 ②：一段不留 ⇒ 返回 false（调用方据此判失败）` / `P0 ②：全部为空时计数正确`）
⇒ **证明 ADR 0078 的 D2/D3 护栏是活代码、不是死代码**（鉴别力成立：护栏生效 ⇒ 变红）。

⚠️ 短路残留清理：`unshort` 恢复后源码里仍留 `SHORT-CIRCUIT-POINT-*` 标记行（`CloudUserDictIo.cpp` 4 行、
`TestFluxingCloud.cpp` 2 行）⇒ 本轮**已逐行删除**，盘上回读 `MARKER_REMAIN=0`；
带标记副本留档 `tmp\relay03\CloudUserDictIo.marked.cpp`（不入库）以便复现实验。

## 8. 真机取证

- 出包（1.3.15）+ 静默装机 + 真机只读取证 = **并行 worker 执行**；
  结论统一登记在 handoff 顶节 `## AS` 的出包装机段与真机取证段（本文不复制长输出）。
- 本轮**未做任何生产写操作**：生产 D1 / R2 / Cloudflare 全部只读。

## 9. 未闭环 / 移交下一环

- 短路鉴别力实验（§7.3）与真机取证（§8）在本文件定稿时是否已完成，以 §7.3 / §8 的回填行与
  `docs/archive/handoffs/handoff-2026-11-23-batch-br-write-amplification-and-zero-write-register.md`
  顶节为准。
- **AC-09 仍 FAIL，不得改记**（只有日志出现 `AC09_VERDICT=PASS` 才可改）。
- **AC-212 / AC-215 判据② 仍未判定**；**AC-213 / AC-214 永久退役**。
- **桶阶段 3/4 仍禁**（规则 1 盲区未修）：`FLUXING_CLOUD_SYNC_BUCKET_PHASE` = 3（切读）/ 4（退役）永不启用。
  （注意：**桶阶段 3/4** 与本文件的**接力阶段 3** 是两个不同概念。）
- **判据④ 当前判红**（`unmapped=0` ✔ / `bucket_older=10` ✘）⇒ 阶段 6 放行前必须重过该闸。
- 生产 D1 / R2 / Cloudflare **只读**；本批未做任何生产写操作。
