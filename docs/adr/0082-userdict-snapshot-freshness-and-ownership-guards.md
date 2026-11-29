# ADR 0082：用户词典快照的「新鲜度 + 归属」护栏

- 状态：已接受（Accepted）
- 日期：2026-11-29
- 批次：BR-①g 接力链 · 阶段 3
- 关系：**补充** ADR 0078（空快照完整性护栏），**不推翻** 0078；0078 的 D2/D3/D4/D5 四道护栏原样保留
- 关联文档：`docs/relay/stage-3-p0-fakeempty.md`（机制定性）

## 背景

导出用户词典时，客户端先让 librime 把词典备份成快照文件，再从快照读回内容。快照落点为
`<user_data_dir>/sync/<uid>/<dict>.userdb.txt`
（`librime/src/rime/deployer.cc:20` `sync_dir("sync")`；`:149-151` `user_data_sync_dir() = sync_dir / user_id`；
`librime/src/rime/lever/user_dict_manager.cc:51-71` `UserDictManager::Backup`；
`librime/src/rime/dict/user_db.cc:114` `UserDbHelper::UniformBackup` 每次用 `TsvWriter` **重写**快照文件 ⇒ 「本轮被改写」是可判定的客观事实）。

ADR 0078 已经守住「**内容为空**」这一类问题：导出侧 D2、还原侧 D3、服务层 D4/D5，
判据单一真相源 = `CloudUserDictIo.cpp` 的 `CountUserDictDataRows` / `FilterUserDictTextsByContent`。
但 D2 判的是「**本轮读出来的内容**空不空」，它**没有回答「本轮读的是不是本轮写的那一份」**。

原实现挑选快照的口径是「**候选路径存在即用**」（`CloudRimeUserDictBackend.cpp` 的 `SnapshotCandidates` + `FindSnapshotFile`）：

1. 若本轮 `backup_user_dict` 失败、或没落到候选文件上，而上一轮的快照文件还在 ⇒
   导出会把**上一轮的内容**当成本轮结果。若那一轮刚好是空的 ⇒ **空内容绕过 ADR 0078 的 D2**；
   若那一轮非空 ⇒ **陈旧内容被当成新内容上云**（写放大）。
2. 候选列表里可能出现**不属于当前 uid** 的快照（快照目录带 `<uid>` 段；本机 uid = `adbd9f3b-d5b9-4dfc-9929-85eac8509db6`）。

## 决策

### 决策 1：把「快照是否可信」下沉成三个纯函数（可单测）

落在 `WeaselServer/Cloud/CloudUserDictIo.h`（与 ADR 0078 的判据同一文件，保持单一真相源 · 宪法 R7）：

```cpp
struct UserDictSnapshotProbe {
  bool existed = false;                // 采集时刻文件是否存在
  unsigned long long size = 0;         // 文件字节数
  unsigned long long write_ticks = 0;  // 最后写入时间（100 ns 单位）
};

bool IsUserDictSnapshotFreshened(const UserDictSnapshotProbe& before,
                                 const UserDictSnapshotProbe& after);
bool IsUserDictSnapshotOwnedByUserId(const std::string& path_utf8,
                                     const std::string& user_id);
bool IsUserDictExportAcceptable(const UserDictSnapshotProbe& before,
                                const UserDictSnapshotProbe& after,
                                const std::string& backup_text);
```

| 函数 | 判定口径 | 坏样本（必须判红） |
|---|---|---|
| `IsUserDictSnapshotFreshened` | 不存在→存在（新建）/ 大小变化 / 最后写入时间变新 ⇒ 本轮被改写；三者全同 ⇒ 陈旧 | `before == after`（文件完全没动）⇒ 必须判陈旧 |
| `IsUserDictSnapshotOwnedByUserId` | 路径含 `sync\<uid>\` ⇒ 归属本机用户；uid 为空 ⇒ 一律判非归属 | 路径不含 uid 段；uid 为空 |
| `IsUserDictExportAcceptable` | **本轮被改写 ∧ 备份文本至少含 1 条数据行**（ADR 0078 D2 合流） | 陈旧但内容非空；本轮新写但内容为空 |

**纯函数、不碰 Windows API**：文件属性的采集（`GetFileAttributesExW`）留在调用方，
判定全部落在 `CloudUserDictIo` ⇒ 好样本 / 坏样本都能在 `test/TestFluxingCloud` 里直接跑，
不依赖真机、不依赖 rime 运行时。

### 决策 2：导出侧改成「备份前后双探测 + 只认本轮被改写者」

`WeaselServer/Cloud/CloudRimeUserDictBackend.cpp`：

1. 备份**前**对每个候选路径采集一次探测值（`SnapshotProbe`）。
2. 调 `SafeBackupUserDict` 让 librime 写快照。
3. 备份**后**再采集一次，`FindFreshenedSnapshotIndex` 挑出**本轮真被改写**的候选：
   多个候选都被改写时，**优先取归属当前 uid 目录的那个**（`IsUserDictSnapshotOwnedByUserId`）。
4. **没有任何合格候选 ⇒ 导出侧判失败**，并记诊断行 `userdict snapshot_stale_skipped=<n>`；
   **不得**回退到「旧候选继续导出」。

### 决策 3：删除 `FindSnapshotFile`

旧函数（候选存在即用）是本次缺陷的源头，且只有一处调用点 ⇒ 直接删除，不留后门。

### 决策 4：明确禁止的「修复方式」

以下都不算修复，一律不接受：**提阈值 / 吞异常 / 跳过断言 / 放宽比较 / 只加日志当修复**。
既有断言与用例一条不删、一条不放宽；本 ADR 只**新增**前置判定。

## 后果

- 好：导出内容与「本轮 librime 实际写出的快照」严格对齐；备份失败时导出**显式失败**而不是拿旧内容冒充。
- 代价：备份失败 ⇒ 该词典本轮导出失败（本轮不上云），比「悄悄上陈旧内容」多一次失败重试 —— 这是有意取舍。
- 不变：ADR 0078 的 D2/D3/D4/D5 与服务层逻辑一行未动；侧车 / 桶级同步 / HLC 语义一律不受影响。
- 不可逆性：**不涉及**任何数据写入或删除；只改「读哪个文件」。

## 验证

- 门禁：`test/TestFluxingCloud` 新增 12 条断言（`P0-S3 ①`–`⑦`），合流跑 `PASS=1059 FAIL=0`（基线 1047 ⇒ +12）。
- 鉴别力（本地实验，短路不入提交）：
  - 短路 A（新鲜度判定恒真）⇒ 用例 ②③⑤ 变红；
  - 短路 B（ADR 0078 的 `FilterUserDictTextsByContent` 放行空段）⇒ 用例 ⑥⑦ 变红。
- 真机：见 `docs/relay/stage-3-p0-fakeempty.md` §8。

## 写集

`WeaselServer/Cloud/**` + `test/TestFluxingCloud/**`（出包另加 `version.txt` / `CHANGELOG.md`）。
不动 `cloud/fluxing-sync/**`（生产 D1 已退役、只读）、不动用户词典数据。
