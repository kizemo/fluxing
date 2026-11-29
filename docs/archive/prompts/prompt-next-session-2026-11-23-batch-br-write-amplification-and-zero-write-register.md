# 接力 prompt — BR-①g 接力链（第 3 代 · 2026-11-29 换代重启）· 阶段 2 零改动复核已收口 · 从阶段 3 起步（P0 假空修复）

> 本文件只给指针，不复述 handoff 内容。背景 / 目标 / 进度 / 计划 / 裁决全文见下列文件；**人工裁决全文 = `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` §5**。

> **阶段 2（判据④ 零改动复核环）已收口**：复核结论 = **判据④ 在当前时点判红**（`unmapped=0` ✔ / `bucket_older=10` ✘，10 条按 §1.3 条款 3 全部**不可归因**）。`## AP` 的 PASS **只在其自身快照对（2026-11-27 19:55–20:03）内成立**（当时 live 样本 94,589 键全 `equal`，**不是假绿**），但 2026-11-28 10:00:47 本地侧车有 **10 条**再前进、而云端桶自 2026-11-27 17:21:22 起**逐字节未变** ⇒ PASS 已失效。**本链不得写「判据④ PASS」，也不得据 `## AP` 宣称桶化验收全通过。** 详见 `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-inventory.md` §15 与 handoff 顶节 `## AR`。
>
> **这条红项要移交给你**：那 10 条本地前进究竟是「**真实内容变更**」还是「**假空 / 快照链路副作用导致的重锚或重分配**」**未取证** —— 这与阶段 3 的机制定性目标同向，**请在阶段 3 的只读定性里一并回答**。

## 当前状态（盘上回读，勿凭转述）

- 台账 `F:\soft\00selfmade\rime_claude\docs\relay.json` = `status=running` / `current_stage=3` / `max_stages=6`；`stages[]` 记阶段 1（`done`）与阶段 2（`done`，**含 ④ 判红的 verdict 字段**），**只经 `F:\soft\00selfmade\rime_claude\docs\relay\relay-ledger.ps1` 闸门改写，禁手改**；`sessions[]` / `notes[]` 记本链流水，`blocked_on[]` **为空**。
- **台账写入是「两段式」**：`stage_done=<id>` 要求 `stages[]` 里**已有**该 id 的条目（没有 ⇒ 闸门 `stage_not_found` 退出 2）⇒ 你的收尾要**两次闸门提交**：先 `append_stage`（id=3），再 `stage_done=3` + `stage_fields` + `notes_append` + `ledger_docs_append` + `bump_current_stage`。`append_stage` 只能在**自己那一环**做。
- 锁文件 `F:\soft\00selfmade\rime_claude\docs\relay\.relay.lock` 由上一环持有 ⇒ 起环后用 `F:\soft\00selfmade\rime_claude\docs\relay\relay-lock.ps1 -Action adopt -SessionId <本会话 id>` 接管，并每几轮 `-Action renew`。
- 阶段序列（**权威 = 台账 `stage_titles`，语义细则以 `docs\plan-relay.md` §2 为准**）：1 确认环（**已完成 PASS**）/ 2 判据④ 零改动复核（**已完成 · ④ 当前判红**）/ 3 **P0 假空修复（你现在这环）** / 4 R2 对象体核对与搬运 / 5 PG 快照重导重灌与一致性核对 / 6 切源 W7 四段落地与收口交接（桶阶段相位冻结 0/1）。

## 必读（全路径，按序）

1. `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` —— §2 六段定义（**§2 阶段 3 = 你的活**：机制定性只读 → 失败复现用例须先能红 → 修复 → 门禁 + 出包装机 + 真机；含四件目标与红线）；§★ 本项目覆盖（**git commit / push 不是人工检查点**）；§3 每阶段收尾六步；§4 已知工具坑；§5 人工裁决全文。
2. `F:\soft\00selfmade\rime_claude\docs\archive\handoffs\handoff-2026-11-23-batch-br-write-amplification-and-zero-write-register.md` —— **顶节 `## AR` = 阶段 2 复核收口全文（最新，先读）**；`## AQ` = 阶段 1 确认环 3/3 PASS；`## AP` = 判据④ 改判 PASS（**只在其时点成立**）；`## AN` = 第 2 代链阶段 2 收口与停链裁决；`## P` / `## P-P` = 桶化客户端实现与升版出包装机配方；`## AO` = 冲突核查轮。
3. `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-inventory.md` —— **§15 = 阶段 2 产物**（四判据重判裁定 + 归因轮实测 + 鉴别力三样本 + 时点对齐 + 证据清单 + 工具坑）；§14 = 第 2 代链阶段 2 收口全文；§1–§13 属更早口径，**旧节不得删改**。
4. `F:\soft\00selfmade\rime_claude\docs\relay\stage-1-confirm-20261129.md` —— 第 1 代链阶段 1 产物（三件判据逐条实测 + 门禁四行 + 防假绿三核验）。
5. `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-rulings-20261127.md` —— 四道判据 v2 口径（① `4xx=0` / ② 取最近完整轮 / ③ 桶推执行证明 / ④ `unmapped=0` 且 `bucket_older=0` 经四准入）。**§1.3 ③ 字面矛盾（待改述，未改）：文中「任一 `bucket_hlc.ms > cutoff` 即红」会把正常推送判红 ⇒ 执行时按「每一条 `bucket_older` 行的 HLC 必须 ≤ 截止值」。**
6. `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-decisions-sheet.md` —— 阶段 6 三条前置等未裁定项。
7. `F:\soft\00selfmade\rime_claude\docs\adr\README.md` —— ADR 索引（**0077** 桶级存储架构 / **0078** P0 词典完整性 / **0081** 判据④ 替代口径，Status=Draft/Proposed ⇒ **人工未批，不得当已生效**）；按索引取全文。
8. `F:\soft\00selfmade\rime_claude\docs\agent-relay.md`（协议四步义务与 `session_create` 配方）+ `F:\soft\00selfmade\rime_claude\docs\RELAY-ADAPTATION.md`（§4 门禁命令形状、§6 本项目覆盖）+ `F:\soft\00selfmade\rime_claude\docs\relay\RELAY-SOP.md`。
9. `F:\soft\00selfmade\rime_claude\.specify\memory\constitution.md` —— 法则层（R1–R9 / P1–P8）。
10. `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\` —— 盘上原始证据（**不入库**）；阶段 2 复核证据 = `judge4-v2-older-attrib-recheck-newbucket-20261129.tsv`（10 条红明细）+ `stage2-judge4-reread-verdict.md`（AP 轮判绿裁定书，**只在其时点成立**）。

## 本环硬约束（红线，逐字执行）

- **阶段 3 = P0 假空修复**（`plan-relay.md` §2 阶段 3）：① 机制定性**只读**（盘上重读 `WeaselServer/Cloud/**` 的导出 / 快照 / 还原 / 语义指纹四条链，产出「假空可达路径清单」+「67 条 vs 92,353 条的差异归因」；若结论 =「护栏已闭合」，**必须附反例尝试记录**，不得只写「没找到」）→ ② 失败复现用例（**必须先能红**：把 ADR 0078 两处护栏临时短路后该用例必须变红，短路仅限本地实验、**不入提交**）→ ③ 修复（**不得**用「提阈值 / 吞异常 / 跳过断言 / 放宽比较 / 只加日志」当修复；**不得**放宽或删除既有断言与用例）→ ④ 门禁 + 出包装机 + 真机取证。
- **写集**：`WeaselServer/Cloud/**` + `test/TestFluxingCloud/**`（出包另加 `version.txt` / `CHANGELOG.md`）。**不动** `cloud/fluxing-sync/**`（D1 已退役）、**不动** `docs/relay.json`（只经闸门）、**不写用户词典数据**。
- **桶阶段相位冻结 0/1**：`FLUXING_CLOUD_SYNC_BUCKET_PHASE` = 3（切读）/ 4（退役）**永不启用**；**规则 1 盲区未修** ⇒ **不得切读**。
- **`AC-09` 仍 FAIL 不得改记**（只有日志出现 `AC09_VERDICT=PASS` 才可改）；`AC-212` / `AC-215②` 未判定；`AC-213` / `AC-214` 永久退役；**判据④ 当前判红（10 条）⇒ 阶段 6 放行前必须重过该闸**。
- 生产 D1 / R2 / Cloudflare **只读**（须写生产须人工单独授权）；**不得**执行服务端迁移；**禁止**从脚本调 `/v1/auth/refresh`（成功即轮换并撤销旧 refresh_token）⇒ 401 一律改「重读本机凭据库」重试。
- **绝不杀 / 重启 `WeaselServer`**（会重置 `startup_pending_`）；不并发跑会杀 `WeaselServer` 的 runner；真机取证只读侧车与日志。
- 门禁：单独 msbuild `F:\soft\00selfmade\rime_claude\test\TestFluxingCloud\TestFluxingCloud.vcxproj`（**显式 `/p:SolutionDir=F:\soft\00selfmade\rime_claude\`**；`weasel.sln` **不含**该工程 ⇒ 跑旧 exe 会假绿）+ `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\gate-p0-run.ps1`；跑前设 `$env:FLUXING_CLOUD_SYNC_BUCKET_PHASE='0'`；判绿 = `PASS=<n>` 且 `FAIL=0` + `UFFFD_COUNT=0` + `CLANGFORMAT_HUNK_DRIFT=0`（**不认 `$LASTEXITCODE`**）；**当前基线 `PASS=1047 FAIL=0`**（阶段 3 判绿 = `PASS >= 951` 且含新增用例）。防假绿必须另做 **exe 内容探针**（UTF-8 搜新用例断言文案 + exe mtime 晚于全部源文件 mtime + 结论面 `git status --porcelain --untracked-files=no` 零命中）。
- 出包 / 装机配方见 handoff `## P` / `## P-P` / `## AN`（版本号四处同步、sha256 三处全等、静默装机 `INSTALL_EXIT=0`、`/D=` 必须最后且不加引号、NSIS 脚本 UTF-8+BOM+CRLF）。**当前运行时 = 1.3.14，`WeaselServer.exe` sha256 `2E38EBB30207BE816BD50FCB2F95A5C189467DBE577D86BD99C24A42F6E432DA`。**
- push 走**裸** `git push kizemo feat/100-cloud-sync` 与 `git ls-remote kizemo refs/heads/feat/100-cloud-sync`（仓库级 SOCKS5 已设好，**不要**加 `-c http.proxy=`）；硬判据 = `ls-remote` 与 `rev-parse HEAD` **逐字相等**；失败即停链记 `blocked`，禁 force-push / tag / 删分支。
- commit：Conventional Commits + 模块前缀（`WeaselServer | WeaselTSF | WeaselDeployer | cloud | docs | fluxing | installer | ci`）；**按路径显式 `git add`，禁 `git add .`**；`librime/`、`release/`、`reports/**`、`tmp/**`、`env.bat`、`msbuild*.log` **不入库**；提交前必跑 `git status -sb` + `git diff --stat`。
- 台账数字一律**盘上回读**；中间产物落文件、对话只留指针 + 结论；收口条目自带完整背景 / 目标 / 进度 / 计划 / 裁决；**接力 prompt 写在回答正文、不另建文件**；**单轮工具调用 > 40 次未收敛就停下写「未完成」并按停链分支收口**。
- 未闭环待办（不阻塞阶段 3，但不得遗忘）：`reports\relay-stage2-wb\wb-probe.ps1 -Stage cleanup` 已过额度窗口仍未跑（探针账号 + `sync_items` 20,000 行 + R2 1 个 32 B 对象未清）；侧车 `phase` 写回 `0` 未验证（等自然启动，禁杀进程）；阶段 6 三条前置仍未裁定；**§1.3 条款 3 的 cutoff 是否随最新桶批次前移 = 人工裁定范围，链内环不得自行改裁定文本**。

## 一句话

先读 1–3 号文件，确认「阶段 1 确认环 3/3 PASS + 阶段 2 零改动复核已收口（判据④ **当前判红 10 条**，AP 的 PASS 只在其时点成立）+ 链在 `running/current_stage=3`」，再按 `docs\plan-relay.md` §2 执行**阶段 3「P0 假空修复」**（机制定性只读 → 失败复现用例须先能红 → 修复 → 门禁 + 出包装机 + 真机）；**顺带回答阶段 2 移交的那条问题：那 10 条本地前进是真实内容变更还是假空副作用**；不许回头重做阶段 1 / 2，不伪造验收证据，证据落文件、对话只留指针与结论。
