# 阶段 1 · 确认环（relay-01of06 · 第 3 代链 · 2026-11-29）

- 日期：2026-11-29
- 会话：`mvs_35c1e366f2594d138162664869c7ea7f`（链标识 `relay-01of06`）
- 性质：**只读复核轮**。零产品代码改动、零出包、零装机、零生产写（未动 D1 / R2 / Cloudflare / 用户词典）。
- 依据：`docs/plan-relay.md` §2 阶段 1 + `docs/relay/stage-2-rulings-20261127.md` §7.3 + handoff 顶节 `## AP`（链换代）。

## §0 结论

**三件判据 3/3 PASS ⇒ 阶段 1 完成，链条推进到阶段 2。**

| 判据 | 目标 | 实测 | 判定 |
|---|---|---|---|
| ① | `1d86d8c` 是 HEAD 的祖先 | `git merge-base --is-ancestor 1d86d8c HEAD` 退出码 **0** | **PASS** |
| ② | 门禁四行复跑全绿 | `PASS=1047` `FAIL=0` `UFFFD_COUNT=0` `CLANGFORMAT_HUNK_DRIFT=0` | **PASS** |
| ③ | 阶段 1 结论仍成立 | `1d86d8c..HEAD` 结论面仅 **1 个提交**（`35fbdfa`），逐条比对后 **不推翻**任何结论 | **PASS** |

## §1 状态机与锁（执行前基线）

- `docs/relay.json`：`status=running` / `current_stage=1` / `max_stages=6` / `stages=0` / `sessions=0` / `notes=0`，`sha256=B7B5BE8F1F0F69BCC32DB8A33F075BD29ED6D108D97E946C25690AA51F6F9CBD`（bootstrap 态）。
- 互斥锁：`state=LIVE holder=start-relay:542432 prev_holder= stage=1 ttl_s=1800`（启动器进程持有，本环按协议接管）。
- 分支 `feat/100-cloud-sync`；执行前 HEAD = `50f8faaafcd6aa6f08cc68a51411ec07c94e3d4f`；远端 `kizemo refs/heads/feat/100-cloud-sync` = **同一 SHA**（执行前远端与本地一致）。
- 校验结论：`status==running` ✓ / `current_stage==1` ✓ / `1 <= max_stages=6` ✓ ⇒ **允许推进**。

## §2 判据① —— 祖先检查

```
git merge-base --is-ancestor 1d86d8c HEAD   ->  ANCESTOR_EXIT=0
git log -1 --format='%h %ad %s' 1d86d8c
-> 1d86d8c 2026-11-27 11:10:49
   feat(WeaselServer): 规则 1 v2 改用桶空间库存证据 + F3 桶端点 HTTP 状态诊断行
```

**VERDICT：PASS。** 上一修复轮的成果提交仍在 HEAD 的祖先链上，未被 rebase / reset / force-push 移出。

## §3 判据② —— 门禁四行复跑

执行口径（严格按 `docs/RELAY-ADAPTATION.md` §4 + `plan-relay.md` §2 阶段 1 第 2 条）：

1. `$env:FLUXING_CLOUD_SYNC_BUCKET_PHASE = '0'`（实测 `PHASE_ENV=0`）—— 防止测试进程继承 User 级桶相位造成成批假失败。
2. **单独** msbuild 测试工程并显式带 `SolutionDir`（`weasel.sln` 不含 `TestFluxingCloud`，漏带会跑上一轮旧 exe = 假绿）：
   `MSBuild.exe test\TestFluxingCloud\TestFluxingCloud.vcxproj /p:Configuration=Release /p:Platform=x64 /p:SolutionDir=F:\soft\00selfmade\rime_claude\ /m /v:m /nologo`
   → `MSBUILD_EXIT=0`（输出 `TestFluxingCloud.vcxproj -> ...\Release\TestFluxingCloud.exe`）。
3. `pwsh -NoProfile -ExecutionPolicy Bypass -File reports\fluxing-br-1g\gate-p0-run.ps1`

实测四行（判定只看这四行，**不看** `$LASTEXITCODE`）：

```
PASS=1047 FAIL=0
OUT| RESULT: PASS=1047 FAIL=0
OUT| VERDICT: ALL PASS
UFFFD_COUNT=0
CLANGFORMAT_HUNK_DRIFT=0
CLANGFORMAT_WHOLEFILE_DRIFT=3
GATE_EXIT=0
EXE_EXIT=0
```

判绿条件 `PASS >= 1014` 且 `FAIL = 0` 且 `UFFFD_COUNT = 0` 且 `CLANGFORMAT_HUNK_DRIFT = 0` —— **四条全部满足**（实测 `PASS=1047`，比门槛多 33；这 33 = `35fbdfa` 新增 `TestBucketPullRetry` 用例的断言数，与该提交自报「基线 1014，+33」逐字吻合）。

**防假绿三项交叉核验（全部盘上回读）**：

| 检查 | 实测 | 含义 |
|---|---|---|
| exe 时间戳 vs 源码时间戳 | exe `2026-11-27T14:33:16`；三份源文件最新 `2026-11-27T14:32:45` ⇒ `EXE_NEWER_THAN_ALL_SRC=True` | msbuild 判定 up-to-date 有效，exe 晚于全部源文件 |
| exe **内容**含新用例 | UTF-8 内容探针命中 `退避` 与 `第 1 次重试前等 1 s` 两条中文断言（`35fbdfa` 新增 `TestBucketPullRetry` 的断言文案）⇒ `EXE_HAS_NEW_CASE=True` | **不是「旧 exe 静默复用」**：exe 确实含 `1d86d8c` 之后新增的用例 ⇒ `PASS=1047` 是真值 |
| 结论面工作树洁净度 | `git status --porcelain --untracked-files=no -- WeaselServer/Cloud test/TestFluxingCloud` ⇒ `TRACKED_DIRTY_LINES=0` | 磁盘源码 == HEAD 源码 == 生成该 exe 的源码 |
| exe 指纹 | `Release\TestFluxingCloud.exe` size `1,089,536` / sha256 `7FCC633CFC7BF875BC3D23E3E11103237AA569217B0E8622249D3B9377C3A44D` | 盘上回读 |

旁证：`CLANGFORMAT_WHOLEFILE_DRIFT=3`（`CloudSyncService.cpp` / `CloudRimeUserDictBackend.cpp` / `TestFluxingCloud.cpp` 三份**整文件**漂移，与上一轮逐字相同的三个文件）。该值属 HEAD 存量，**不进判据**（判据只认 hunk 级漂移 = 0），本轮不重排、不整文件格式化。

**VERDICT：PASS。**

## §4 判据③ —— 阶段 1 结论面的逐条比对

```
git log --oneline 1d86d8c..HEAD -- WeaselServer/Cloud test/TestFluxingCloud
-> 35fbdfa WeaselServer: bucket pull 同页有限重试修缺陷①-1 并升版 1.3.14
```

与上一轮确认环（`docs/relay/stage-1-confirm-20261127.md` §4 的 `LOG_LINES=0`）**不同**：本轮结论面有 **1 个提交**的改动，故按 `plan-relay.md` §2 阶段 1 第 3 条走「**改动逐条比对后不推翻其结论**」分支。

`35fbdfa` 改动面（盘上回读）：

```
WeaselServer/Cloud/CloudSyncService.cpp    |  68 +++++++--
WeaselServer/Cloud/CloudSyncService.h      |  65 +++++++-
test/TestFluxingCloud/TestFluxingCloud.cpp | 235 +++++++++++++++++++++++++++++++++++++
3 files changed, 353 insertions(+), 15 deletions(-)
```

**逐条比对表（结论面 = `docs/relay/stage-1-inventory.md` 的全部裁定）**：

| 阶段 1 结论（`stage-1-inventory.md`） | `35fbdfa` 是否触及 | 核验手段（盘上回读） | 是否被推翻 |
|---|---|---|---|
| §9.4 规则 1 v2 闸门（`BucketRemoteViewIncomplete` / `BucketHasUnprovenEntry` / `inventory_complete` / `unproven_keys`） | **否** | `git show 35fbdfa -- CloudSyncService.{cpp,h}` 全文匹配上述 4 个标识符 ⇒ `RULE1_FUNCTIONS_TOUCHED=0` | **否** |
| §9.2 A-0 事实：桶推路径不分配条目 HLC（R1 未被绕过）、侧车 HLC 无条件沿用 | **否** | 匹配 `PushChangedBuckets` / `HlcTick` / `HlcObserve` / `s2:` / `Semantic` / `sidecar` ⇒ `PUSH_HLC_SEMANTIC_TOUCHED=0` | **否** |
| §9.4 F3 可观测性：桶端点 HTTP 状态诊断行（`bucket pull page=` / `bucket push page=`） | **是（仅加 `retry=<n>` 后缀）** | 生产头 `CloudSyncService.h:689` `std::string line = "bucket pull page=" + ...` ⇒ **前缀逐字保留**；`:750` `bucket push page=` 保留；`:669` `bucket phase=` 保留；`:856` `bucket quota held_unproven=` 保留 | **否**（4xx 早退行与旧日志逐字一致，探针 v4 前缀正则不破） |
| §9.4 规则 1 v2 判定落点收敛到生产头 inline（宪法 R7） | **是**（重试辅助同样落生产头） | `CloudSyncService.h:1885-1965` 区域（`BucketPullRetryable` / `BucketPullRetryDelayMs` / `kBucketPullMaxRetries`） | **否**（方向一致：生产与单测同源） |
| §9.3 B 定性：926 条缺口收敛为 1 条（`A=0` / `B_local_unknown=1` / `C=0`） | **否** | 该结论来自只读分类脚本产物，代码面未触及分类/映射逻辑 | **否** |
| §9.6 判据④ 状态 | **否** | 判据④ 已在 handoff `## AP` 用**推送后新快照**重判 PASS 并作废旧 FAIL（时间戳错位假红）；本轮不改该结论 | **否** |
| §9.8 门禁基线 | **是（预期内抬高）** | `PASS` 1014 → **1047**（+33 = `TestBucketPullRetry` 9 断言 + 既有用例联动），`FAIL=0` | **否**（抬高而非回归） |

**比对结论**：`35fbdfa` 是 `plan-relay.md` §5 D-4 裁定的**「接力阶段 2 前半段：缺陷 ①-1 无重试」实现**，方向与阶段 1 裁定一致（桶拉重试只影响**传输层重试次数**，不改 HLC 分配、不改语义指纹口径、不改规则 1 闸门）；F3 诊断行前缀逐字保留 ⇒ **不推翻 `stage-1-inventory.md` 的任何一条结论**。

**VERDICT：PASS。**

## §5 判据性质说明（防自欺）

判据③ 在本轮是「**逐条比对后不推翻**」，**不是**对阶段 1 结论正确性的独立复验。阶段 1 的四道判据结论中，判据① / ② / ③ 的原始取证窗口（2026-11-27 上午）不因本轮而重取；判据④ 已由 handoff `## AP` 用推送后新快照独立重判 PASS。

## §6 本轮明确未做 / 未验证

- 未跑真机四判据（①4xx/5xx、②全分页、③桶推执行证明、④桶侧不得旧于本地）—— 属阶段 2（且判据④ 已由 `## AP` 判 PASS）。
- 未出包、未装机、未升版（版本仍 `1.3.14`）；未改任何产品代码或测试代码。
- 未读写生产 D1 / R2 / Cloudflare；未动 `RimeUserDir` / `InstallDir`；未杀 / 未重启 `WeaselServer`。
- `CLANGFORMAT_WHOLEFILE_DRIFT=3` 未处理（HEAD 存量，见 §3 旁证）。
- 未验证项：`reports\relay-stage2-wb\wb-probe.ps1 -Stage cleanup` 仍待跑（生产残留：探针账号 + `sync_items` 20,000 行 + R2 1 个 32 B 对象）；侧车 `phase` 写回 `0` 仍待**自然**启动后回读（禁杀进程）。
- 盘上登记（未处理、未删除）：未跟踪文件 `True`（263 B / `2026-11-27 13:05:35`）与 `docs/relay/patch-relay0*.json` 系列、`docs/relay/archive/`（未跟踪）—— 属上一链遗留，**不在本环写集**，未动。

## §7 阶段 2 的前置条件（交给 relay-02of06）

1. **阶段 2 语义 = 零改动复核**：按台账 `stage_titles[1]` 与 handoff `## AP`，判据④ 已于 2026-11-29 用推送后快照重判 PASS ⇒ 阶段 2 只做**零改动复核**（不写代码、不出包、不装机）。
2. 复核对象 = handoff `## AP` 顶节的四样本判绿结果（`live` 94,589 / `equal` 94,589 / `bucket_newer=0` / `bucket_older=0` / `unmapped=0`），证据在 `reports\fluxing-br-1g\stage2-judge4-reread-verdict.md` 与 `judge4-v2-older-attrib-reread.tsv`（**仅表头** = older 空集）。
3. **判据文本缺陷仍在**：`docs/relay/stage-2-rulings-20261127.md` §1.3 ③ 的字面表述（「任一 `bucket_hlc.ms > cutoff` 即红」）与判绿定义自相矛盾（`## AP` 实测 54,576 条 `> cutoff` 全落 `equal`）⇒ 复核时按「**每一条 `bucket_older` 行的 HLC 必须 ≤ 截止值**」执行；**本轮未改该文件**（用户未选「先改文本再定」）。
4. 桶阶段 `FLUXING_CLOUD_SYNC_BUCKET_PHASE` **3（切读）/ 4（退役）仍禁**；规则 1 盲区未修（`inventory_complete` 只看「拉到底了」，`unproven_keys` 不收「远端桶读不出来」的键）⇒ 不得切读。
5. 门禁基线现值 = `PASS=1047 FAIL=0`（阶段 3 的判绿门槛 = `PASS >= 951`，含新增用例）。
6. 红线不变：**`AC-09` 仍 FAIL 不得改记**（只有日志出现 `AC09_VERDICT=PASS` 才可改）；`AC-212` / `AC-215②` 未判定；`AC-213` / `AC-214` 永久退役；生产 D1 / R2 / Cloudflare 只读；不动用户词典数据；`WeaselServer` 绝不杀不重启。

## §8 证据路径（`reports/**` 不入库）

| 文件 | 作用 |
|---|---|
| `reports\fluxing-br-1g\stage1-confirm-msbuild-20261129.log` | 单独 msbuild 测试工程输出（`MSBUILD_EXIT=0`） |
| `reports\fluxing-br-1g\stage1-confirm-gate-20261129.log` | 门禁四行原文（703 B） |

盘上可复现命令：`git merge-base --is-ancestor 1d86d8c HEAD`；`git log --oneline 1d86d8c..HEAD -- WeaselServer/Cloud test/TestFluxingCloud`；`git status --porcelain --untracked-files=no -- WeaselServer/Cloud test/TestFluxingCloud`。
