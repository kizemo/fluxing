# 第 4 代接力链 · 阶段 3「零改动复核环」复核全文

- **执行会话**：`mvs_a8a63732f50f4fedb04518e3cdf3ef3f`（环 = `relay-03of06`）
- **执行日期**：2026-12-01
- **复核对象**：第 3 代链 `relay-03of06` 阶段 3「P0 假空修复环」收口（handoff `## AS`，行 5436 起）
- **台账**：`docs\relay.json`（只经 `docs\relay\relay-ledger.ps1` 闸门改写；起跑回读 `status=running` / `current_stage=3` / `max_stages=6` / `stages=1:done,2:done`）
- **性质**：**零改动复核环** —— 不重做修复、不改产品代码、不出包、不装机、**生产零写入**
- **写集**：`docs/relay/**` + `docs/archive/handoffs/**`（handoff 追加顶节）+ `docs/archive/prompts/**`（接力 prompt 就地改写）；脚本与日志落 `tmp\relay04/**`（不入库）
- **链锁**：`relay-lock.ps1 -Action adopt` 回显 `LOCK_ADOPTED holder=mvs_a8a63732f50f4fedb04518e3cdf3ef3f`

---

## 1. 背景与目标

- 第 4 代链六阶段语义以 `docs\plan-relay.md` §2「2026-12-01 变更通知（第 4 代换代）」为准：**阶段 1** = 确认环（已 PASS，handoff `## AV`）、**阶段 2** = 零改动复核 `## AR`（已 PASS + 判据④ 判红加剧，handoff `## AW`）、**阶段 3 = 本环**（零改动复核 `## AS`）、**阶段 4** = R2 对象体核对与搬运（真实重心）、**阶段 5** = PG 快照重灌、**阶段 6** = 切源 W7 四段收口。**桶相位 ≠ 接力阶段**。
- 本环唯一目标：**核对第 3 代 `## AS` 的证据与结论在当前时点是否仍成立**，据此给出阶段 3 裁定。
- 本环**不做**：重做 P0 假空修复 / 重跑短路鉴别力实验（会改源码）/ 重跑取证 runner（`classify-r2-reread.ps1`）/ 改任何产品代码 / 出包装机 / 写生产（D1 / R2 / Cloudflare 全程只读）。

---

## 2. 判据与裁定（结论先行）

| 判据 | 含义 | 本环裁定 | 依据（盘上回读） |
|---|---|---|---|
| ① | P0 假空**机制定性**仍成立（口径订正 / 四道护栏 / 还原语义 / P3 唯一未闭合路径） | **PASS** | `matched` 语义仍在 `CloudSyncService.cpp:1419-1431`；D2/D3/D4/D5 四护栏在位；librime `Restore` = `UserDbMerger` 合并语义；P3 已由 ADR 0082 闭合且 `FindSnapshotFile` 现码仅存 1 处注释 |
| ② | **ADR 0082** 快照新鲜度/归属护栏落码仍成立 | **PASS** | 三纯函数 + 双探测 + 无回退 + 诊断行，逐字在位；`FindSnapshotFile` 函数本体已删、无后门 |
| ③ | **12 条新用例**仍成立 | **PASS** | 现码 `P0-S3 ` 断言行 = **12**、测试调用 = 1；门禁输出 `[PASS] P0-S3` 命中 **12** |
| ④ | **短路鉴别力实验**证据仍成立 | **PASS** | 绿态 `PASS=1059 FAIL=0`；红态 `PASS=1050 FAIL=9` 且 9 条 `[FAIL]` 逐条可回读（新用例 5 条 + 既有 ADR 0078 用例 4 条）；源码短路标记残留 **0** |
| ⑤ | **门禁 `PASS=1059 FAIL=0`** 仍成立 | **PASS** | 本环重跑：`EXE_EXIT=0` / `PASS=1059 FAIL=0` / `VERDICT: ALL PASS` / `UFFFD_COUNT=0` / `CLANGFORMAT_HUNK_DRIFT=0` / `CLANGFORMAT_WHOLEFILE_DRIFT=3`（HEAD 存量，不判） |

**阶段 3 总体裁定 = 复核通过（①–⑤ 全部 PASS）⇒ `## AS` 的证据与结论在当前时点全部仍成立 ⇒ 链条推进阶段 4。**

判据④（桶侧不得旧于本地）**不在本环判据内**：它属阶段 2 判据，已在 `## AW` 裁定为**判红维持且加剧**；本环只做只读旁证（见 §8），**不改判、不改口径、不改 cutoff**。

---

## 3. 判据①：机制定性仍成立（PASS）

### 3.1 口径订正（`matched=67` 不是本地词典条数）

现码 `WeaselServer/Cloud/CloudSyncService.cpp:1419-1431` 逐字仍是：

```
if (remote != nullptr && SemanticFingerprint(remote->payload) == sem) {
  ...
  remote_matched[i] = true;
  ++matched;
  continue;
}
```

⇒ `matched` **只在「远端存在且语义指纹相等」时 ++** ⇒ `matched=67` = 远端语义一致条目数，**不是**本地词典条数 ⇒ `## AS.2` 第 1 点（口径订正）**成立**，早期「本地词典被读空」表述继续作废。

### 3.2 四道空内容护栏（ADR 0078）现码闭合

| 护栏 | 现码位置（盘上回读） |
|---|---|
| D2 导出侧 | `CloudRimeUserDictBackend.cpp:455` `FilterUserDictTextsByContent(backups, …)`；`:465` `userdict export_empty_skipped=` |
| D3 还原侧 | `CloudRimeUserDictBackend.cpp:511` `FilterUserDictTextsByContent(sections, …)`；`:546` `userdict import_empty_rejected=` |
| D4 服务层 | `CloudSyncService.cpp:1530-1532`（`tsv_data_rows == 0` ⇒ `userdict import_empty_rejected=1`） |
| D5 服务层（拉取侧） | `CloudSyncService.cpp:1210` `CountUserDictDataRows(text)` |
| 单一真相源 | `CloudUserDictIo.cpp:127` `CountUserDictDataRows` / `:140` `FilterUserDictTextsByContent`（`:151` 以 `CountUserDictDataRows(texts[i]) == 0` 判空）；声明 `CloudUserDictIo.h:149` / `:194` |

⇒ ADR 0078 的 D2/D3/D4/D5 **一行未动、全部在位** ⇒ `## AS.2` 第 2 点**成立**。

### 3.3 还原语义订正（合并 ≠ 覆盖）

`librime/src/rime/lever/user_dict_manager.cc:73-105` `UserDictManager::Restore` 现码仍是**临时 db + `UserDbMerger`**（`source >> merger`）⇒ **空快照不会清空本机词典** ⇒ `## AS.2` 第 3 点（还原语义订正）**成立**。

### 3.4 P3（唯一未闭合可达路径）已被 ADR 0082 闭合

- `## AS.2` 第 4 点登记：「唯一未闭合的可达路径 = P3（导出侧挑快照用『候选存在即用』，且归属未校验）」。
- 现码：`FindFreshenedSnapshotIndex`（`CloudRimeUserDictBackend.cpp:250-277`）只认**本轮真被改写**者；无合格候选 ⇒ 调用方 `picked < 0` ⇒ `++stale_skipped` 并 `continue`（`:436-440`）⇒ **不回退旧候选**；多候选时**优先归属当前 uid 的那个**（`:270-276`）。
- `FindSnapshotFile`（缺陷源头）**函数本体已删**：现码全仓仅 **1 处**出现，位于 `CloudRimeUserDictBackend.cpp:245` 的**历史注释**内（说明旧口径为何被废弃）⇒ **无后门**。

⇒ `## AS.2` 第 4 点**成立**（P3 已在第 3 代修复，本环确认修复在位、未被后续改动推翻）。

### 3.5 R4 反例仍成立：本地词典**未**被读空（本环新读）

本地快照 TSV `D:\Program Files\fluxing\user1\fluxing\sync\adbd9f3b-d5b9-4dfc-9929-85eac8509db6\rime_ice.userdb.txt`：

- 4,794,679 B / mtime `2026-12-01T16:22:12`；总行 **94,617** = meta **6** + data **94,611**（第 3 代登记 94,605 ⇒ 本轮 **+6**）。
- ⇒ `data ≫ 67` ⇒ **「本地被读空」仍不成立**（R4 反例持续成立）。
- `sync\` 目录下**只有** `adbd9f3b-d5b9-4dfc-9929-85eac8509db6` 一个 uid 段（10 个文件）⇒ 当前无跨 uid 残留（护栏仍在，防未来混入）。

---

## 4. 判据②：ADR 0082 落码仍成立（PASS）

| ADR 0082 决策 | 现码位置（盘上回读） | 裁定 |
|---|---|---|
| 决策 1：三纯函数下沉 | 声明 `CloudUserDictIo.h:163`（`UserDictSnapshotProbe`）/ `:172` / `:177` / `:183`；实现 `CloudUserDictIo.cpp:165` / `:180` / `:197`（`IsUserDictExportAcceptable` 内 `:200-202` 以 `CountUserDictDataRows(backup_text) > 0` 与 D2 合流） | ✔ |
| 决策 2：备份前后双探测 + 只认本轮被改写者 | `CloudRimeUserDictBackend.cpp:422-429`（备份前采集 `before`）→ `:431` `SafeBackupUserDict` → `:436` `FindFreshenedSnapshotIndex` → `:437-440` 无合格候选 ⇒ `++stale_skipped` + `continue`（**不回退**） | ✔ |
| 决策 2：诊断行 | `CloudRimeUserDictBackend.cpp:468` `userdict snapshot_stale_skipped=` | ✔ |
| 决策 2：归属优先 | `:270-271` `IsUserDictSnapshotOwnedByUserId` 命中记 `first_owned`；`:274-276` 优先返回 `first_owned` | ✔ |
| 决策 3：删除 `FindSnapshotFile` | 函数本体已删；全仓仅 1 处**注释**残留（`:245`） | ✔ |
| 决策 4：禁止的修复方式 | 本轮确认落码**未**含提阈值 / 吞异常 / 跳断言 / 放宽比较 / 只加日志充数 | ✔ |

⇒ **ADR 0082 全部决策在位**，且第 3 代之后**无人改动该写集**（见 §7.3 git 差分）。

---

## 5. 判据③：12 条新用例仍成立（PASS）

- 现码 `test/TestFluxingCloud/TestFluxingCloud.cpp:6610` `TestUserDictSnapshotFreshnessGuards()`；断言字符串 `"P0-S3 ` 行数 = **12**（①×2 / ② / ③ / ④×3 / ⑤×3 / ⑥ / ⑦）；测试调用点 1 处（`:6974`）。
- 门禁输出探针：本环重跑日志中 `[PASS] P0-S3` 命中 **12** 条 ⇒ **探针确实执行到新用例**，不是上一轮旧 exe 假绿。

⇒ 判据③ **PASS**。

---

## 6. 判据④：短路鉴别力实验证据仍成立（PASS · 本环**不重做**实验）

实验日志（第 3 代留存，本环逐字回读）：

| 样本 | 文件 | bytes | sha256 | 结论行 |
|---|---|---|---|---|
| 绿态 | `tmp\relay03\gate-test-20261129.log` | 59,236 | `589616197D38AACD68079446014549640B8BB0F2611930DA1E896830572B2CB1` | `RESULT: PASS=1059 FAIL=0` / `VERDICT: ALL PASS` / `[PASS] P0-S3` × 12 / `[FAIL]` 0 行 |
| 红态 | `tmp\relay03\gate-test-short-20261129.log` | 59,234 | `F9CF81968D1AFC3BB6967ADBE18BF65D54EFD543D6F1E73B0FBB606471AEB02B` | `RESULT: PASS=1050 FAIL=9` / `VERDICT: FAILED` / `[PASS] P0-S3` 仅 7 条（12−5） |

红态 9 条 `[FAIL]` 逐条可回读（**判别力成立**）：

- 新用例 5 条：`P0-S3 ②：与备份前完全一致 ⇒ 判陈旧（不得导出）`、`P0-S3 ③：备份后文件不存在 ⇒ 判不可用`、`P0-S3 ⑤：陈旧快照即便内容非空 ⇒ 导出侧不判成功`、`P0-S3 ⑥：还原侧空段被拒、正常段保留（ADR 0078 D3）`、`P0-S3 ⑦：导出侧空备份被丢、正常备份保留（ADR 0078 D2）`；
- 既有 ADR 0078 用例 4 条：`P0 ②：只保留 1 段` / `P0 ②：2 段被判为空（计数正确）` / `P0 ②：一段不留 ⇒ 返回 false（调用方据此判失败）` / `P0 ②：全部为空时计数正确`
  ⇒ **证明 ADR 0078 的 D2/D3 是活代码、不是死代码**。

**短路标记残留清理**（`## AS.4` 登记项复验）：4 个源文件 `SHORT-CIRCUIT-POINT` 命中数全为 0 ⇒ `MARKER_REMAIN=0` ✔；带标记副本留档 `tmp\relay03\CloudUserDictIo.marked.cpp`（16,222 B）与实验脚本 `tmp\stage3-patch.ps1`（22,066 B）**均在盘上**（不入库，可复现）。

⇒ 判据④ **PASS**（**本环未重做短路实验**：短路会改源码，违反本环零改动约束；证据以留存日志 + 残留归零承担）。

---

## 7. 判据⑤：门禁复跑仍为绿（PASS · 本环实测）

### 7.1 本轮实测（脚本 `tmp\relay04\stage3-gate-rerun-20261201.ps1`，日志 `tmp\relay04\stage3-recheck-gate-20261201.log`）

| 判据 | 本轮值 | 结论 |
|---|---|---|
| `EXE_EXIT` | `0` | ✔ |
| 门禁 `RESULT` | **`PASS=1059 FAIL=0`** | ✔ |
| 门禁 `VERDICT` | `ALL PASS` | ✔ |
| `UFFFD_COUNT` | `0` | ✔ |
| `CLANGFORMAT_HUNK_DRIFT` | `0` | ✔ |
| `CLANGFORMAT_WHOLEFILE_DRIFT` | `3`（`CloudSyncService.cpp` / `CloudRimeUserDictBackend.cpp` / `TestFluxingCloud.cpp` —— HEAD 存量，**不参与判绿**） | 不判 |
| 门禁日志 `[PASS] P0-S3` | **12** | ✔ |
| 门禁日志 `[FAIL]` 行 | **0** | ✔ |
| 结束标记 | `=== GATE P0 RUN END ===` 存在 | ✔ |

跑前设 `$env:FLUXING_CLOUD_SYNC_BUCKET_PHASE='0'`（避免测试进程继承 User 级相位 ⇒ 成批假失败）；门禁脚本 `reports\fluxing-br-1g\gate-p0-run.ps1` 经扫描**不含** `Stop-Process` / `taskkill` / `wrangler` / `Invoke-RestMethod` / `curl` / `Remove-Item` ⇒ 只跑测试 exe + 静态判据，**不动生产、不杀 WeaselServer**。

### 7.2 exe 未重编仍可信（防假绿论证）

| 项 | 值 |
|---|---|
| exe | `Release\TestFluxingCloud.exe` / 1,094,656 B / mtime `2026-11-29T11:14:46` / sha256 `E331C54023FD6C87A07DE14639134078D7738F21540275437266785E58D1B0E4` |
| 4 个源文件最新 mtime | `2026-11-29T11:14:13` ⇒ `EXE_NEWER_THAN_SOURCES=True` |
| 写集差分 | `git diff --stat ea00cbe..HEAD -- WeaselServer/Cloud test/TestFluxingCloud` = **空** ⇒ 第 3 代落码自 `ea00cbe` 起**无人改动** |
| 交叉印证 | 该 exe sha256 与阶段 1 确认环（`## AV`）记录的 `EXE_SHA256` **逐字相同** ⇒ 同一份镜像 |

⇒ 现 exe 即代表当前 HEAD ⇒ 本轮门禁结果可直接作为 `## AS` 门禁结论的现时证据。

### 7.3 git 现状（本环零改动证明）

- `HEAD = 4b67d93ca38932307fb797424dc0e6a5086c3269`（阶段 2 收口提交），分支 `feat/100-cloud-sync`。
- `git status -sb`：工作树改动**全部为未跟踪产物**（`reports/**`、`release/**`、`docs/relay/archive/`、台账补丁 json、`*.rc`、`docs/design/quickpanel-v6/design-demos/*.html`、`scripts/verify/*.ps1` 等）+ ` m librime`（子模块指针，`git diff --stat` = 0 insertions / 0 deletions）。
- ⇒ **本环零产品代码改动成立**。

---

## 8. 本环新发现（只读旁证 · 诚实登记）

判据④（桶侧不得旧于本地）属阶段 2 判据，本环**只做只读旁证，不重判**：

- 真实侧车 `D:\Program Files\fluxing\user1\fluxing\fluxing-cloud-sync.state`：12,284,547 B / mtime `2026-12-01T16:25:28` / sha256 `C1A35692B56DA0E8F1354D008D46F773D199E83AC42D2698B6A93CE48F3FFB9D`（阶段 2 环 15:22:09 读数 = `79F5BDD6…` ⇒ 侧车继续前进）；rows **94,589** / brows **1,024** / `s2:` **94,589** / `phase=0` / `seq=93006`（阶段 2 环 92,990 ⇒ +16）/ `bseq=4872`。
- 行级 HLC：distinct **19** / max `1796109547322`；**> 桶侧 max（`1795771282333`）= 134 行**（与阶段 2 环**同值**，**未再扩大**）；恰为 `1795831246978` = **10** 行；> cutoff（`1795565189774`）= **54,621**。
- ⇒ **判红维持且未进一步加剧**；**不改判、不改口径、不改 cutoff**（cutoff 前移 = 人工裁定）。

**10 条红行身份复验**（`## AS.7` 的前提是否仍成立）：当前侧车恰有 **10** 行 `hlc_ms = 1795831246978`，键集与 `## AS.7` 登记**逐字一致**（`地` / `得` / `打折` / `知识地图` / `血糖` / `记得` / `谁` / `调` / `这` / `这几轮`），且各带 `s2:` 语义指纹：

| # | 键 | `s2:` 指纹 |
|---|---|---|
| 1 | `rime_ice\t地` | `s2:947c36556e902404f9be78ce0053f741e9db98d844b5a67e4b3e50deece1e0e9` |
| 2 | `rime_ice\t得` | `s2:c636dea7e36485bd0f7e17c4ae5ad2f750e03d216f3a7ceac2dfce334904eada` |
| 3 | `rime_ice\t打折` | `s2:425601eb58136fd8c5feb5210d1831c733451f789c1d02b32bfeb45938e14a63` |
| 4 | `rime_ice\t知识地图` | `s2:3d9c4c1051eb782c6648d37226dd7f51402e687229a48286a6d3b42f655b2fb0` |
| 5 | `rime_ice\t血糖` | `s2:bb65df183af49e513a0dbd2d2a3888b0c26e6cbfc10f5fd01331d7aecfec488b` |
| 6 | `rime_ice\t记得` | `s2:ce8934f1a2bfab6db70d2ec7d2dc3c68483737007f49ba172150a8005088adc3` |
| 7 | `rime_ice\t谁` | `s2:11652bca339d83d736c66fc136b9c6b9f1d460f8c048cdf4befab76dd188231a` |
| 8 | `rime_ice\t调` | `s2:ef8e6dc855e7868c54652dbfa2a4d2e3f5c7c01ccefc3664a2eaaf006ef07fc3` |
| 9 | `rime_ice\t这` | `s2:80664a1fa696565d403c9060ea469d825f48af2adb0ef4b8018e355e61c393cf` |
| 10 | `rime_ice\t这几轮` | `s2:d02f2e22e9cd137192be66be4adeff48d878a79a1d4e45b585a75a140d7ed167` |

⇒ `## AS.7` 的「10 条 = 真实内容变更」归因**前提仍成立**（指纹可复现、红行身份不变）；归因标签 `RED_bucket_hlc_exceeds_cutoff` 维持。

---

## 9. 三档结论（协议 §2 第 3.1 步要求）

### 9.1 已验证（盘上回读、可复现）

1. `## AS` 五项判据对应的**全部证据**在当前时点仍成立（门禁、短路日志、落码、用例、机制定性）。
2. ADR 0082 落码在位且**自 `ea00cbe` 起无人改动**（git 差分为空 + exe 未重编仍代表 HEAD）。
3. 门禁当轮实测绿：`PASS=1059 FAIL=0` / `UFFFD_COUNT=0` / `CLANGFORMAT_HUNK_DRIFT=0`。
4. ADR 0078 的 D2/D3/D4/D5 一行未动；短路标记残留 0。
5. 本地词典**未被读空**（快照 data 94,611 行、侧车 94,589 行，均 ≫ 67）。
6. 侧车仍 `phase=0`、User 级 `FLUXING_CLOUD_SYNC_BUCKET_PHASE=0` ⇒ 桶阶段 3/4 **未启用**。

### 9.2 推断（基于已验证事实的合理结论，非直接实测）

1. 第 3 代阶段 3 的**修复成果至今未被任何后续提交推翻** ⇒ 切源硬前置「P0 假空：失败复现用例 + 通过用例均在门禁内可复跑」**满足**。
2. `## AS.7` 的 10 条红行归因（真实内容变更）**继续有效**，可直接用于阶段 6 的闸门说明。

### 9.3 未验证 / 诚实边界（本环**不得**宣称）

1. **精确逐键四分类**（`equal / newer / older / unmapped`）**未在本环重算** —— 需按凭据派生 MAC key 重跑取证 runner `classify-r2-reread.ps1` ⇒ 本环**明令不重跑**；判据④ 的逐键结论沿用 `## AR` 缓存 + 阶段 2 环 `## AW` 结论 + 本环三条只读旁证（AR 证据 sha256 未变 / 云端桶键集未变 / 侧车 HLC 分布）。
2. **ADR 0082 真机未触发** —— `## AS.6` 已诚实登记「装机窗口内未命中任何 `userdict snapshot_stale_skipped` 诊断行 ⇒ 护栏在真机未被触发」；本环**不重做真机轮** ⇒ 该诚实边界**继续有效**，**不得**宣称「护栏已在真机生效」。
3. **本环未出包、未装机、未动版本号** ⇒ 1.3.15 三处 sha256 全等结论沿用 `## AS.6`，本环不复验。
4. **生产 D1 / R2 / Cloudflare 本环零查询、零写入** ⇒ `sync_items` 新鲜值沿用 **60,176**（阶段 2 环回读）；本环**未独立复核该值**。
5. **阶段 6 三条人工前置未裁定**、§1.3 条款 3 **cutoff 前移待人工裁定**、ECS env `WRITE_BUDGET_ROWS_PER_DAY=80000` vs 拍板 20,000 差异（改它要重启服务，阶段 4 不做）—— 全部**原样移交**。

---

## 10. 红线现状（不变 / 未改记）

- **AC-09 仍 FAIL，不得改记**（只有日志出现 `AC09_VERDICT=PASS` 才可改）；**AC-212 / AC-215② 未判定**；**AC-213 / AC-214 永久退役**。
- **判据④ 判红（`bucket_older=10`）维持**（阶段 2 环已裁），本环只读旁证显示**本地超前行数 134 未再扩大**；**阶段 6 放行前必须重过该闸**。
- **桶相位冻结 0/1**：`FLUXING_CLOUD_SYNC_BUCKET_PHASE` = 3（切读）/ 4（退役）**永不启用**；规则 1 盲区未修 ⇒ **不得切读**。（桶相位 ≠ 接力阶段。）
- **生产 D1 / R2 / Cloudflare 本环零写入**；未动用户词典数据 / 注册表（`HKLM\Software\Fluxing\Weasel`、`HKCU\Software\Fluxing` 均未清）；**未杀 / 未重启 `WeaselServer`**（pid **64536**，启动 `2026-12-01T07:51:59`，与阶段 2 环同 pid）。
- 本环**零产品代码改动 / 零出包 / 零装机 / 零生产写**。

---

## 11. 本轮工具坑（勿重踩）

1. **bash 工具在本机落到 PowerShell 语义**：`cd X && …`、`<<EOF` heredoc、`pwsh -Command "…"` 内联 `$` 全部被吞或报错 ⇒ **逻辑一律写进 `.ps1` 再 `-File` 跑**（与 `## AW.5` 坑 2/3 同源）。
2. **`pwsh -NoProfile -Command` 传参需转义 `$`**（`\$_.LineNumber` 在 bash 层被解释）⇒ 直接用脚本文件。
3. **门禁 exe 复用判据**：写集未变 + exe mtime 晚于全部源文件 ⇒ 可不重编直接跑门禁（省一次 msbuild）；**必须**同时给出 `git diff --stat <阶段3commit>..HEAD -- <写集>` 为空这一条，否则假绿。
4. **缓存 D1 JSON 结构** = `[{ "results": [...] }]` ⇒ 解析须取 `$j[0].results`。
5. **侧车行格式** = `row\t<text_key>\t<hlc_ms>\t<counter>\t<device>\t<s2:…>`；文本键内含**字面** `\t` ⇒ 切分只按真实制表符。
6. **git 推送通道**：仓库级 SOCKS5 代理链**当前断**（`TLS unexpected eof`），**直连可用** ⇒ 走**直连覆盖**（`git -c http.proxy= -c https.proxy= …`），**不改用户全局 git config**（与 `## AW.5` 坑 1 同源，本环再次适用）。
7. **台账闸门两次提交**：`append_stage` 必须与 `stage_done` **分两次**提交（单 patch 合带 ⇒ `stage_not_found`）；每次提交前先 `-Action status` 取 sha。
8. **`relay-lock.ps1 -Action adopt` 回显 `stage=1`**（未显式传 `-Stage`）⇒ 属锁元数据，**不是**接力阶段判据；接力阶段号一律以台账 `current_stage` 为准。

---

## 12. 移交下一环（阶段 4 = 真实重心）

- 下一环 = **relay-04of06 · 阶段 4「R2 对象体核对与搬运」**；顺序与硬判据见 `docs\plan-relay.md` §2 阶段 4 续跑要点 + handoff `## AT.4`（搬运/回滚设计）+ `## AT.5`（工具坑）：
  1. **重跑 recon 刷新**（ECS 枚举 + D1 新鲜值确认无漂移；`sync_items` 新鲜值 = **60,176**）；
  2. **把 `## AT.4` 回滚方案正式落文档**；
  3. **R2 逐 key 存在性核对**（取不到 key ⇒ 硬判据不成立 ⇒ **停链回问**）；
  4. **migrate**（throttle 4 下载；逐件 `size == cipher_len + sha256` 校验；单 tar + scp；远端 sudo 解包 / chown / chmod）；
  5. **verify**（`compare.csv` 1,024 行期望 vs 实际，**两端差分 = 0**）；
  6. 按 `docs\plan-relay.md` §3 收尾六步收口转阶段 5。
- 「可解密回读」**诚实登记未判定**（E2E 无解密密钥、`AUTH_PEPPER` 生产值不可获得 ⇒ 服务端结构性不可行），留待阶段 6 客户端真机轮 ⇒ **不得自称 PASS**。
- 硬前置未变：**桶相位冻结 0/1**（3/4 永不启用）；规则 1 盲区未修 ⇒ 不得切读；**AC-09 仍 FAIL 不得改记**；AC-212 / AC-215② 未判定；判据④ 判红（`bucket_older=10`）阶段 6 放行前必须重过；cutoff 前移 = 人工裁定。
- 未闭环遗留（不阻塞阶段 4）：`reports\relay-stage2-wb\wb-probe.ps1 -Stage cleanup` 未跑；侧车 phase 写回验证等自然启动；阶段 6 三条人工前置未裁定；§1.3 条款 3 cutoff 前移待人工裁定；ECS env `WRITE_BUDGET_ROWS_PER_DAY=80000` vs 拍板 20,000 差异（改它要重启服务，阶段 4 不做）。
