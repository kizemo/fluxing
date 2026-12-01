# 接力 prompt — BR-①g 接力链（第 3 代）· 阶段 4 环预算停链（blocked）· 待人工换代后续跑阶段 4（R2 对象体核对与搬运）

> 本文件只给指针，不复述 handoff 内容。背景 / 目标 / 进度 / 计划 / 裁决全文见下列文件；**人工裁决全文 = `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` §5**。

> **停链状态（2026-12-01）**：阶段 4 环（`mvs_3f49f4b31a6e4a508a393a23243d62a8`）单轮工具调用 > 40 未收敛 ⇒ 按协议写「未完成」收口：台账 `status=blocked`、锁已释放、**未自动新建下一环**。**停链后不可直接续链**（`plan-relay.md` §4）：恢复唯一路径 = **人工换代**（归档旧台账 → 重跑 `start-relay.ps1`）。**只读 recon 已完成且判 OK**，搬运（migrate）/ 核对（verify）未跑。

## 当前状态（盘上回读，勿凭转述）

- 台账 `F:\soft\00selfmade\rime_claude\docs\relay.json`：`status=blocked` / `current_stage=4` / `max_stages=6`；stages 1/2/3 = `done`，4 = `pending`；`blocked_on[]` 记阶段 4 缺项。**只经 `F:\soft\00selfmade\rime_claude\docs\relay\relay-ledger.ps1` 闸门改写，禁手改**。
- recon 实测（`reports\relay-stage4-r2\recon-verdict.json`，2026-12-01T15:09:27+08:00）：D1 `sync_buckets` = 1,024 行 / Σitem_count = 94,589 / Σcipher_len = 27,075,156 B；**`sync_items` 新鲜值 = 60,176 ≠ 冻结基线 40,069（+20,107 漂移已登记）**；ECS 对象根 = 0 文件；missing = 1,024（全量 key，清单已落盘）/ extras = 0。
- 搬运与回滚设计已定案（handoff `## AT.4`），未执行；「可解密回读」子判据服务端结构性不可行 ⇒ 登记未判定，留待阶段 6 客户端真机轮。

## 必读（全路径，按序）

1. `F:\soft\00selfmade\rime_claude\docs\archive\handoffs\handoff-2026-11-23-batch-br-write-amplification-and-zero-write-register.md` —— **顶节 `## AT` = 阶段 4 停链收口全文（最新，先读）**；`## AS` = 阶段 3 收口；`## AR` = 阶段 2 复核（④ 判红）。
2. `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` —— §2 阶段 4/5 定义；§★ 本项目覆盖；§3 收尾六步；**§4 停链后不可直接续链 + 恢复路径**；§5 人工裁决全文。
3. `F:\soft\00selfmade\rime_claude\docs\agent-relay.md` —— §2 四步义务（含 >40 停链分支）；§3 session_create 配方；§6 后台任务硬约束。
4. `F:\soft\00selfmade\rime_claude\reports\relay-stage4-r2\stage4-r2.ps1` —— 四模式探针 recon/migrate/verify/rollback；`Run-D1` 已修用 `--command` 内联（`--file` 只回执行摘要，坑见 `## AT.5`）。
5. `F:\soft\00selfmade\rime_claude\docs\relay\stage-3-p0-fakeempty.md` / `F:\soft\00selfmade\rime_claude\docs\adr\0082-userdict-snapshot-freshness-and-ownership-guards.md` / `F:\soft\00selfmade\rime_claude\docs\relay\stage-2-inventory.md` §15 —— 判据与口径背景。
6. `F:\soft\00selfmade\rime_claude\docs\RELAY-ADAPTATION.md`（§4 门禁命令形状、§6 本项目覆盖）+ `F:\soft\00selfmade\rime_claude\docs\relay\RELAY-SOP.md` + `F:\soft\00selfmade\rime_claude\.specify\memory\constitution.md`。

## 下一环硬约束（人工换代后，红线逐字沿用）

- **阶段 4 续跑顺序**：重读 ECS 枚举 + D1 新鲜值确认与 recon 无漂移 → 把 `## AT.4` 回滚方案正式落文档 → R2 逐 key 存在性核对（取不到 key = 硬判据不成立 ⇒ 停链回问）→ migrate（throttle 4 下载、逐件 size==cipher_len+sha256、单 tar+scp、远端 sudo 解包/chown/chmod）→ verify（`compare.csv` 1,024 行期望 vs 实际，两端差分 = 0）→ 按 §3 六步收口转阶段 5。
- **桶阶段相位冻结 0/1**：`FLUXING_CLOUD_SYNC_BUCKET_PHASE` = 3/4 永不启用；规则 1 盲区未修 ⇒ 不得切读。（桶阶段 ≠ 接力阶段。）
- 生产 D1/R2/Cloudflare 默认**只读**，写生产须人工单独授权；ECS 对象目录写入 = plan §2 阶段 4 明文授权；禁脚本调 `/v1/auth/refresh`（401 改重读本机凭据库）；凭据值绝不进日志/输出/提交物。
- **绝不杀/重启 WeaselServer**（pid 620164，会重置 `startup_pending_`）；不并发跑 runner；起跑前 `Test-Path` 自检。
- `AC-09` 仍 FAIL 不得改记；AC-212/AC-215② 未判定；AC-213/214 永久退役；**判据④ 判红（10 条）维持**，阶段 6 放行前必须重过该闸；cutoff 前移 = 人工裁定。
- 门禁（若动 C++）：单独 msbuild `test\TestFluxingCloud\TestFluxingCloud.vcxproj` 显式 `/p:SolutionDir=F:\soft\00selfmade\rime_claude\`；跑 `reports\fluxing-br-1g\gate-p0-run.ps1` 前设 `$env:FLUXING_CLOUD_SYNC_BUCKET_PHASE='0'`；判绿 = `PASS=1059 FAIL=0` + `UFFFD_COUNT=0` + `CLANGFORMAT_HUNK_DRIFT=0`（不认 `$LASTEXITCODE`）；新提交用 `git clang-format --force HEAD -- <改动路径>`，禁整文件重排。
- push 走裸 `git push kizemo feat/100-cloud-sync`（仓库级 SOCKS5 已设好，不带 `-c http.proxy=`）；硬判据 = `git ls-remote kizemo refs/heads/feat/100-cloud-sync` 与 `git rev-parse HEAD` 逐字相等；失败即停链记 blocked，禁 force-push/tag/删分支。
- commit：Conventional Commits + 模块前缀；按路径显式 add，禁 `git add .`；`librime/`、`release/`、`reports/**`、`tmp/**`、`env.bat`、`msbuild*.log`、`docs/relay.json`、台账补丁 json 不入库；提交前 `git status -sb` + `git diff --stat`。
- 台账数字一律盘上回读；中间产物落文件、对话只留指针+结论；收口条目自带完整背景/目标/进度/计划/裁决；接力 prompt 写在回答正文；**单轮工具调用 > 40 未收敛就停下写「未完成」并按停链分支收口**；本轮结束前不得留未终态后台任务。
- 未闭环遗留（不阻塞阶段 4）：`reports\relay-stage2-wb\wb-probe.ps1 -Stage cleanup` 未跑；侧车 phase 写回 0 未验证（等自然启动）；阶段 6 三条人工前置未裁定；ECS env `WRITE_BUDGET_ROWS_PER_DAY=80000` vs 拍板 20,000 差异（改它要重启服务，阶段 4 不做）。

## 一句话

先读 1–3 号文件（handoff 顶节 `## AT` = 阶段 4 停链收口），确认台账 `blocked/current_stage=4`、recon 已判 OK（1,024 桶 / ECS 空 / missing 全量 / sync_items 漂移至 60,176）；**人工换代后**（plan §4：归档旧台账 → 重跑 start-relay.ps1）续跑阶段 4「R2 对象体核对与搬运」：重读确认无漂移 → 正式化回滚方案 → R2 逐 key 核对 → migrate → verify 差分=0 → 按 §3 六步收口转阶段 5；不许回头重做阶段 1/2/3，不伪造验收证据。
