# 接力 prompt — BR-①g 接力链（第 3 代 · 2026-11-29）· 阶段 3「P0 假空修复」已收口 · 从阶段 4 起步（R2 对象体核对与搬运）

> 本文件只给指针，不复述 handoff 内容。背景 / 目标 / 进度 / 计划 / 裁决全文见下列文件；**人工裁决全文 = `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` §5**。

> **阶段 3（P0 假空修复）已收口**：机制定性、ADR 0082 落码、12 条新用例、短路鉴别力实验、门禁四行、出包装机与真机取证的**逐项结果**，全部在 **handoff 顶节 `## AS`（最新，先读）** 与 `F:\soft\00selfmade\rime_claude\docs\relay\stage-3-p0-fakeempty.md`。
>
> **阶段 2 移交的那条问题已回答**：那 10 条本地前进 = **真实内容变更**（`SemanticFingerprint` 口径 10/10 实证），**不是**假空 / 快照副作用导致的重锚或重分配 ⇒ 判红归因 `RED_bucket_hlc_exceeds_cutoff` **维持不改**。**但判据④ 当前仍判红（`bucket_older=10`），该红项并未解除** ⇒ 阶段 6 放行前必须重过该闸；**cutoff 是否随最新桶批次前移仍是人工裁定**，链内环不得自行改裁定文本。

## 当前状态（盘上回读，勿凭转述）

- 台账 `F:\soft\00selfmade\rime_claude\docs\relay.json` = `status=running` / `current_stage=4` / `max_stages=6`；`stages[]` 记阶段 1（`done`）/ 2（`done`，**含 ④ 判红的 verdict 字段**）/ 3（`done`）；**只经 `F:\soft\00selfmade\rime_claude\docs\relay\relay-ledger.ps1` 闸门改写，禁手改**；`sessions[]` / `notes[]` 记本链流水，`blocked_on[]` **为空**。
- **台账写入是「两段式」**：`stage_done=<id>` 要求 `stages[]` 里**已有**该 id 的条目（没有 ⇒ 闸门 `stage_not_found` 退出 2）⇒ 你的收尾要**两次闸门提交**：先 `append_stage`（id=4），再 `stage_done=4` + `stage_fields` + `notes_append` + `ledger_docs_append` + `bump_current_stage`。`append_stage` 只能在**自己那一环**做。
- 锁文件 `F:\soft\00selfmade\rime_claude\docs\relay\.relay.lock` 由上一环持有 ⇒ 起环后用 `F:\soft\00selfmade\rime_claude\docs\relay\relay-lock.ps1 -Action adopt -SessionId <本会话 id>` 接管，并每几轮 `-Action renew`。
- 阶段序列（**权威 = 台账 `stage_titles`，语义细则以 `docs\plan-relay.md` §2 为准**）：1 确认环（**已完成 PASS**）/ 2 判据④ 零改动复核（**已完成 · ④ 当前判红**）/ 3 P0 假空修复（**已完成**）/ 4 **R2 对象体核对与搬运（你现在这环）** / 5 PG 快照重导重灌与一致性核对 / 6 切源 W7 四段落地与收口交接（桶阶段相位冻结 0/1）。

## 必读（全路径，按序）

1. `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` —— §2 六段定义（**§2 阶段 4 = 你的活**）；§★ 本项目覆盖（**git commit / push 不是人工检查点**）；§3 每阶段收尾六步；§4 已知工具坑；§5 人工裁决全文。
2. `F:\soft\00selfmade\rime_claude\docs\archive\handoffs\handoff-2026-11-23-batch-br-write-amplification-and-zero-write-register.md` —— **顶节 `## AS` = 阶段 3 收口全文（最新，先读）**；`## AS.7` = 10 条红行归因；`## AR` = 阶段 2 复核收口（④ 判红）；`## AQ` = 阶段 1 确认环 3/3 PASS；`## AP` = 判据④ 改判 PASS（**只在其时点成立**）；`## P` / `## P-P` / `## AN` = 桶化客户端实现与升版出包装机配方。
3. `F:\soft\00selfmade\rime_claude\docs\relay\stage-3-p0-fakeempty.md` —— **阶段 3 产物**（口径订正 + 假空可达路径清单 + 反例尝试记录 R1–R5 + 还原语义订正 + 门禁四行 + 短路鉴别力实测）。
4. `F:\soft\00selfmade\rime_claude\docs\adr\0082-userdict-snapshot-freshness-and-ownership-guards.md` —— 本批 ADR（快照新鲜度 + 归属护栏，**Accepted**）；与 `F:\soft\00selfmade\rime_claude\docs\adr\0078-userdict-integrity-guards-against-empty-snapshot-restore.md` 合流（D2/D3 一行未动）。
5. `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-inventory.md` —— §15 = 阶段 2 产物（四判据重判裁定 + 归因轮实测 + 鉴别力三样本）；§1–§13 属更早口径，**旧节不得删改**。
6. `F:\soft\00selfmade\rime_claude\docs\relay\stage-1-confirm-20261129.md` / `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-rulings-20261127.md` / `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-decisions-sheet.md` —— 判据 v2 口径（**§1.3 ③ 已于 2026-11-29 按 D-1 澄清适用域：判红只针对 `bucket_older` 行，`equal` / `bucket_newer` 超 cutoff 不判红；原「字面矛盾」登记属过度解读，已订正**）+ 阶段 6 三条前置未裁定项。
7. `F:\soft\00selfmade\rime_claude\docs\adr\README.md` —— ADR 索引（**0078** P0 词典完整性 / **0079 已被占用，勿复用编号** / **0081** 判据④ 替代口径 Status=Draft ⇒ **人工未批，不得当已生效** / **0082** 本批 ADR）。
8. `F:\soft\00selfmade\rime_claude\docs\agent-relay.md`（协议四步义务与 `session_create` 配方）+ `F:\soft\00selfmade\rime_claude\docs\RELAY-ADAPTATION.md`（§4 门禁命令形状、§6 本项目覆盖）+ `F:\soft\00selfmade\rime_claude\docs\relay\RELAY-SOP.md`。
9. `F:\soft\00selfmade\rime_claude\.specify\memory\constitution.md` —— 法则层（R1–R9 / P1–P8）。
10. `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\` —— 盘上原始证据（**不入库**）。

## 本环硬约束（红线，逐字执行）

- **阶段 4 = R2 对象体核对与搬运**（`plan-relay.md` §2 阶段 4）：**先只读核对再动手**；对象体核对必须**逐对象**给「期望 vs 实际」对照，**禁止**用批量搬运掩盖差异；搬运前必须先出**可回滚方案**；**核对未过前不得写生产**。
- **写集**：`WeaselServer/Cloud/**` + `test/TestFluxingCloud/**`（如需改码）；**生产侧写入须人工单独授权**。**不动** `docs/relay.json`（只经闸门）、**不写用户词典数据**。
- **桶阶段相位冻结 0/1**：`FLUXING_CLOUD_SYNC_BUCKET_PHASE` = 3（切读）/ 4（退役）**永不启用**；**规则 1 盲区未修** ⇒ **不得切读**。（**桶阶段 3/4 ≠ 接力阶段 3/4**。）
- **`AC-09` 仍 FAIL 不得改记**（只有日志出现 `AC09_VERDICT=PASS` 才可改）；`AC-212` / `AC-215②` 未判定；`AC-213` / `AC-214` 永久退役；**判据④ 当前仍判红（10 条）⇒ 阶段 6 放行前必须重过该闸**。
- 生产 D1 / R2 / Cloudflare 默认**只读**（须写生产须人工单独授权）；**不得**执行服务端迁移；**禁止**从脚本调 `/v1/auth/refresh`（成功即轮轮换并撤销旧 refresh_token）⇒ 401 一律改「重读本机凭据库」重试。
- **绝不杀 / 重启 `WeaselServer`**（会重置 `startup_pending_`）；不并发跑会杀 `WeaselServer` 的 runner；真机取证只读侧车与日志。
- 门禁：单独 msbuild `F:\soft\00selfmade\rime_claude\test\TestFluxingCloud\TestFluxingCloud.vcxproj`（**显式 `/p:SolutionDir=F:\soft\00selfmade\rime_claude\`**；`weasel.sln` **不含**该工程 ⇒ 跑旧 exe 会假绿）+ `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\gate-p0-run.ps1`；跑前设 `$env:FLUXING_CLOUD_SYNC_BUCKET_PHASE='0'`；判绿 = `PASS=<n>` 且 `FAIL=0` + `UFFFD_COUNT=0` + `CLANGFORMAT_HUNK_DRIFT=0`（**不认 `$LASTEXITCODE`**）；**当前基线 `PASS=1059 FAIL=0`**（阶段 3 新增 12 条 `P0-S3` 断言）。防假绿必须另做 **exe 内容探针** + **exe mtime** + **结论面零命中**三件套。
- **新提交必须保持 `CLANGFORMAT_HUNK_DRIFT=0`**：用 `git clang-format --force HEAD -- <改动路径>`（**不带 `--force` 会因存在未暂存改动直接拒绝执行**，本轮踩过）；**不得整文件重排**（整文件漂移是 HEAD 存量，不参与判绿）。
- 出包 / 装机配方见 handoff `## P` / `## P-P` / `## AN`（版本号**四处**同步、`version.txt` **五处**口径、sha256 **三处全等**、静默装机 `INSTALL_EXIT=0`、`/D=` 必须**最后一个参数且不加引号**、NSIS 脚本 UTF-8+BOM+CRLF、`env.bat` 必须 `RELEASE_BUILD=1` 且**禁** `git describe --tags` 取版本号）。**当前运行时版本与安装路径见 handoff `## AS` §AS.6。**
- push 走**裸** `git push kizemo feat/100-cloud-sync` 与 `git ls-remote kizemo refs/heads/feat/100-cloud-sync`（仓库级 SOCKS5 已设好，**不要**加 `-c http.proxy=`）；硬判据 = `ls-remote` 与 `rev-parse HEAD` **逐字相等**；失败即停链记 `blocked`，禁 force-push / tag / 删分支。
- commit：Conventional Commits + 模块前缀（`WeaselServer | WeaselTSF | WeaselDeployer | cloud | docs | fluxing | installer | ci`）；**按路径显式 `git add`，禁 `git add .`**；`librime/`、`release/`、`reports/**`、`tmp/**`、`env.bat`、`msbuild*.log` **不入库**；提交前必跑 `git status -sb` + `git diff --stat`。
- 台账数字一律**盘上回读**；中间产物落文件、对话只留指针 + 结论；收口条目自带完整背景 / 目标 / 进度 / 计划 / 裁决；**接力 prompt 写在回答正文、不另建文件**；**单轮工具调用 > 40 次未收敛就停下写「未完成」并按停链分支收口**。
- 未闭环待办（不阻塞阶段 4，但不得遗忘）：`reports\relay-stage2-wb\wb-probe.ps1 -Stage cleanup` 已过额度窗口仍未跑；侧车 `phase` 写回 `0` 未验证（等自然启动，禁杀进程）；阶段 6 三条前置仍未裁定；**§1.3 条款 3 的 cutoff 是否随最新桶批次前移 = 人工裁定范围**。

## 一句话

先读 1–4 号文件，确认「阶段 1 确认环 3/3 PASS + 阶段 2 零改动复核收口（④ **当前判红 10 条**）+ 阶段 3 P0 假空修复已收口（ADR 0082 已落码、门禁 `PASS=1059 FAIL=0`、短路鉴别力成立、那 10 条 = 真实内容变更）+ 链在 `running/current_stage=4`」，再按 `docs\plan-relay.md` §2 执行**阶段 4「R2 对象体核对与搬运」**（先只读核对、逐对象给期望 vs 实际对照、出可回滚方案、再动手）；不许回头重做阶段 1 / 2 / 3，不伪造验收证据，证据落文件、对话只留指针与结论。
