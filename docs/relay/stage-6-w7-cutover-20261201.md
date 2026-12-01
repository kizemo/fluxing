# 阶段 6（relay-06of06 · 末环）切源 W7 四段落地与收口交接 —— 2026-12-01

## 0. 背景 / 目标 / 本轮结论

- **链与派工**：无人值守接力链第 6 环（末环 6/6），派工 `mvs_5fcaaf57353e4b25ae85046162b5a904`，上一环 `mvs_0db7541ed3d1403b841985bc3ae66df3`（阶段 5 环），本环 `mvs_0711144d43ed4e0c928096b28512e514`。目标：按 `docs/plan-relay.md` §2 阶段 6 落地切源 W7 四段（双写 → 校验 → 切读 → 退役）并完成收口交接。
- **硬前置（逐字）**：阶段 2 闭合规则 1 盲区 **且** 阶段 3 落地 P0 假空双用例 **且** 阶段 4、5 完成 **且** 判据④ 闸门重过 **且** 人工已拍板「`api.jury.xin` 放行范围」「ECS `5432` 端口公网收口窗口与代执行授权范围」「库内两条历史探针账号是否清理」；另按 §1 红线，**桶相位冻结在 0/1，本阶段不启用 3/4**。缺哪项就登记哪项，**不得放行切读、不得跳段、不得伪造证据**。
- **本轮结论（一句话）**：**硬前置未全部满足 ⇒ 阶段 6 验收不成立，本环未切源**——`WeaselServer/Cloud/CloudAccountDialog.cpp:60` 的 `kDefaultBaseUrl` 仍为 `https://api.aiec.fun`（实测盘上现值），未改一行代码、未动桶相位（实测 User 级 `FLUXING_CLOUD_SYNC_BUCKET_PHASE=0`）、未放行切读；本环改走 `docs/plan-relay.md` §2 步 4 的**停链分支**：`set_status awaiting_user` + `blocked_on_append`，末环**不再开新环**，交棒人工。
- **本环新发现（切源前必须先坐实的第 0 号前置，此前各环未登记）**：`https://api.jury.xin/v1/health` 现返回 **200 `{"ok":true,"service":"fluxing-sync","environment":"production","time":1796120875}`**，而现役 `https://api.aiec.fun/v1/health` 返回 **200 `environment":"dev"`**；两域名 DNS 均解析到 Cloudflare 边缘 IP（`api.jury.xin` → `172.67.206.3` / `104.21.61.45`），响应头 `Server: cloudflare` 两侧一致。**⇒ 切源目标 `api.jury.xin` 的后端归属从未被外部证实指向 ECS**（阶段 4 的 ECS 取证走 `ssh` + `r2.mjs` 直读对象存储与本机 127.0.0.1:8787，**没有一次经域名验证**），且 `environment` 字段值与「jury.xin=自建生产 / aiec.fun=Workers 生产」的既有认知**相反**。在坐实之前把 `kDefaultBaseUrl` 改成 `api.jury.xin`，等于把全部客户端流量指向一套身份未明的后端。**本环据此判定「能做的先做（C5 客户端真机可解密回读）」在本轮不可推进**（见 §3）。

## 1. 台账 / 链锁 / git 开工实测（盘上现读，未抄旧基线）

- **链锁**：`relay-lock.ps1 -Action status` ⇒ `LOCK_STATE state=LIVE holder=mvs_0711144d43ed4e0c928096b28512e514 prev_holder=mvs_0db7541ed3d1403b841985bc3ae66df3 stage=6 age_s=5 ttl_s=1800`（属主已是本环，无需 adopt）。
- **台账（本环开工时）**：`LEDGER_STATE path=F:\soft\00selfmade\rime_claude\docs\relay.json sha256=2A8C19C4E526BBC065A14C65FE79FEF0CD1665C8DE50CA480220CC24A4C45676 status=running current_stage=6 max_stages=6 stages=5 sessions=5 notes=19 updated_at=2026-12-01T18:20:04.8062874+08:00`；`LEDGER_CHAIN current_stage=6 max_stages=6 cap_reached=true stages=1:done,2:done,3:done,4:done,5:done all_done=true open_stages=0`。
  - ⇒ **`stages[]` 实际只有 5 条，阶段 6 条目不存在**（`stages=5` 与 `current_stage=6` 并存）⇒ 本环须**先 `append_stage` 建 id=6**，再另一次提交做 `set_status`/`blocked_on_append`（与阶段 5 环登记的闸门契约一致，避免 `stage_not_found`）。
- **git**：`## feat/100-cloud-sync...kizemo/feat/100-cloud-sync`（无 ahead/behind）；`git rev-parse HEAD` = `a793bf5596695d56035b79b0db41a4c494201541`（= 阶段 5 提交）；`git ls-remote kizemo refs/heads/feat/100-cloud-sync` 返回同一 SHA ⇒ **`kizemo` 的 SOCKS5 仓库级通道本轮可用**（阶段 4 环记录的「已断」本轮已恢复）。
- **工作区未跟踪项（照红线不入库）**：`docs/relay.json`、`docs/relay/patch-*.json`、`reports/**`、`release/`、`scripts/verify/*.ps1`、四个 `.rc`、`docs/design/quickpanel-v6/design-demos/*.html`、`?? True`；`m librime` 未提交。

## 2. 硬前置逐项裁决表（判据现状一律原样登记，未篡改）

| # | 前置（plan §2 阶段 6 逐字） | 盘上证据（本轮 / 前环可解析路径） | 裁决 |
|---|---|---|---|
| 1 | 阶段 2 **闭合规则 1 盲区** | `docs/relay/stage-2-inventory.md:415` 机理（`inventory_complete` 只看「拉到底」、`unproven_keys` 不收「远端桶读不出来」的键 ⇒ 半库存桶被回推 ⇒ 服务端 `DELETE+INSERT` 静默删条目 ⇒ 阶段 3/4 后不可逆）；本轮实测 `WeaselServer/Cloud/CloudSyncService.cpp` 仍在 `:1309/:1331 bucket_scan_complete`、`:1373/:1474 unproven_keys`、`:1668/:1671` 出桶门槛、`:2097` 注释「旧口径恒不成立：`inventory_complete` 直接取自…」；`docs/relay/stage-3-recheck-20261201.md:201`「阶段 6 不得据此放行切读」 | **未满足**（阶段 2 台账已 done，但**实质动作被裁定为「不修、只定性」**，plan §5 `:188` 仍禁 3/4 ⇒ 硬前置第 1 项**名实不符**） |
| 2 | 阶段 3 **落地 P0 假空双用例** | 台账 `3:done`；handoff `## AX`（第 4 代阶段 3 复核，`docs/archive/handoffs/handoff-2026-11-23-...md:5749`）；门禁基线 `PASS=1059 FAIL=0 / UFFFD_COUNT=0 / CLANGFORMAT_HUNK_DRIFT=0`（`docs/relay/stage-3-recheck-20261201.md` §10） | **满足** |
| 3 | **阶段 4 完成**（R2 桶迁移 + 完整性判据） | 台账 `4:done`；`docs/relay/stage-4-r2-20261201.md`；handoff `## AZ`（`:5830`）。附带未闭项：AC-09 仍 **FAIL**、C5 可解密回读**未判定**（同文件 `:85`） | **满足**（完成 = 阶段验收通过；其「未闭项」另计，见 §4） |
| 4 | **阶段 5 完成**（PG 快照重导重灌） | 台账 `5:done`；`docs/relay/stage-5-pg-reload-20261201.md`；handoff `## BA`（`:5891`）。9 表逐表一致、`sync_items=60179` / `sync_buckets=1024`、D1 三次现读零漂移 | **满足** |
| 5 | **判据④ 闸门重过** | 盘上最新判据仍 **RED**：`unmapped=0` / **`bucket_older=10`**（`docs/relay/stage-2-recheck-20261201.md:226`、`stage-3-recheck-20261201.md:226/:256`、`stage-4-r2-20261201.md:85`、`stage-5-pg-reload-20261201.md:83`、归档 `docs/relay/archive/relay-20261201-stage4-blocked.json:65/:108/:111`）；`## AP` 的 PASS 仅在其自身快照对内成立、**不持久**；重过需 `reports\relay-stage2-wb` 取证 runner，而该 runner **会杀 WeaselServer** ⇒ 与本阶段「不杀 / 不重启 WeaselServer」红线冲突（阶段 2/3 复核环已回避同一口子） | **未满足**（且本环无法在不越红线的前提下重判） |
| 6 | 人工拍板 **`api.jury.xin` 放行范围**（只放行该域名本身、不放行 `*.jury.xin`）+ **橙云 / 灰云** + **证书路线** | `docs/plan-relay.md §5 :195` 三项原文未划；`docs/relay/stage-5-pg-reload-20261201.md:87` 明记「仍未拍板」；本轮 §0 新发现使该项**更不可代拍** | **未满足** |
| 7 | 人工拍板 **ECS `5432` 公网收口窗口与代执行授权范围** | `docs/plan-relay.md §5 :196`；`docs/research/fluxing-cloud-2026-11/port-to-pg-recon.md:144`（PG 无 `127.0.0.1` 绑定 + 宝塔面板 + 大量公网监听，收口**不可省略**） | **未满足** |
| 8 | 人工拍板 **库内两条历史探针账号是否清理** | `docs/plan-relay.md §5 :197`（`ak.probe.261111@example.com` / `ak.probe2.261111@example.com`）；另 `wb.probe.*@aiec.fun` 未清（`docs/relay/stage-2-wb-selfproof-20261127.md:160/:164`） | **未满足** |
| 9 | **桶相位冻结在 0/1、本阶段不启用 3/4** | 本轮实测 `[Environment]::GetEnvironmentVariable('FLUXING_CLOUD_SYNC_BUCKET_PHASE','User')` = **`0`**（Machine 级 `<ABSENT>`、进程级 `0`）；`kDefaultBaseUrl` 实测仍 `https://api.aiec.fun` ⇒ 未发生任何切源；现役 `WeaselServer.exe` pid **64536** / started **2026-12-01T07:51:59** / 版本 **1.3.15.0** 存活、本环未杀未重启 | **满足**（红线未被触碰） |

**汇总（权威口径 · 逐行现读）**：9 项前置 = **满足 4 项** / **未满足 5 项**。

- 满足（4）：**#2** 阶段 3 已落地 P0 假空双用例、**#3** 阶段 4 R2 搬运完成、**#4** 阶段 5 快照重导重灌（`5:done` 由**并发会话**于 2026-12-01 18:2x 登记，非本环证据）、**#9** 桶相位实测冻结在 `0`。
- 未满足（5）：**#1** 阶段 2 规则 1 盲区未闭合、**#5** 判据④ 仍 RED（`bucket_older=10`）、**#6 / #7 / #8** 三项人工裁定（放行范围含橙灰云与证书 / ECS `5432` 收口 / 探针账号清理）**全部未拍板**。
- ⇒ 按 `docs/plan-relay.md` §2 步 4（`:117-119`）：**不得放行切读、不得跳段**，本环只能登记缺口并交棒人工。

> **本文件被并发改动的登记（诚实边界，不隐藏）**：本文首次落盘后回读为 `SIZE=15971 / sha16=334B01CADE8BEF97 / LINES=214`；提交前再次回读为 **同字节数 `15971` 但 `sha16=B1848DB56E575EAF`**——§2 表 #4 行被并发会话改写为「台账 `5:done`」并引入门禁基线 `PASS=1059`。本环**不回滚对方内容**（用户规则：不得丢弃自己未做的改动），仅在此登记差异，并声明**以上表逐行现读为权威口径**（对方登记的 `5:done` 本环未独立复核，故只作「满足」计数依据、不作切源依据）。
>
> **措辞订正**：`## BB` 一节按本 handoff 既有时间序（新者在下）**追加在文件末尾第 5965 行**；本文与接力 prompt 中「新顶节」措辞按此理解（「只追加、不改写既有字节」的结论不受影响）。


## 3. 「能做的先做」——C5 客户端真机可解密回读：本环判定**不可推进**（附可解析理由，非推诿）

阶段 4 环把 C5（R2 桶包客户端可解密回读）留给本环，理由是「阶段 4 不引入新机制、客户端指向未变」。本环逐项核对后判定**该判据与「不切源」互斥**：

1. **改点即动作本体**：`WeaselServer/Cloud/CloudAccountDialog.cpp:60 constexpr char kDefaultBaseUrl[] = "https://api.aiec.fun";`（`:157 url = ToWide(kDefaultBaseUrl);`）——客户端读路径的唯一入口主机。要让它从 ECS 拉桶包，**必须先改这一行并重新出包装机**，这就是切源动作本体，属 plan §1 `:14` 明列的**人类检查点**。
2. **桶读路径需相位 ≥2，而相位冻结在 0**：本轮实测 User 级 = `0`；阶段 4 登记的「phase≥2 与阶段 3/4 同属切读范畴」仍然成立。
3. **切源目标身份未坐实**（§0 新发现）：`api.jury.xin` 的 health 报 `environment=production`、现役 `api.aiec.fun` 报 `environment=dev`，且从未有任何一环经域名（而非 ssh）验证 `api.jury.xin` 真的打到 ECS 那套 PG+R2 服务。**在这种不确定性下做「可解密回读」，得到的证据无法归因到 ECS**，等于伪造判据强度。
4. 服务端侧结构性不可行早已被登记（E2E 加密、客户端持钥、生产 `AUTH_PEPPER` 不可得，`docs/relay/stage-4-r2-20261201.md:85`）⇒ 唯一可行载体就是客户端真机轮。

⇒ **C5 本环记「未推进」，不得改判 PASS**。可行路径写在 §5 决策单里（切源之后、判据④ 重过之后，按 BR-①g 阶段 1/2 姿势跑）。

## 4. 沿袭未闭项（原样登记，本环未篡改）

- **AC-09 = 仍 FAIL**（plan §5 `:188`；只有日志出现 `AC09_VERDICT=PASS` 才可改记，本轮无新日志）。
- **AC-212 未判定**、**AC-215 判据②未判定**；**AC-213 / AC-214 已永久退役**（`docs/relay/stage-3-recheck-20261201.md` §11 裁定）。
- **ADR 0078 三条护栏未做真机演练**（`docs/relay/stage-2-recheck-20261201.md:165`）。
- **`§1.3 ③` cutoff 是否前移至「迁移启动时刻」**待人工裁定。
- **ECS env `WRITE_BUDGET_ROWS_PER_DAY=80000` vs 拍板 20,000** 口径未闭合（改它需重启 8787 服务，属生产写侧动作）。
- **`reports\relay-stage2-wb\wb-probe.ps1 -Stage cleanup` 未跑**（`wb.probe.*@aiec.fun` 探针账号残留）。
- **D1 已判退役但仍是唯一现役写入端**（`docs/research/fluxing-cloud-2026-11/port-to-pg-recon.md:5`）⇒ 切源未落地前，「退役」只是裁定、不是现状。

## 5. 给人类的一页决策单（本环唯一可交付的「推进」）

### 5.1 待你拍板的四项（前 3 项是硬前置，第 4 项是本环新发现）

| 决策 | 选项 | 默认建议（供参考，不代拍） | 不拍的后果 |
|---|---|---|---|
| D-α `api.jury.xin` 放行范围 | 只放行该域名 / 放行 `*.jury.xin` | **只放行 `api.jury.xin`** | 客户端无法合法指向自建后端，W7 停在「镜像已就绪但未切」 |
| D-β 橙云 / 灰云 | 橙云（Cloudflare 代理）/ 灰云（直连 ECS） | 先定 **D-δ 身份** 再选；若切源则 **灰云直连 ECS** 最利于归因 | 边缘层与源站混叠，判据无法归因 |
| D-γ 证书路线 | Cloudflare 边缘证书 / ECS 自签+固定 / Let's Encrypt | 与 D-β 联动；客户端侧需验证链可通 | 装机后 TLS 校验失败 ⇒ 同步整轮静默不可用 |
| **D-δ（新）切源目标身份坐实** | 授权下一环跑**只读**域名对账（域名 `/v1/health` + 一个只读业务端点指纹 vs ECS 本机 127.0.0.1:8787 同端点） | **授权**（零写入、零凭据、代价可逆） | 无法证明 `api.jury.xin` 打到 ECS；任何切源证据都可能指向错误后端 |
| D-ε ECS `5432` 收口窗口与代执行授权 | 你自做 / 授权我按 runbook 执行（先 `ss -ltnp` 现读，改后复测，失败即回退） | 授权，且**先收口再切源** | PG 公网暴露，切源后风险被放大 |
| D-ζ 探针账号清理 | 只清 `ak.probe.*` 两条 / 连 `wb.probe.*` 一起清 / 暂不清 | **连 `wb.probe.*` 一起清**，走 `wb-probe.ps1 -Stage cleanup` | 库内常驻测试账号，污染统计与预算口径 |
| D-η 判据④ 重过的方式 | 授权在**维护窗**跑取证 runner（会杀/重启 WeaselServer）/ 改为人工在场时跑 / 维持不重判 | **人工在场时跑**（该 runner 必须重启输入法进程） | 判据④ 永远停在盘上 RED ⇒ 阶段 6 硬前置永远不闭合 |

### 5.2 切源动作本体与回滚（改完之后怎么退）

- **动作**：改 `WeaselServer/Cloud/CloudAccountDialog.cpp:60` 的 `kDefaultBaseUrl` 单字符串 → 跑门禁（基线 `PASS=1059 FAIL=0`，U+FFFD=0，clang-format 改动 hunk 0 漂移）→ 出包装机（三处 `WeaselServer.exe` sha256 全等）→ 桶相位按 0→1 递进，**3/4 仍禁**。
- **回滚**：改回 `https://api.aiec.fun` 重装即可（阶段 4 已核实：本轮未迁 sessions，切源后旧客户端会 401、走既有「令牌失效」路径**自动重新登录**，无需额外处置）；`docs/plan-relay.md §2` 步 4 的「停链分支」就是当前状态。
- **不得跳段**：双写 → 校验 → 切读 → 退役四段各需独立证据（`docs/adr/0077-*.md:411-412` 硬前置：云端历史条目须先完成桶化覆盖）。

## 6. 本环限制与诚实边界

- **本轮只读**：未改任何产品代码、未提交代码、未改 `kDefaultBaseUrl`、未动桶相位、未杀/未重启 `WeaselServer`（pid 64536 全程存活）、未做任何生产写操作、未迁任何数据。
- **未跑门禁**（零代码改动，无必要）；**未跑 D1 只读对账**（阶段 5 已三次现读零漂移，本环不重复消耗调用预算）。
- **侧车落盘 phase 未物理复读**：HKCU `Software\Fluxing` 下**无 `RimeUserDir` 值**（实测 `REG_RIME_USER_DIR_SET=False`），未凭猜测去别处找侧车文件 ⇒ 相位证据以环境变量 `FLUXING_CLOUD_SYNC_BUCKET_PHASE=0` 为准（环境变量优先级高于侧车，ADR 0077 生效口径）。
- **域名探测是匿名 GET**：`/v1/sync/buckets` 与 `/api/v1/sync/buckets` 两侧均 404（预期：该端点需鉴权），**不得**据此推断桶端点不存在。
- **凭据红线**：全程只读键名与状态码，未打印任何令牌、密码、连接串的值；探测未使用任何登录态。
- **跨项目交接卡未读**（`maintenance\task-state\LATEST.md` 属别的项目，遵用户 2026-11-24 明令），本环唯一进度源 = 本仓库 `docs/relay.json`。
- **记忆条目冲突已裁定**：memory 中「判据④由 FAIL 改判 PASS」= handoff `## AP`（2026-11-29）**该快照对内**的结论，12-01 各环权威结论均为当前快照仍判红；本环**以盘上 12-01 证据为准（RED）**，不采信该记忆条目。

## 7. 下一环（人工换代后）该做什么

1. 先拿 §5.1 的 D-δ（**域名身份坐实，只读**）——这是本环新发现、代价最小、且不做则其余全部无法归因的一步。
2. 判据④ 重过（D-η）+ 规则 1 盲区独立批次（ADR 0077 D21/D23 口径）⇒ 二者闭合才谈阶段 6。
3. 三项人工裁定（D-α/β/γ/ε/ζ）落定后，才按 §5.2 走切源四段；每段独立证据、不得跳段。
4. 台账姿势提醒：`stages[]` 现只有 5 条，阶段 6 条目由本环 `append_stage` 建（status 随后改 `awaiting_user`）；**人工换代**后才能重新起链（`set_status running` 人类专属）。
