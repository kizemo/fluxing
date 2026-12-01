# 接力 prompt — BR-①g 接力链（第 4 代）· 阶段 1 确认环起跑（running）· 真实重心阶段 4（R2 对象体核对与搬运）

> 本文件只给指针，不复述 handoff 内容。背景 / 目标 / 进度 / 计划 / 裁决全文见下列文件；**人工裁决全文 = `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` §5**。

> **换代状态（2026-12-01）**：用户批准「换代，续跑阶段 4」。第 3 代阶段 4 环预算停链（handoff `## AT`）后，已按 plan §4 归档旧台账（`docs\relay\archive\relay-20261201-stage4-blocked.json`）→ 重跑 `start-relay.ps1` 重新 bootstrap。新链 `status=running` / `current_stage=1` / `max_stages=6`。**编号不复位**；阶段 2/3 = 零改动复核环（第 3 代已完成，不重做），阶段 4/5/6 = 真实剩余工作。

## 当前状态（盘上回读，勿凭转述）

- 台账 `F:\soft\00selfmade\rime_claude\docs\relay.json`：sha256 `A16BD7C34A152A49C2255CAAF74B016CF34425777B35CAFD8B2E614169EFEA10` / `status=running` / `current_stage=1` / `max_stages=6` / `stages=sessions=notes=0`。**只经 `F:\soft\00selfmade\rime_claude\docs\relay\relay-ledger.ps1` 闸门改写，禁手改**。
- 锁 `LIVE holder=start-relay:261056 stage=1 ttl_s=1800` ⇒ **首环开跑第一步先 `relay-lock.ps1 -Action adopt -SessionId <首环id>` 接管**。
- recon 已判 OK（handoff `## AT`）：D1 `sync_buckets`=1,024 行 / Σitem_count=94,589 / Σcipher_len=27,075,156 B；ECS 对象根=0 文件；missing=1,024（全量）/ extras=0；**`sync_items` 新鲜值=60,176 ≠ 冻结基线 40,069（+20,107 漂移已登记）**。migrate/verify 未跑。

## 必读（全路径，按序）

1. `F:\soft\00selfmade\rime_claude\docs\archive\handoffs\handoff-2026-11-23-batch-br-write-amplification-and-zero-write-register.md` —— **顶节 `## AU` = 第 4 代换代收口（最新，先读）**；`## AT` = 阶段 4 停链收口（含 `## AT.4` 搬运/回滚设计、`## AT.5` 工具坑）；`## AS` = 阶段 3；`## AR` = 阶段 2（④ 判红）。
2. `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` —— §2 六段 + **第 4 代变更通知**；§★ 本项目覆盖；§3 收尾六步；§4 换代规程；§5 人工裁决全文。
3. `F:\soft\00selfmade\rime_claude\docs\agent-relay.md` —— §2 四步义务（含 >40 停链分支）；§3 session_create 配方；§6 后台任务硬约束。
4. `F:\soft\00selfmade\rime_claude\docs\relay\stage-1-confirm-20261129.md` §7 —— 零改动复核先例；`F:\soft\00selfmade\rime_claude\docs\relay\stage-1-inventory.md` —— 阶段 1 结论（确认环复核对象，不覆写）。
5. `F:\soft\00selfmade\rime_claude\reports\relay-stage4-r2\stage4-r2.ps1` —— 四模式探针 recon/migrate/verify/rollback（阶段 4 用）。
6. `F:\soft\00selfmade\rime_claude\docs\RELAY-ADAPTATION.md`（§4 门禁命令形状、§6 本项目覆盖）+ `F:\soft\00selfmade\rime_claude\docs\relay\RELAY-SOP.md` + `F:\soft\00selfmade\rime_claude\.specify\memory\constitution.md`。

## 下一环硬约束（红线逐字沿用）

- **首环 = 阶段 1 确认环**：三件判据（① `git merge-base --is-ancestor 1d86d8c HEAD` 退出码 0；② 先单独 msbuild `test\TestFluxingCloud\TestFluxingCloud.vcxproj` 显式 `/p:SolutionDir=`，再跑 `reports\fluxing-br-1g\gate-p0-run.ps1`，跑前设 `$env:FLUXING_CLOUD_SYNC_BUCKET_PHASE='0'`，判绿 `PASS>=1014` 且 `FAIL=0` 且 `UFFFD_COUNT=0` 且 `CLANGFORMAT_HUNK_DRIFT=0`，不认 `$LASTEXITCODE`；③ `git log 1d86d8c..HEAD -- WeaselServer/Cloud test/TestFluxingCloud` 无改动或不推翻 inventory 结论）。**写新文件 `docs\relay\stage-1-confirm-20261201.md`，不覆写 inventory**；不出包、不写代码；写集空（只 `docs/relay/**` + `reports/fluxing-br-1g/**`）。
- **阶段 2/3 = 零改动复核环**：只核对第 3 代既有证据与结论仍成立（`## AR` / `## AS` + ADR 0082），**不重做真机轮、不重做修复、不改产品代码**。
- **阶段 4 续跑顺序**：重跑 recon 刷新（ECS 枚举 + D1 新鲜值确认无漂移）→ 把 `## AT.4` 回滚方案正式落文档 → R2 逐 key 存在性核对（取不到 key = 硬判据不成立 ⇒ 停链回问）→ migrate（throttle 4 下载、逐件 size==cipher_len+sha256、单 tar+scp、远端 sudo 解包/chown/chmod）→ verify（`compare.csv` 1,024 行期望 vs 实际，两端差分=0）→ 按 §3 六步收口转阶段 5。「可解密回读」诚实登记未判定，留待阶段 6 客户端真机轮。
- **桶相位冻结 0/1**：`FLUXING_CLOUD_SYNC_BUCKET_PHASE`=3/4 永不启用；规则 1 盲区未修 ⇒ 不得切读。（桶相位 ≠ 接力阶段。）
- 生产 D1/R2/Cloudflare 默认**只读**，写生产须人工单独授权；ECS 对象目录写入 = plan §2 阶段 4 明文授权；禁脚本调 `/v1/auth/refresh`；凭据值绝不进日志/输出/提交物。
- **绝不杀/重启 WeaselServer**（pid 620164）；不并发跑 runner；起跑前 `Test-Path` 自检。
- `AC-09` 仍 FAIL 不得改记；AC-212/AC-215② 未判定；AC-213/214 永久退役；**判据④ 判红（`bucket_older=10`）维持**，阶段 6 放行前必须重过该闸；cutoff 前移 = 人工裁定。
- push 走裸 `git push kizemo feat/100-cloud-sync`（仓库级 SOCKS5 已设好，不带代理 flag）；硬判据 = `git ls-remote kizemo refs/heads/feat/100-cloud-sync` 与 `git rev-parse HEAD` 逐字相等；失败即停链记 blocked，禁 force-push/tag/删分支。
- commit：Conventional Commits + 模块前缀；按路径显式 add，禁 `git add .`；`librime/`、`release/`、`reports/**`、`tmp/**`、`env.bat`、`msbuild*.log`、`docs/relay.json`、`docs/relay/.relay.lock`、台账补丁 json、`docs/relay/archive/` 不入库；提交前 `git status -sb` + `git diff --stat`。
- 台账数字一律盘上回读；中间产物落文件、对话只留指针+结论；收口条目自带完整背景/目标/进度/计划/裁决；接力 prompt 写在回答正文；**单轮工具调用 > 40 未收敛就停下写「未完成」并按停链分支收口**；本轮结束前不得留未终态后台任务。
- 未闭环遗留（不阻塞阶段 4）：`reports\relay-stage2-wb\wb-probe.ps1 -Stage cleanup` 未跑；侧车 phase 写回验证等自然启动；阶段 6 三条人工前置未裁定；ECS env `WRITE_BUDGET_ROWS_PER_DAY=80000` vs 拍板 20,000 差异（改它要重启服务，阶段 4 不做）。

## 一句话

先读 1–3 号文件（handoff 顶节 `## AU` = 第 4 代换代收口），确认台账 `running/current_stage=1`、锁属主 `start-relay:261056`；**首环 adopt 锁后**跑阶段 1 确认环三件判据（写 `stage-1-confirm-20261201.md`，不覆写 inventory），随后阶段 2/3 零改动复核、阶段 4「R2 对象体核对与搬运」至两端差分=0 → 阶段 5 PG 重灌 → 阶段 6 切源收口；不重做已完成的第 3 代工作，不伪造验收证据。