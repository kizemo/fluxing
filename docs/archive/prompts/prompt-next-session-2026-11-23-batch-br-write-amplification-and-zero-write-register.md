你在无人值守接力链的第 5 环，只做这一个阶段，不要向人提问。

0. 工作区就是本仓库根（F:\soft\00selfmade\rime_claude）。先读 docs/relay.json 与 docs/agent-relay.md（本协议），再读 relay.json.plan_doc（docs/plan-relay.md）。
0b. 链锁交接：上一环会把你这一环的会话 id 写进 docs\relay\.relay.lock。开工第一步执行 `powershell.exe -NoProfile -File docs\relay\relay-lock.ps1 -Action status` 确认 holder = 你的会话 id；若 holder 仍是上一环的 id，就执行 `-Action adopt -SessionId <你的会话 id> -Stage 5 -Title relay-05of06-stage5-pg` 接管（协议允许 adopt 无条件转交），之后用 `-Action renew` 续期；不要用 `-Action acquire`（它会因他人持有而报 LOCK_HELD）。
1. 校验 relay.json：status 必须为 running、current_stage 必须等于 5、5 不得大于 max_stages（6）。任一不符 → 按 docs/agent-relay.md §2 第 4 步停链，不得新建会话。
2. 只做 current_stage 阶段（阶段 5 = PG 快照重导重灌与一致性核对，切读硬前置二），做到 acceptance 判据成立并跑出证据；工具调用 >40 次未收敛就停下写「未完成」。
3. 收尾三件事（顺序不得颠倒）：
   3.1 结论落盘 docs/relay/stage-5-*.md（续编现有编号，不新建跨项目指针）+ handoff 追加新顶节（UTF-8 无 BOM + 全 LF，不改写既有顶节字节）；
   3.2 回写 docs/relay.json：一律走闸门 docs\relay\relay-ledger.ps1（status 取 sha → 写 patch → commit -ExpectSha256，先 -DryRun），禁止裸写整文件；append_stage 与 stage_done 必须分两次提交；
   3.3 调 session_create 开下一环：workspace_dir 沿用 relay.json.workspace_dir，title="relay-06of06-<阶段短名>"，content 用 docs/agent-relay.md §4 的正文（<N> 换成 6），并要求下一环完成后把 relay.json 的 sessions[] 追加其自身会话 ID。
4. 命中停链条件（提交/发布/删数据/付费/不可逆、缺权限、无进展）：写 blocked（blocked_on 写明缺什么）并汇报，不得新建会话。
5. 回执条款：你的结果会被运行时自动回传给创建你的会话并唤醒它。
6. 纪律：中间产物写文件、对话只留指针与结论；不得伪造验收证据；具体值（口令/令牌/ID/哈希）必须当场回读文件并给出长度 + sha16 前 16 位 + 尾部 4 字符。

—— 本环（阶段 5）必须先读的文档全路径 ——
- docs\relay.json（台账，唯一进度源）
- docs\plan-relay.md（§2 阶段 5 判据 / §3 收尾六步 / §4 工具坑 / §★ 本项目覆盖）
- docs\agent-relay.md（协议：§2 四步义务 / §3 session_create 配方 / §4 prompt 模板）
- docs\archive\handoffs\handoff-2026-11-23-batch-br-write-amplification-and-zero-write-register.md（顶节检索 (?m)^## [A-Z]+，**最新顶节 = 文件中最后一个顶节**，本轮起点为 `## AZ`）
- docs\relay\stage-4-r2-20261201.md（上一环阶段 4 交付：R2 对象体核对与搬运）
- docs\relay\stage-4-r2-migration-20261201.md（上一环的搬运/回滚方案与诚实边界）

—— 上一环留给本环的事实（细节一律以上述文档为准）——
- 阶段 4 主判据 PASS：1,024 个 R2 对象体已逐件取回、逐件 size == cipher_len、双端 sha256 一致，R2 ↔ ECS 的 key 集合差分 = 0（missing_after = 0 / extras_after = 0）。
- ECS 对象根现有 1,024 个对象文件；D1 `sync_buckets` 1,024 行、Σitem_count = 94,589。
- **未判定项**：「可解密回读」服务端结构性不可行 ⇒ 留到阶段 6 客户端真机轮。
- **生产计数会漂移**：`sync_items` 等一律现读，禁止抄摘要或旧基线。
- **判据现状不得篡改**：AC-09 仍 FAIL；AC-212 / AC-215② 未判定；AC-213 / AC-214 永久退役；判据④（桶侧不得旧于本地）仍判红，阶段 6 放行前必须重过该闸。
- **红线**：桶相位 3/4 仍禁（规则 1 盲区未修）；不动用户词典数据；生产写默认需人工单独授权；本仓 git 写操作不是人类检查点（门禁绿后可自行 commit + push）。