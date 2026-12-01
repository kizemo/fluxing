# 阶段 1 确认文档 — 第 4 代链 relay-01of06（2026-12-01 · 零改动复核）

> 确认对象 = `F:\soft\00selfmade\rime_claude\docs\relay\stage-1-inventory.md`（第 3 代阶段 1 结论，**不覆写**）。
> 本环只做零改动复核：零产品代码改动、零出包、零生产写。写集 = `docs/relay/**` + `reports/fluxing-br-1g/**`。
> 执行会话 = `mvs_7e69692d3d8f4285b98cf8f37675abc0`；派工来源 = 上游停链会话 `mvs_3f49f4b31a6e4a508a393a23243d62a8`（2026-12-01 用户批准「换代，续跑阶段 4」，见 handoff `## AU`）。

## 0. 结论速览（三件判据全绿）

| 判据 | 内容 | 结果 | 证据 |
|---|---|---|---|
| ① 祖先确认 | `git merge-base --is-ancestor 1d86d8c HEAD` 退出码 0 | **PASS**（ANCESTOR_EXIT=0） | 预检脚本执行输出（§6） |
| ② 门禁四行复跑 | `PASS>=1014` 且 `FAIL=0` 且 `UFFFD_COUNT=0` 且 `CLANGFORMAT_HUNK_DRIFT=0` | **PASS**（1059 / 0 / 0 / 0） | `stage1-gate-stdout-20261201.log` + `stage1-gate-wrap-20261201.log` |
| ③ 结论面比对 | `1d86d8c..HEAD` 结论面无推翻 inventory 的新改动 | **PASS**（恰 2 提交，均不推翻） | 本文 §3 |

## 1. 判据① 祖先确认

- `ANCESTOR_EXIT=0` ⇒ `1d86d8c` 是 HEAD 祖先。
- HEAD = `a83ebf584b67d80cd9bb8ff62f8591914e98aa53`；预检轮 `git ls-remote kizemo refs/heads/feat/100-cloud-sync` 与之逐字相等。
- 预检同时回读：`PROCESS_PHASE=0` / `USER_PHASE=0`（桶相位冻结 0/1 成立）；MSBuild 不在 PATH ⇒ 包装脚本用绝对路径（§2）。
- 预检时台账：sha256 `A16BD7C34A152A49C2255CAAF74B016CF34425777B35CAFD8B2E614169EFEA10` / `status=running` / `current_stage=1` / `max_stages=6` / `stages=sessions=notes=0`（新 bootstrap 台账，stages 空）。

## 2. 判据② 门禁四行复跑（盘上原样回读）

执行链：`$env:FLUXING_CLOUD_SYNC_BUCKET_PHASE='0'` → 单独 msbuild `test\TestFluxingCloud\TestFluxingCloud.vcxproj`（Release x64，显式 `/p:SolutionDir=F:\soft\00selfmade\rime_claude\`；MSBuild 绝对路径 `C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\MSBuild\Current\Bin\MSBuild.exe`，Test-Path 自检通过）→ `reports\fluxing-br-1g\gate-p0-run.ps1`。

四行（`stage1-gate-stdout-20261201.log` 原文）：

```
PASS=1059 FAIL=0
UFFFD_COUNT=0
CLANGFORMAT_HUNK_DRIFT=0
CLANGFORMAT_WHOLEFILE_DRIFT=3
```

- `PASS=1059 >= 1014` ✔；`FAIL=0` ✔；`UFFFD_COUNT=0` ✔；`CLANGFORMAT_HUNK_DRIFT=0` ⇒ **判绿成立**（只认落盘四行，不认 `$LASTEXITCODE`）。
- 1059 = 第 3 代 `## AS` 基线 1047 + 12（ADR 0082 护栏用例），与盘上登记一致。
- `CLANGFORMAT_WHOLEFILE_DRIFT=3` 属 HEAD 存量（`CloudSyncService.cpp` / `CloudRimeUserDictBackend.cpp` / `TestFluxingCloud.cpp`），**不进判据**、不做整文件重排。

### 2.1 防假绿三核验（全部命中）

| 核验 | 实测 | 判定 |
|---|---|---|
| exe 新于全部源文件 | `EXE_NEWER_THAN_SOURCES=True`（exe mtime 2026-11-29 11:14:46 > 最新源 `TestFluxingCloud.cpp` 11:14:13） | 非旧 exe |
| exe 含 P0-S3 用例字面量 | `EXE_MARKER_P0S3_HITS=13`（12 个 Check 名 + 1 个 printf 头，latin1 解码计数） | 二进制含新用例 |
| 运行日志真跑到 P0-S3 | `P0S3_RUNLOG_HITS=13` / `P0S3_PASS_HITS=12`（`gate-p0-test-run.log` 的 `[PASS].*P0-S3` 行） | 12 用例全 PASS |

- `MSBUILD_EXIT=0`；exe sha256 `E331C54023FD6C87A07DE14639134078D7738F21540275437266785E58D1B0E4`（1,094,656 B）。MSBuild 判 up-to-date 未重链 ⇒ 与 AS 轮同一二进制（ea00cbe 之后零产品改动，属预期）。
- `GATE_END_MARKER=True`（`=== GATE P0 RUN END ===`）+ `=== STAGE1 GATE WRAP END ===` ⇒ 门禁跑完整、非早退。
- 门禁前后结论面 tracked dirty=0（`FINAL_TRACKED_DIRTY_BEGIN/END` 空区间）。

## 3. 判据③ 结论面比对

`git log 1d86d8c..HEAD -- WeaselServer/Cloud test/TestFluxingCloud` = 恰 2 提交：

| 提交 | 标题 | 改动面 | 比对结论 |
|---|---|---|---|
| `ea00cbe65a91119ee7fadf7da1cd6d3683f4920b` | WeaselServer: 用户词典快照新鲜度+归属护栏（ADR 0082 · 阶段 3 P0 假空修复） | `CloudRimeUserDictBackend.cpp`(+95) / `CloudUserDictIo.h`(+36) / `CloudUserDictIo.cpp`(+42) / `TestFluxingCloud.cpp`(+89) + ADR 0082 与 stage-3-p0-fakeempty 文档 | **不触 `CloudSyncService.{h,cpp}`** ⇒ 不推翻 inventory §9 的桶 HLC / 926 / 规则 1 结论；属阶段 3 P0 修复面（`## AS` 已登记） |
| `35fbdfac605464ec76e7be9150195b1b2871ab14` | WeaselServer: bucket pull 同页有限重试修缺陷①-1 并升版 1.3.14 | `CloudSyncService.cpp`(+68) / `CloudSyncService.h`(+65) / `TestFluxingCloud.cpp`(+235) / CHANGELOG / version.txt | 已被第 3 代 `stage-1-confirm-20261129.md` 逐条比对（仅拉取重试，不改推送闸门 / HLC 语义）；本轮复核其后无新增改动 |

- 规则 1 v2 锚点在 HEAD 仍在（grep 实证）：`BucketRemoteViewIncomplete` @ `WeaselServer\Cloud\CloudSyncService.h:771` + `CloudSyncService.cpp:2209`；`TestBucketRule1RemoteViewGate` @ `test\TestFluxingCloud\TestFluxingCloud.cpp:6217`（:6968 调用）。
- 运行时结论（926→1 / F3 / 替代口径 93,279 相等 / 基线 PASS=1014 / 鉴别力用例）按**零改动口径维持原登记、不重跑**（本环不跑取证 runner）。
- inventory §0「三绿一红」现状不变：**判据④ 判红（`bucket_older=10`）维持**。

## 4. 判据现状（红线，不得篡改）

- **AC-09 仍 FAIL**（只有日志出现 `AC09_VERDICT=PASS` 才可改记）；AC-212 / AC-215② 未判定；AC-213/214 永久退役。
- **判据④ 判红（`bucket_older=10`）维持**（盘上 `## AR` / `## AS.7` 为准；记忆摘要「改判 PASS」属过期时点，不采用）；cutoff 前移 = 人工裁定。
- **桶相位冻结 0/1**（`FLUXING_CLOUD_SYNC_BUCKET_PHASE`=3/4 永不启用）；规则 1 盲区未修 ⇒ 不得切读。（桶相位 ≠ 接力阶段。）
- `sync_items` 新鲜值 = **60,176**（阶段 5/6 不得再抄 40,069 / 40,061）。
- 生产 D1/R2/Cloudflare 只读；本轮零生产写；WeaselServer pid 620164（1.3.15）未杀/未重启；未动用户词典 / 注册表 `RimeUserDir` / `InstallDir`。

## 5. 写集与零改动证据

- 本环落盘：本文档 + handoff `## AV` + 接力 prompt 就地改写（docs 面）；`reports\fluxing-br-1g\` 装置脚本与日志（不入库）。
- 产品代码 / `cloud/fluxing-sync/**` / `output/data/**` / 用户词典 / 注册表：**零改动**。
- 门禁前后结论面 tracked dirty=0；git 写操作仅限本环收口 commit（docs 前缀、显式三路径）。

## 6. 证据索引（全路径）

- `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\stage1-confirm-checks-20261201.ps1` — 预检（判据①③ git 面 + 相位 + 台账 sha）
- `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\stage1-gate-wrap-20261201.ps1` / `stage1-gate-wrap-20261201.log` — 包装脚本 + 防假绿三核验 + FINAL_ 四行
- `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\stage1-msbuild-20261201.log` — 单独构建日志
- `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\stage1-gate-stdout-20261201.log` — 门禁四行原文
- `F:\soft\00selfmade\rime_claude\reports\fluxing-br-1g\gate-p0-test-run.log` — P0-S3 12 条 PASS 行
- `F:\soft\00selfmade\rime_claude\docs\relay\stage-1-inventory.md` — 复核对象
- `F:\soft\00selfmade\rime_claude\docs\relay\stage-1-confirm-20261129.md` — 先例格式

## 7. 移交

- 阶段 1 确认完成 ⇒ 台账闸门 `stage_done=1`、`bump_current_stage` 至 2（新台账 stages 空 ⇒ append_stage 与 stage_done 分两次闸门提交）。
- 下一环 = **relay-02of06 阶段 2 零改动复核环**：只核对第 3 代 `## AR` 证据与结论仍成立（判据④ 判红维持），不重做真机轮、不改产品代码。
