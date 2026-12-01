# 接力 prompt — BR-①g 接力链（第 4 代）· 阶段 4「R2 对象体核对与搬运」起跑（running）· 真实重心

> 本文件只给指针，不复述 handoff 内容。背景 / 目标 / 进度 / 计划 / 裁决全文见下列文件；**人工裁决全文 = `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` §5**。

> **换代状态（2026-12-01）**：用户批准「换代，续跑阶段 4」。阶段 1 确认环（relay-01of06）已三件判据全绿收口（handoff `## AV` + `docs\relay\stage-1-confirm-20261201.md`）；阶段 2 零改动复核环（relay-02of06）已收口（handoff `## AW` + `docs\relay\stage-2-recheck-20261201.md`）；**阶段 3 零改动复核环（relay-03of06）已收口**（handoff `## AX` + `docs\relay\stage-3-recheck-20261201.md`，五判据全 PASS）。**编号不复位**；阶段 4 = R2 对象体核对与搬运（真实重心），阶段 5 = PG 快照重灌，阶段 6 = 切源 W7 四段收口。

## 当前状态（盘上回读，勿凭转述）

- 台账 `F:\soft\00selfmade\rime_claude\docs\relay.json`：预期 `status=running` / `current_stage=4` / `max_stages=6` / 阶段 1、2、3 `done`（sha256 与 stages/sessions/notes 计数自行回读）。**只经 `F:\soft\00selfmade\rime_claude\docs\relay\relay-ledger.ps1` 闸门改写，禁手改**。
- 锁 `F:\soft\00selfmade\rime_claude\docs\relay\.relay.lock`：holder 应为上一环（阶段 3 复核环）会话 id ⇒ **本环开跑第一步先 `relay-lock.ps1 -Action adopt -SessionId <本环id>` 接管**。
- 阶段 3 复核结论：判据① 机制定性 PASS / ② ADR 0082 落码 PASS / ③ 12 条新用例 PASS / ④ 短路鉴别力实验证据 PASS / ⑤ 门禁 `PASS=1059 FAIL=0` PASS ⇒ **`## AS` 的证据与结论当前时点全部仍成立 ⇒ 链条推进阶段 4**。判据④（桶侧不得旧于本地）不属本环判据，只读旁证显示本地超前行数 **134**（与阶段 2 环同值、未再扩大），**判红维持**、不改判不改口径不改 cutoff。

## 必读（全路径，按序）

1. `F:\soft\00selfmade\rime_claude\docs\archive\handoffs\handoff-2026-11-23-batch-br-write-amplification-and-zero-write-register.md` —— **顶节 `## AX` = 阶段 3 复核环收口（最新，先读）**；**`## AT` = 阶段 4 停链收口（`## AT.4` 搬运/回滚设计、`## AT.5` 工具坑 —— 本环主要设计来源）**；`## AW` = 阶段 2 复核环收口；`## AS` = 阶段 3 P0 假空修复环；`## AR` = 阶段 2（④ 判红）；`## AV` = 阶段 1 确认环收口。
2. `F:\soft\00selfmade\rime_claude\docs\plan-relay.md` —— §2 六段 + **第 4 代变更通知**；§★ 本项目覆盖；§3 收尾六步；§4 换代规程；§5 人工裁决全文。
3. `F:\soft\00selfmade\rime_claude\docs\agent-relay.md` —— §2 四步义务（含 >40 停链分支）；§3 session_create 配方；§6 后台任务硬约束。
4. `F:\soft\00selfmade\rime_claude\docs\relay\stage-3-recheck-20261201.md` —— 第 4 代阶段 3 复核全文（五判据裁定、三档结论、工具坑、阶段 4 移交）；`docs\relay\stage-2-recheck-20261201.md`、`docs\relay\stage-1-confirm-20261201.md` —— 前两环全文。
5. `F:\soft\00selfmade\rime_claude\reports\relay-stage4-r2\stage4-r2.ps1` —— 四模式探针 recon/migrate/verify/rollback（**本环主工具**）。
6. `F:\soft\00selfmade\rime_claude\docs\RELAY-ADAPTATION.md`（§4 门禁命令形状、§6 本项目覆盖）+ `F:\soft\00selfmade\rime_claude\docs\relay\RELAY-SOP.md` + `F:\soft\00selfmade\rime_claude\.specify\memory\constitution.md`。

## 下一环硬约束（红线逐字沿用）

- **本环 = 阶段 4「R2 对象体核对与搬运」**（真实重心，非零改动）：重跑 recon 刷新（ECS 枚举 + D1 新鲜值确认无漂移；`sync_items` 新鲜值 = **60,176**）→ 把 `## AT.4` 回滚方案正式落文档 → R2 逐 key 存在性核对（**取不到 key ⇒ 硬判据不成立 ⇒ 停链回问**）→ migrate（throttle 4 下载；逐件 `size == cipher_len + sha256`；单 tar + scp；远端 sudo 解包 / chown / chmod）→ verify（`compare.csv` 1,024 行期望 vs 实际，**两端差分 = 0**）→ 按 §3 收尾六步收口转阶段 5。「可解密回读」诚实登记未判定（E2E 无解密密钥、`AUTH_PEPPER` 生产值不可获得 ⇒ 服务端结构性不可行），留待阶段 6 客户端真机轮。
- **桶相位冻结 0/1**：`FLUXING_CLOUD_SYNC_BUCKET_PHASE` = 3/4 永不启用；规则 1 盲区未修 ⇒ **不得切读**。（桶相位 ≠ 接力阶段。）
- 生产 D1/R2/Cloudflare 默认**只读**，写生产须人工单独授权；**ECS 对象目录写入 = plan §2 阶段 4 明文授权**；禁脚本调 `/v1/auth/refresh`；凭据值绝不进日志 / 输出 / 提交物。
- **绝不杀 / 重启 WeaselServer**（pid 64536，1.3.15.0）；不并发跑 runner；起跑前 `Test-Path` 自检。
- `AC-09` 仍 FAIL 不得改记；AC-212 / AC-215② 未判定；AC-213 / AC-214 永久退役；**判据④ 判红（`bucket_older=10`）维持**（本地超前行数 134，未再扩大），**阶段 6 放行前必须重过该闸**；cutoff 前移 = 人工裁定。
- push 走**直连覆盖**（`git -c http.proxy= -c https.proxy= push kizemo feat/100-cloud-sync`）：仓库级 SOCKS5 代理链当前断（`TLS unexpected eof`），直连实测可用；**不改用户全局 git config**。硬判据 = `git ls-remote kizemo refs/heads/feat/100-cloud-sync` 与 `git rev-parse HEAD` 逐字相等；失败即停链记 blocked，禁 force-push / tag / 删分支。
- commit：Conventional Commits + 模块前缀；按路径显式 add，禁 `git add .`；`librime/`、`release/`、`reports/**`、`tmp/**`、`env.bat`、`msbuild*.log`、`docs/relay.json`、`docs/relay/.relay.lock`、台账补丁 json、`docs/relay/archive/` 不入库；提交前 `git status -sb` + `git diff --stat`。
- 台账数字一律盘上回读；中间产物落文件、对话只留指针 + 结论；收口条目自带完整背景 / 目标 / 进度 / 计划 / 裁决；接力 prompt 写在回答正文；**单环工具调用 > 40 未收敛就停下写「未完成」并按停链分支收口**；本轮结束前不得留未终态后台任务。
- 未闭环遗留（不阻塞阶段 4）：`reports\relay-stage2-wb\wb-probe.ps1 -Stage cleanup` 未跑；侧车 phase 写回验证等自然启动；阶段 6 三条人工前置未裁定；§1.3 条款 3 cutoff 前移待人工裁定；ECS env `WRITE_BUDGET_ROWS_PER_DAY=80000` vs 拍板 20,000 差异（改它要重启服务，阶段 4 不做）。

## 一句话

先读 1–3 号文件（handoff 顶节 `## AX` = 阶段 3 复核收口、`## AT.4` / `## AT.5` = 阶段 4 搬运设计与工具坑），盘上回读台账 `running/current_stage=4` 与锁属主；**本环 adopt 锁后**跑阶段 4「R2 对象体核对与搬运」recon → 回滚方案落文档 → 逐 key 存在性核对 → migrate → verify 两端差分 = 0 → 按 §3 六步收口转阶段 5；不重做已完成的第 3 代工作，不伪造验收证据。
