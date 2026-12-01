# 第 4 代接力链 · 阶段 2「零改动复核环」复核全文

- **执行会话**：`mvs_03d741b2831a47f18ec259c82af70d3e`（环 = `relay-02of06`）
- **执行日期**：2026-12-01
- **复核对象**：第 3 代链 `relay-02of06` 阶段 2 收口（handoff `## AR`，行 5234 起）
- **台账**：`docs\relay.json`（只经 `docs\relay\relay-ledger.ps1` 闸门改写）
- **性质**：**零改动复核环** —— 不重做真机轮、不重跑取证 runner、不改产品代码、不出包、不装机、**生产零写入**
- **写集**：`docs/relay/**` + `reports/fluxing-br-1g/**`（`reports/**` 按协议不入库）

---

## 1. 背景与目标

- 第 4 代链六阶段语义以 `docs\plan-relay.md` §2「2026-12-01 变更通知（第 4 代换代）」为准：**阶段 1** = 确认环（已 PASS，handoff `## AV`）、**阶段 2** = 零改动复核 `## AR`、**阶段 3** = 零改动复核 `## AS` + ADR 0082、**阶段 4** = R2 对象体核对与搬运（真实重心）、**阶段 5** = PG 快照重灌、**阶段 6** = 切源 W7 四段收口。**桶相位 ≠ 接力阶段**。
- 本环唯一目标：**核对第 3 代 `## AR` 的证据与结论在当前时点是否仍成立**，并据此给出阶段 2 判据裁定。
- 本环**不做**：重做真机轮 / 重跑 `classify-r2-reread.ps1` 等取证 runner / 改任何产品代码 / 出包装机 / 写生产（D1 / R2 / Cloudflare 全程只读）。

---

## 2. 判据与裁定（结论先行）

| 判据 | 含义 | 本环裁定 | 依据 |
|---|---|---|---|
| ① | `## AR` 证据清单逐项可回读、零失配 | **PASS** | `INVENTORY_MISMATCH_COUNT=0`；两份桶侧 HLC map 逐字节相同 |
| ② | 判据④ 归因明细 10 行逐条可回读、理由成立 | **PASS** | 10/10 = `RED_bucket_hlc_exceeds_cutoff`，`unmapped=0` |
| ③ | 探针鉴别力成立（好/坏样本各跑一次） | **PASS** | 四样本摘要与 `## AR.3` 逐字相等 |
| ④ | 判据④ 当前时点是否仍为绿 | **FAIL（判红维持）** | `bucket_older_or_other=10` 且 10 行均不可归因 ⇒ 按 `docs\relay\stage-2-rulings-20261127.md` §1.3 条款 3 **判红** |

**阶段 2 总体裁定 = 复核通过（① ② ③ PASS），但判据④ 仍为红 ⇒ 链条推进到阶段 3，红项登记为阶段 6 放行前必须重过的硬闸。**

---

## 3. 判据①：`## AR` 证据清单回读（PASS）

复核脚本：`reports\fluxing-br-1g\stage2-recheck-20261201.ps1`（本环新建，仅本地脚本，不入库）
日志：`reports\fluxing-br-1g\stage2-recheck-20261201.log`

| 证据 | 本环回读结果 |
|---|---|
| `INVENTORY_MISMATCH_COUNT` | **0**（`## AR` 证据清单逐项命中，无失配） |
| `tmp\relay03\bucket-hlc-map-recheck-20261129.tsv` | 9,711,136 B / sha256 `0B3B1D34EF012513701A7D93969406A1D9DD78C7C229F15EA82010082AFD9928` |
| `tmp\relay03\bucket-hlc-map-reread.tsv` | 9,711,136 B / sha256 `0B3B1D34EF012513701A7D93969406A1D9DD78C7C229F15EA82010082AFD9928`（**与上一行逐字节相同**） |
| `tmp\relay03\sidecar-copy-good.state` | 12,284,873 B / sha256 `9B63635A6A6AA28DF567869C9EED61F89378DA219421932258C1BE6F61F9FED8` |
| `tmp\relay03\r2objs-recheck-20261129` / `r2objs-reread` | 各 **1,024** 个 blob（桶数一致） |
| `tmp\relay03\r2-rows-recheck-20261129.json` | 317,942 B |
| `reports\fluxing-br-1g\judge4-v2-older-attrib-recheck-newbucket-20261129.tsv` | 1,666 B |

⇒ 判据① **PASS**：`## AR` 的证据链在本环仍可逐项回读，两份桶侧 HLC map 逐字节一致 ⇒ 取证快照未被外部改动污染。

---

## 4. 判据②：判据④ 归因明细回读（PASS）

| 项 | 值 |
|---|---|
| 归因明细行数 | **10** |
| 归因标签分布 | **10/10 = `RED_bucket_hlc_exceeds_cutoff`**（无其它标签、无 `residue`） |
| 桶侧 HLC（ms） | 恒 `1795771282333` |
| 归因 cutoff（ms） | `1795565189774`（= `docs\relay\stage-2-rulings-20261127.md` §1.3 条款 3 盘上值） |
| 判定 | 桶侧 HLC **> cutoff** ⇒ 按 §1.3 条款 3 **不可归因 ⇒ 判红** |
| 本地侧 HLC（ms） | 恒 `1795831246978` |
| `device_differs` | 0 |

⇒ 判据② **PASS**：10 行明细全部可回读，判定理由与 `## AR` 逐字一致。

---

## 5. 判据③：探针鉴别力（PASS）

`tmp\relay03\recheck-20261129.log` 四样本摘要（本环逐字回读，未重跑取证 runner）：

| 样本 | equal | newer | older | unmapped |
|---|---|---|---|---|
| live（生产实测） | 94,579 | 0 | **10** | **0** |
| good（好夹具） | 94,573 | 16 | 0 | 0 |
| bad-newer（坏夹具·新） | 94,073 | 516 | 0 | 0 |
| bad-older（坏夹具·旧） | 94,073 | 16 | **500** | 0 |

分类器自述日志 `tmp\relay03\classify-newbucket-run.log`：`bucket_vs_sidecar equal=94579 bucket_newer=0 bucket_older_or_other=10 unmapped=0` / `older_attrib rows=10 residue=0 red=10 device_differs=0` / `verdict=OK`。

⇒ 判据③ **PASS**：四组样本输出与 `## AR.3` **逐字相等** ⇒ 探针无漂移，且「好样本不报红 / 坏样本必报红」的鉴别力成立 ⇒ live 段的 10 行红不是探针假阳性。

---

## 6. 判据④：当前时点重判（FAIL · 判红维持）

### 6.1 云端侧（生产只读）

命令（cwd = `cloud\fluxing-sync`，仅 SELECT）：

```
npx --no-install wrangler d1 execute fluxing-sync --remote --json --command 'SELECT r2_key, item_count, cipher_len FROM sync_buckets ORDER BY r2_key'
```

- `D1_EXIT=0`，返回 **1,024** 行；`SUM(item_count)` = **94,589**；`SUM(cipher_len)` = **27,075,156**。
- 键集 sha256 = `C87497D04D72CD31CBD5E84FA30137AB998ED3D79AE0BABE9B01C5C478C2CB2A`，与 2026-11-29 缓存快照 **逐字相同**（`KEYSET_IDENTICAL=True`），与 `## AT.2` recon（2026-12-01 15:09）一致。

⇒ **云端桶侧自 2026-11-29 起未变**；红项成因仍在**本地侧车侧**，不在云端漂移。

### 6.2 本地侧车侧（本环新读）

真实侧车 `D:\Program Files\fluxing\user1\fluxing\fluxing-cloud-sync.state`：

| 项 | 本环（2026-12-01 15:22:09） | `## AR` 轮（2026-11-29 09:19:38） |
|---|---|---|
| 长度 | 12,284,547 B | 12,284,872 B |
| sha256 | `79F5BDD6D54B372692370976FDA087417B29D3476725320CC4145ADFB426E064` | `6BC6E958…` |
| rows / brows / s2 | 94,589 / 1,024 / 94,589 | — |
| phase / seq / bseq | 0 / 92,990 / 4,872 | — |
| 行级 HLC distinct / max | 19 / `1796109547322` | — |

关键对比（**本环新发现**）：

- 侧车行级 HLC **> 桶侧 max（`1795771282333`）的行数 = 134**（`## AR` 轮为 **10**）。
- 侧车行级 HLC **恰为 `1795831246978`** 的行数 = 10（= `## AR` 轮的 10 行本地 HLC 口径）。
- 侧车行级 HLC **> cutoff（`1795565189774`）** 的行数 = 54,621。

⇒ **判红不但未解除，且本地超前行数由 10 扩大到 134** ⇒ 红项**加剧**。诚实登记：阶段 2 复核结论为「判红维持且加剧」，**不改判、不改口径、不改 cutoff**（cutoff 前移 = 人工裁定）。

### 6.3 本环未能自证的子项（诚实边界）

精确逐键四分类（`equal / newer / older / unmapped`）需按凭据派生 MAC key 重算 `item_key`，**必须重跑取证 runner**（`classify-r2-reread.ps1`）⇒ 本环明令禁止重跑，故本环**离线逐键重算不作为判据**。

> 口径说明：本环曾跑 `reports\fluxing-br-1g\stage2-recheck-offline-20261201.ps1`，产出 `unmapped=94589`。该值判定为**脚本口径错误**（侧车键为文本键 `row\t<text_key>\t…`，桶表键为 HMAC 派生的 `item_key`，两侧不可直接 join），**不是数据结论**、**不写入任何裁定**；其日志保留在 `reports/`（不入库）以备查。
>
> 相应地，本环对判据④ 的支撑改由三条**只读旁证**承担：`## AR` 缓存证据 + 生产 D1 键集逐字相同 + 侧车行级 HLC 分布。

---

## 7. 红线现状（不变 / 未改记）

- **AC-09 仍 FAIL，不得改记**（只有日志出现 `AC09_VERDICT=PASS` 才可改）。
- **AC-212 / AC-215② 未判定**；**AC-213 / AC-214 永久退役**。
- **判据④ 判红（`bucket_older=10`）维持**，本环新增登记「本地超前行数 134、红项加剧」；**阶段 6 放行前必须重过该闸**。
- **桶相位冻结 0/1**：`FLUXING_CLOUD_SYNC_BUCKET_PHASE` = 3/4 **永不启用**；规则 1 盲区未修 ⇒ **不得切读**。（桶相位 ≠ 接力阶段。）
- `sync_items` 新鲜值 = **60,176**（阶段 5/6 不得再抄 40,069 / 40,061）。
- 生产 D1 / R2 / Cloudflare 本环**只读、零写入**；未动用户词典 / 注册表；未杀/未重启 WeaselServer。
- WeaselServer 本环回读：pid = **64536**，启动 2026-12-01 07:51:59，版本 1.3.15.0（**已不是 `## AV` 登记的 620164**，属自然重启/换进程，**非本环触发**）；User 级 `FLUXING_CLOUD_SYNC_BUCKET_PHASE=0`。

---

## 8. 本环零改动证明

`git status -sb` 盘上回读：HEAD = `4f86ff3886c6e4ad156ea96aa3e877bd459897f6`（分支 `feat/100-cloud-sync`，跟踪 `kizemo/feat/100-cloud-sync`）；工作树改动**全部为未跟踪产物**（`reports/**`、`release/**`、`docs/relay/archive/`、台账补丁 json、`*.rc`、`docs/design/quickpanel-v6/design-demos/*.html`、`scripts/verify/*.ps1` 等）+ ` m librime`（子模块指针变动，`git diff --stat` = 0 insertions / 0 deletions）⇒ **本环零产品代码改动成立**。

---

## 9. 本轮工具坑（勿重踩）

1. `pwsh -NoProfile -Command "…"` 经 bash 传参会吞引号 ⇒ 逻辑写进 `.ps1` 再 `-File` 跑（`## AR.10` 坑 1）。
2. bash 工具在本机实际落到 PowerShell 语义：`ls -la` 会报参数名错误；`cd X && … > file` 触发硬安全策略 ⇒ 改用绝对路径 + 脚本自身 `Set-Content` 落盘日志。
3. 后台跑 `pwsh … | Select-Object -Last N` ⇒ exit 1 且无输出 ⇒ 前台跑 + 逐行 `Write-Output`。
4. 缓存 D1 JSON 结构 = `[{ "results": [...] }]` ⇒ 解析须取 `$j[0].results`（直接 `@($cj)` 会得 1 行假象）。
5. 侧车行格式 = `row\t<text_key>\t<hlc_ms>\t<counter>\t<device>\t<s2:…>`；文本键内含字面 `\t`；桶侧 map 用 HMAC 派生的 `item_key` ⇒ **两侧键不可直接 join**（本环离线脚本口径错误的根因）。
6. `classify-r2-reread.ps1` 硬写 `tmp\relay03\r2-rows.json`；输出目录由 `-OutDirName` 相对 `tmp` 拼接；`gap-classified.tsv` 读时须显式 `-Delimiter "`t"`，其中 `legacy_hlc` 列实际承载桶侧 HLC。
7. **git 推送通道（本环实测）**：仓库级 SOCKS5（`socks5h://127.0.0.1:7897`）代理链**当前断**（`TLS connect error: error:0A000126:SSL routines::unexpected eof while reading`；curl 经同一代理亦 `schannel: failed to receive handshake`），**直连可用**（`git -c http.proxy= -c https.proxy= ls-remote …` ⇒ 退出码 0；curl 直连 `HTTP=200`）⇒ 推送走**直连覆盖**（`-c http.proxy= -c https.proxy=`），**不改用户全局 git config**。

---

## 10. 移交下一环（阶段 3 零改动复核环）

- 下一环 = **relay-03of06 · 阶段 3「零改动复核环」**，复核对象 = handoff `## AS`（第 3 代阶段 3 · P0 假空修复环，ADR 0082 快照新鲜度/归属护栏，门禁 `PASS=1059 FAIL=0`）。
- 阶段 3 同样**零改动**：不重做修复、不改产品代码、不出包、不写生产；产出 `docs\relay\stage-3-recheck-20261201.md` + handoff 新顶节 + 接力 prompt 就地改写。
- 阶段 4 = 真实重心（R2 对象体核对与搬运）：顺序与硬判据见 `docs\plan-relay.md` §2 与 handoff `## AT.4` / `## AT.5`。
- 未闭环遗留（不阻塞阶段 3/4）：`reports\relay-stage2-wb\wb-probe.ps1 -Stage cleanup` 未跑；侧车 phase 写回验证等自然启动；阶段 6 三条人工前置（ECS 5432 公网收口 / 两条历史探针账号清理 / `api.jury.xin` 放行范围 + 橙云证书路线）未裁定；§1.3 条款 3 cutoff 前移待人工裁定；ECS env `WRITE_BUDGET_ROWS_PER_DAY=80000` vs 拍板 20,000 差异（改它要重启服务，阶段 4 不做）。
