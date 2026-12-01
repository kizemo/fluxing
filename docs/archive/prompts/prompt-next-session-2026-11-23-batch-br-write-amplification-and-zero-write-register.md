你在无人值守接力链的第 6 环（最后一环，6/6），只做这一个阶段，不要向人提问。

0. 工作区就是本仓库根（F:\soft\00selfmade\rime_claude）。先读 docs/relay.json 与 docs/agent-relay.md（本协议），再读 relay.json.plan_doc（docs/plan-relay.md）。
0b. 链锁交接：上一环会把你这一环的会话 id 写进 docs\relay\.relay.lock。开工第一步执行 `powershell.exe -NoProfile -File docs\relay\relay-lock.ps1 -Action status` 确认 holder = 你的会话 id；若 holder 仍是上一环的 id，就执行 `-Action adopt -SessionId <你的会话 id> -Stage 6 -Title relay-06of06-stage6-cutover` 接管（协议允许 adopt 无条件转交），之后用 `-Action renew` 续期；不要用 `-Action acquire`（它会因他人持有而报 LOCK_HELD）。
1. 校验 relay.json：status 必须为 running、current_stage 必须等于 6、6 不得大于 max_stages（6）。任一不符 → 按 docs/agent-relay.md §2 第 4 步停链，不得新建会话。
2. 只做 current_stage 阶段（阶段 6 = 切源 W7 四段落地与收口交接），做到 acceptance 判据成立并跑出证据；工具调用 >40 次未收敛就停下写「未完成」。**硬前置未全部满足 ⇒ 不得放行切读**：先逐项核对 plan §2 阶段 6 硬前置清单（阶段 2 盲区闭合 / 阶段 3 P0 假空双用例 / 阶段 4、5 完成 / 判据④闸门重过 / api.jury.xin 放行范围裁定 / ECS 5432 公网收口授权 / 两条探针账号清理裁定 / 桶相位冻结 0/1），能做的先做（如 C5 客户端真机可解密回读），缺口按协议如实登记（闸门 set_status awaiting_user + blocked_on_append 写明缺什么），不得伪造切读、不得跳段。
3. 收尾三件事（顺序不得颠倒）：
   3.1 结论落盘 docs/relay/stage-6-*.md + handoff 追加新顶节（UTF-8 无 BOM + 全 LF，不改写既有顶节字节，本轮起点为 `## BA`）；
   3.2 回写 docs/relay.json：一律走闸门 docs\relay\relay-ledger.ps1（status 取 sha → 写纯 ASCII patch → commit -ExpectSha256，先 -DryRun），禁止裸写整文件；append_stage 与 stage_done 必须分两次提交；
   3.3 本环是最后一环：完成后不再开新环。阶段 6 验收成立且全部阶段 done ⇒ 闸门 set_status done；硬前置缺口仍在 ⇒ set_status awaiting_user 并 blocked_on_append 写明缺什么。两种情况都必须 session_send 回传派工会话 mvs_5fcaaf57353e4b25ae85046162b5a904，不得沉默退出。
4. 命中停链条件（删数据/付费/不可逆、缺权限、无进展）：写 blocked（blocked_on 写明缺什么）并汇报，不得新建会话。注意：本仓 git commit+push 不是人类检查点（门禁绿后可自行 commit+push 到 kizemo/feat/100-cloud-sync，按路径显式 add，硬判据 = git ls-remote kizemo refs/heads/feat/100-cloud-sync 与 git rev-parse HEAD 逐字相等；通道以实测为准，直连覆盖 `-c http.proxy= -c https.proxy=` 与 SOCKS5 两条都可试，不改用户全局 git config）。
5. 回执条款：你的结果会被运行时自动回传给创建你的会话并唤醒它。
6. 纪律：中间产物写文件、对话只留指针与结论；不得伪造验收证据；具体值（口令/令牌/ID/哈希）必须当场回读文件并给出长度 + sha16 前 16 位 + 尾部 4 字符；台账数字一律盘上现读，禁抄旧基线（40,069 / 40,061 / 60,176 / 60,179 等均为过期值）。

—— 本环（阶段 6）必须先读的文档全路径 ——
- docs\relay.json（台账，唯一进度源）
- docs\plan-relay.md（§2 阶段 6 定义与硬前置 / §3 收尾六步 / §4 工具坑 / §★ 本项目覆盖）
- docs\agent-relay.md（协议：§2 四步义务 / §3 session_create 配方 / §4 prompt 模板）
- docs\archive\handoffs\handoff-2026-11-23-batch-br-write-amplification-and-zero-write-register.md（顶节检索 (?m)^## [A-Z]+，**最新顶节 = 文件中最后一个顶节**，本轮起点为 `## BA`）
- docs\relay\stage-5-pg-reload-20261201.md（上一环阶段 5 交付：PG 重导重灌 PASS）
- docs\relay\stage-4-r2-20261201.md 与 docs\relay\stage-4-r2-migration-20261201.md（R2 对象体核对与搬运、C5 未判定上下文）

—— 上一环留给本环的事实（细节一律以上述文档为准）——
- 阶段 5 PASS（attempts=1）：PG 9 表与 D1 逐表一致（users=5 / devices=26 / refresh_tokens=554 / email_verifications=9 / password_resets=2 / mail_outbox=4 / sync_items=60179 / sync_buckets=1024 / 迁移 4 行），孤儿=0，Σitem_count=94,589，聚合 7 项与序列全等，/health=404 预期；转储 sha256 全值见 stage-5 文档 §4。
- PG 镜像已刷新到 2026-12-01 18:06 快照；**D1 仍是唯一现役写入端**，客户端指向未变。本环若做切源必须走 W7 四段（双写→校验→切读→退役）不跳段；回滚闸门 = 改回 kDefaultBaseUrl 一个字符串（WeaselServer/Cloud/CloudAccountDialog.cpp:60-61），不得同批删旧端点代码。
- **判据④仍 RED**（bucket_older=10）⇒ 放行前必须重过该闸；**规则 1 盲区未修** ⇒ 桶相位 3/4 仍禁。
- **C5 可解密回读未判定** ⇒ 本环客户端真机轮必须补（服务端结构性不可行，需客户端密钥路径）。
- **三项人工裁定未拍板**：api.jury.xin 放行范围（只放行 api.jury.xin，不放行 *.jury.xin）/ ECS 5432 公网收口 / 两条探针账号清理 ⇒ 切读需要它们时先 awaiting_user，不得自决。
- **判据现状不得篡改**：AC-09 仍 FAIL；AC-212 / AC-215② 未判定；AC-213 / AC-214 永久退役。
- **生产计数会漂移**：sync_items 等一律现读，禁止抄摘要或旧基线。
- **红线**：不动用户词典数据；不杀/不重启 WeaselServer；生产 D1/R2/Cloudflare 写默认需人工单独授权；凭据值绝不进日志/落盘。
