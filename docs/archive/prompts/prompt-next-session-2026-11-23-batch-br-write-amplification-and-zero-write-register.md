# 接力 prompt — BR-①g 接力链（第 3 代 · 2026-11-29 换代重启）· 阶段 1 确认环已 PASS · 从阶段 2 起步

> 本文件只给指针，不复述 handoff 内容。背景 / 目标 / 进度 / 计划 / 裁决全文见下列文件；**人工裁决全文 = `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` §5**。
>
> **链已换代。** 旧 `status=blocked` 台账（停链原因 = 判据④ FAIL，连续两轮同判）已随 `rm --` 进回收站，**未保留字节级副本**；早期登记的归档名 `relay-20261127-stage2-blocked-judge4pass.json` 经 2026-11-29 复核为**失实指针**（全仓 0 命中）。现存最接近的追溯记录 = `F:\soft\00selfmade\rime_claude\docs\relay\archive\relay-20261127-stage2-blocked.json`（7,049 B / `current_stage=2` / `status=blocked` / `blocked_on[]` 4 条，`updated_at` 早于该段 `finished_at` ⇒ **不等于**被删除的那份）。
>
> **判据④ 已于 2026-11-29 改判 PASS**：改用**桶推送之后**抓取的新快照（2026-11-27 19:55:21 → 20:03:00），替代口径 `unmapped=0` 且 `bucket_older=0`，四样本鉴别力 16+500 / 0+500。旧 FAIL 定性 = **时间戳错位导致的假红**（快照 12:01–12:07 < 桶推送 15:55–16:09），不是 6 条真差异。
>
> **阶段 1 确认环已完成（2026-11-29）**：三件只读判据 **3/3 PASS** ⇒ 祖先确认 + 门禁四行（`PASS=1047 FAIL=0`）+ 阶段 1 结论未被 `35fbdfa` 推翻。详见 `F:\soft\00selfmade\rime_claude\docs\relay\stage-1-confirm-20261129.md` 与 handoff 顶节 `## AQ`。

## 当前状态（盘上回读，勿凭转述）

- 台账 `F:\soft\00selfmade\rime_claude\docs\relay.json` = `status=running` / `current_stage=2` / `max_stages=6`（阶段 1 = `done`），**只经 `F:\soft\00selfmade\rime_claude\docs\relay\relay-ledger.ps1` 闸门改写，禁手改**；`stages[]` 记阶段 1（`done` + 验收口径 + 交付物），`sessions[]` / `notes[]` 记本链流水，`blocked_on[]` **为空** ⇒ 历史事实见 handoff 顶节 `## AQ` → `## AP` → `## AO` 与本报，**先读再动手**。
- 锁文件 `F:\soft\00selfmade\rime_claude\docs\relay\.relay.lock` 由上一环持有 ⇒ 起环后用 `relay-lock.ps1 -Action adopt -SessionId <本会话 id>` 接管，并每几轮 `-Action renew`。
- 阶段序列（**权威 = 台账 `stage_titles`**，语义细则仍以 `docs\plan-relay.md` §2 为准）：1 确认环（**已完成 PASS**）/ 2 判据④ 零改动复核（不写代码不出包不装机）/ 3 P0 假空修复 / 4 R2 对象体核对与搬运 / 5 PG 快照重导重灌与一致性核对 / 6 切源 W7 四段落地与收口交接（桶阶段相位冻结 0/1）。

## 必读（全路径，按序）

1. `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` —— §5 人工裁决全文；§2 六段定义（第 3 段 = P0 假空修复：机制定性只读 → 失败复现用例须先能红 → 修复 → 门禁+出包装机+真机）；§3 每阶段收尾六步；§4 已知工具坑。
2. `F:\soft\00selfmade\rime_claude\docs\archive\handoffs\handoff-2026-11-23-batch-br-write-amplification-and-zero-write-register.md` —— **顶节 `## AQ` = 阶段 1 确认环 3/3 PASS（最新，先读）**；`## AP` = 判据④ 重读后改判 PASS + 链换代全文；`## AO` = 冲突核查轮；`## AN` = 阶段 2 收口与停链裁决；`## AM` = 上一代阶段 1 确认环；`## P` / `## P-P` = 桶化客户端实现与升版出包装机配方。
3. `F:\soft\00selfmade\rime_claude\docs\relay\stage-1-confirm-20261129.md` —— **本链阶段 1 产物**：三件判据逐条实测 + 门禁四行 + 防假绿三核验 + 判据③ 七行比对表 + §7 阶段 2 前置条件。
4. `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-rulings-20261127.md` —— 四道判据 v2 口径（① `4xx=0` / ② 取最近完整轮 / ③ 桶推执行证明 / ④ `unmapped=0` 且 `bucket_older=0` 经四准入）+ `AC-213`/`AC-214` 退役决定。**§1.3 ③ 存在字面矛盾（待改述，未改）：文中「任一 `bucket_hlc.ms > cutoff` 即红」会把正常推送判红（实测 54,576 条 `> cutoff` 行实为 `equal`）⇒ 执行时按「每一条 `bucket_older` 行的 HLC 必须 ≤ 截止值」。**
5. `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\stage2-judge4-reread-verdict.md` —— 判据④ 判绿裁定书（6,208 B）；同目录 `judge4-v2-older-attrib-reread.tsv`（**仅表头** = older 空集）、`stage2-judge4-verdict.md`（旧 FAIL 版，作废保留）、`judge4-v2-older-attrib.tsv`（旧 6 条红，保留不删）。**均不入库。**
6. `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-inventory.md` —— **§14 = 第 2 代链阶段 2 收口全文**（修复轮三文件表、两轮真机日志、四判据裁定、归因轮数字、鉴别力三样本、工具坑）；§1–§13 属更早口径，**旧节不得删改**。
7. `F:\soft\00selfmade\rime_claude\docs\relay\archive\relay-20261127-stage2-blocked.json` —— 现存的第 2 代链 blocked 归档（7,049 B / `2026-11-27 13:20:37`）：`current_stage=2` / `status=blocked` / `blocked_on[]` **4 条**（判据① 503 / 判据③ 口径 / 判据④ FAIL / 六项待裁定），**仅供追溯**；它与 11-29 删除的那份台账**不保证逐字节相同**（`updated_at=13:20:37` < 第 2 段 `finished_at=13:24:00`），被删台账本体无字节副本。
8. `F:\soft\00selfmade\rime_claude\docs\adr\0081-cloud-sync-criterion-four-substitute-and-bucket-rule-one-v2-draft.md` —— 判据④ 替代口径 + 规则 1 v2（**Status=Draft / Proposed ⇒ 人工未批，不得当已生效**）。
9. `F:\soft\00selfmade\rime_claude\docs\adr\0077-bucket-level-sync-storage-architecture.md` —— 桶级存储架构 / 四道判据 / 回退条件 / 阶段 3 硬前置。
10. `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-decisions-sheet.md` —— 阶段 6 三条前置（`:170-172`）等未裁定项。
11. `F:\soft\00selfmade\rime_claude\docs\AGENT-RELAY.md` + `F:\soft\00selfmade\rime_claude\docs\relay\RELAY-SOP.md` —— 接力协议与 SOP。
12. `F:\soft\00selfmade\rime_claude\docs\RELAY-ADAPTATION.md` —— §4 门禁命令形状；§6 本项目覆盖（**git commit / push 在本仓不是人工检查点**，门禁绿后可自行 commit + push）。
13. `F:\soft\00selfmade\rime_claude\.specify\memory\constitution.md` —— 法则层（R1–R9 / P1–P8）。
14. `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\` —— 盘上原始证据（**不入库**）；本链阶段 1 证据 = `stage1-confirm-msbuild-20261129.log` + `stage1-confirm-gate-20261129.log`。

## 本环硬约束（红线，逐字执行）

- **阶段 2 = 零改动复核**：按台账 `stage_titles[1]` 与 handoff `## AP`，判据④ 已于 2026-11-29 用推送后快照重判 PASS ⇒ 本环**只做零改动复核**（不写代码、不出包、不装机）；复核对象 = `## AP` 顶节的四样本判绿结果（`live` 94,589 / `equal` 94,589 / `bucket_newer=0` / `bucket_older=0` / `unmapped=0`）。
- 阶段不得自动递增；桶阶段 `FLUXING_CLOUD_SYNC_BUCKET_PHASE` 的 **3（切读）/ 4（退役）永不启用**；规则 1 盲区未修（`inventory_complete` 只看「拉到底了」，`unproven_keys` 不收「远端桶读不出来」的键）⇒ 不得切读。
- **判据④ = PASS 已记，但不得据此宣称桶化验收全通过**；`AC-09` 仍 **FAIL 不得改记**（只有日志出现 `AC09_VERDICT=PASS` 才可改）；`AC-212` / `AC-215②` 未判定；`AC-213` / `AC-214` 永久退役。
- 生产 D1 / R2 / Cloudflare **只读**；**不得**执行服务端迁移或写生产 D1（须人工单独授权）；不动用户词典数据（D10：不清洗 / 不重建）。
- **禁止**从脚本调用服务端 `/v1/auth/refresh`（成功即轮换并撤销旧 refresh_token）⇒ 401 一律改为「重读本机凭据库」重试。
- 真机取证必须等**第 2 轮 `kBoth`**：启动轮恒 `kPullOnly`（`CloudSyncEngine.cpp:205-213`），轮间隔实测 ≈62 分钟 ⇒ 不要拿启动轮判红，也不要杀进程催轮。
- **绝不杀 / 重启 `WeaselServer`**（会重置 `startup_pending_`）；不得并发跑会杀 `WeaselServer` 的 runner；切阶段必须让**新进程**拿到新环境块（`std::getenv` 读进程环境块快照，改 User 级变量对运行中进程无效）。
- 门禁：单独 msbuild `F:\soft\00selfmade\rime_claude\test\TestFluxingCloud\TestFluxingCloud.vcxproj`（**显式 `/p:SolutionDir=F:\soft\00selfmade\rime_claude\`**，`weasel.sln` 不含该工程 ⇒ 跑旧 exe 会假绿）+ `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\gate-p0-run.ps1`；跑前设 `$env:FLUXING_CLOUD_SYNC_BUCKET_PHASE='0'`；判绿 = `PASS=<n>` 且 `FAIL=0` + `UFFFD_COUNT=0` + `CLANGFORMAT_HUNK_DRIFT=0`（**不认 `$LASTEXITCODE`**）；**当前基线 `PASS=1047 FAIL=0`**。防假绿必须另做** exe 内容探针**（本链阶段 1 的做法：UTF-8 搜新用例断言文案 + exe mtime 晚于全部源文件 mtime + 结论面 `git status --porcelain --untracked-files=no` 零命中）。
- 出包 / 装机配方见 handoff `## P` / `## P-P` / `## AN`（版本号四处同步、sha256 三处全等、静默装机 `INSTALL_EXIT=0`、`/D=` 必须最后且不加引号、NSIS 脚本 UTF-8+BOM+CRLF）。**当前运行时 = 1.3.14，`WeaselServer.exe` sha256 `2E38EBB30207BE816BD50FCB2F95A5C189467DBE577D86BD99C24A42F6E432DA`。**
- push 走**裸** `git push kizemo feat/100-cloud-sync` 与 `git ls-remote kizemo refs/heads/feat/100-cloud-sync`（仓库级 SOCKS5 已设好，**不要**加 `-c http.proxy=`）；硬判据 = `ls-remote` 与 `rev-parse HEAD` **逐字相等**；失败即停链记 `blocked`，禁 force-push。
- commit：Conventional Commits + 模块前缀（`WeaselServer | WeaselTSF | WeaselDeployer | cloud | docs | fluxing | installer | ci`）；**按路径显式 `git add`，禁 `git add .`**；`librime/`、`release/`、`reports/**`、`tmp/**`、`env.bat`、`msbuild*.log` **不入库**；提交前必跑 `git status -sb` + `git diff --stat`。
- 台账数字一律**盘上回读**；中间产物落文件、对话只留指针 + 结论；收口条目自带完整背景 / 目标 / 进度 / 计划 / 裁决；**接力 prompt 写在回答正文、不另建文件**。
- 未闭环待办（不阻塞阶段 2，但不得遗忘）：`reports\relay-stage2-wb\wb-probe.ps1 -Stage cleanup` 已过额度窗口仍未跑（探针账号 + `sync_items` 20,000 行 + R2 1 个 32 B 对象未清）；侧车 `phase` 写回 `0` 未验证（等自然启动，禁杀进程）；阶段 6 三条前置仍未裁定。

## 一句话

先读 1–3 号文件，确认「阶段 1 确认环 3/3 PASS + 判据④ 已重判 PASS（替代口径，54,576 条 `> cutoff` 不是红）+ 链在 `running/current_stage=2`」，再按 `docs\plan-relay.md` §2 执行**阶段 2 零改动复核（不写代码、不出包、不装机）**；不许回头重做阶段 1 的确认环，不伪造验收证据，证据落文件、对话只留指针与结论。
