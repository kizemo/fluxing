# Architecture Decision Records

This directory holds Architecture Decision Records (ADRs) for the
**Fluxing / 火流猩输入法** brand fork of `rime/weasel`. ADRs are
short, durable records of an architectural choice: what was decided,
what context forced the decision, and what became easier or harder
because of it.

ADRs are **post-hoc records**, not pre-implementation plans. The
implementation plan lives in `.specify/specs/NNN-*/`; the ADR captures
*why* the plan was chosen, in language that outlives the plan and
the spec.

Engineering skills read this directory opportunistically — a skill
only consults ADRs that are topically relevant to the current task.
Do not dump all ADRs into every prompt.

## ADR index

| Number | Title | File | Status |
| --- | --- | --- | --- |
| 0001 | ADR 0001 — C++11 thread_local replaces boost::thread_specific_ptr in PipeChannel | `docs/adr/0001-thread-local-replaces-boost-tss.md` | Accepted |
| 0007 | 0007. Shift release-only candidate select via IPC state machine | `docs/adr/0007-shift-release-ipc.md` | Accepted |
| 0008 | 0008. The IME profile switch is reported by the TSF over a dedicated notification thread and gated by the Server's active session | `docs/adr/0008-ime-profile-activation-notification.md` | Accepted |
| 0009 | 0009. The TSF front end sends the produced character, not the physical key | `docs/adr/0009-tsf-frontend-sends-character-not-key.md` | Accepted |
| 0010 | 0010. Bare Shift toggles Chinese/English when no candidate menu is open | `docs/adr/0010-bare-shift-toggles-ascii-mode.md` | Accepted |
| 0011 | 0011. The settings dialog captures keys by the character they actually produce | `docs/adr/0011-capture-keys-by-produced-character.md` | Proposed |
| 0012 | 0012. The Shift IPC answers with a response body, and a bare Shift never leaves its window | `docs/adr/0012-shift-ipc-response-body-and-session-local-ascii.md` | Accepted |
| 0013 | 0013. The QuickPanel fades through a per-pixel opacity factor, and always-show is an opt-in mode | `docs/adr/0013-quickpanel-always-show-alpha-factor.md` | Proposed |
| 0014 | 0014. The front end stops reporting the CapsLock latch state as a key modifier | `docs/adr/0014-front-end-stops-reporting-capslock-state.md` | Proposed |
| 0015 | 0015. The Shift left/right convention gets one source of truth, and the front-end popup menu gets the always-show entry | `docs/adr/0015-shift-direction-single-source-and-tsf-popup-menu.md` | Proposed |
| 0016 | 0016. 快速面板「常驻」的焦点守卫、64 位前端换装闭环，以及「先取事实再改码」的分期 | `docs/adr/0016-quickpanel-focusout-guard-and-x64-swap.md` | Proposed |
| 0017 | 0017. 裸 Shift 左右方向：前端改用物理扫描码判定，服务端加「左右互换」开关 | `docs/adr/0017-shift-side-scan-code-first-and-swap-switch.md` | Proposed |
| 0018 | 0018. 常驻面板的 idle 透明度地板与裸 Shift 部分选词的 flush 判据 | `docs/adr/0018-always-show-idle-alpha-and-partial-selection-flush.md` | Proposed |
| 0019 | 0019. 快捷面板常驻态跨进程持久化，且 ESC 不再收起面板 | `docs/adr/0019-quickpanel-always-show-persist-and-esc-no-hide.md` | Accepted |
| 0020 | 0020. 快捷面板常驻态文件落点跟随 fork 用户数据目录，旧路径只读兜底 | `docs/adr/0020-quickpanel-state-path-follows-user-data-dir.md` | Accepted |
| 0021 | 0021. 前端程序目录解析收敛为单一事实源：显式遍历 32/64 注册表视图 + `InstallDir → <InstallDir>\weasel` | `docs/adr/0021-weasel-program-root-resolution.md` | Accepted |
| 0022 | 0022. 快捷面板「常驻」改为默认态 + 静止态整块 85% 不透明 + 「重启输入法服务」走脱离式 helper | `docs/adr/0022-quickpanel-default-resident-flat-idle-alpha-detached-service-restart.md` | Accepted |
| 0023 | 0023. Shift 选词改走页内索引 + 候选屏蔽的过滤点上移到服务端 | `docs/adr/0023-shift-page-local-select-and-server-side-candidate-ignore.md` | Accepted |
| 0024 | 0024. 快捷设置栏的显隐跟随输入法激活状态（并从语言栏菜单移除「快速面板常驻」） | `docs/adr/0024-quickpanel-visibility-follows-ime-activation.md` | Proposed |
| 0025 | 0025. 切走输入法的判定表抽成共享纯函数；删词 IPC 回 body；前端按物理键位拦截 Ctrl+Shift+数字 | `docs/adr/0025-profile-notify-decision-table-and-delete-candidate-body.md` | Accepted |
| 0026 | 0026. 快捷面板「常驻」开关收进统一设置面板；运行期状态与落盘策略下沉共享头 | `docs/adr/0026-quickpanel-always-show-setting-in-unified-panel.md` | Accepted |
| 0027 | 0027. FocusIn / FocusOut 的位标志收敛成一张对称协议表 | `docs/adr/0027-focusin-focusout-symmetric-flag-protocol-table.md` | Accepted |
| 0028 | 0028. 薄 TSF 壳、IPC 协议只增不改、锁定降级用每次安装唯一文件名 | `docs/adr/0028-thin-tsf-shell-and-additive-ipc.md` | Accepted |
| 0029 | 0029. 快捷设置栏「切走必隐」：通知必达、管道重连重取句柄、显隐同线程排序 | `docs/adr/0029-quickpanel-hide-delivery-and-ordering.md` | Proposed |
| 0030 | 0030. 路线定案：继续火流猩既有 fork，不做搜狗逆向重写；性能验收基线立标；UI 插件化以 UIPlugin.dll 导出切面为契约参考 | `docs/adr/0030-continue-fluxing-fork-no-rewrite-perf-baseline.md` | Accepted |
| 0031 | 0031. 进程拓扑定案：全局热键只属于 console 会话；非 console 拒绝启动并留痕；console 缺位自愈 | `docs/adr/0031-console-session-single-server-and-self-heal.md` | Accepted |
| 0032 | 0032. 自家 UI 进程用「客户端身份」而不是「焦点顺序」与「用户切走输入法」区分 | `docs/adr/0032-own-ui-client-identity-not-focus-order.md` | Accepted |
| 0033 | 0033. 把验收资产产品化：缺陷登记表 + 分层门禁 + 变异自检 | `docs/adr/0033-regression-asset-and-staged-gate.md` | Accepted |
| 0034 | 0034. 快捷设置栏第 4 槽承载「关于 / 账号说明」页，第 1 槽切换输入方案；版本与产品名的唯一真相源是宿主 exe 的 PE 版本资源 | `docs/adr/0034-quickpanel-about-dialog-and-slot0-schema-switch.md` | Accepted |
| 0035 | 0035. 快捷设置栏的位置持久化到独立文件 `quickpanel.position`；启动期读一次并缓存，恢复时钳制回可见工作区 | `docs/adr/0035-quickpanel-position-persistence.md` | Accepted |
| 0036 | 0036. 快捷设置栏回显当前输入状态、键盘可达性与每槽 tooltip；状态区从「最后一个槽位右边界」推导；Esc 语义用「键盘交互态」调和 | `docs/adr/0036-quickpanel-status-echo-keyboard-reachability-and-tooltip.md` | Accepted |
| 0037 | 0037. 导入搜狗输入法用户词库：托盘入口挂在部署器子命令，解析器只做签名扫描，拼音取随包 cn_dicts | `docs/adr/0037-sogou-user-dictionary-import.md` | Accepted |
| 0038 | 0038. 右键菜单唯一化：语言栏三套 MENU 资源下线，右键入口迁到「快捷设置栏」品牌图标 | `docs/adr/0038-single-context-menu-brand-icon-entry.md` | Accepted |
| 0039 | 0039. 云端账号与多端同步：Cloudflare Workers + R2/D1 后端，客户端用系统自带能力，端到端加密，合并落在客户端 | `docs/adr/0039-cloud-account-sync-architecture.md` | Accepted |
| 0040 | 0040. 快捷设置栏的全/半角状态源统一为 `ascii_punct`，并由中英切换联动标点宽度 | `docs/adr/0040-panel-fullwidth-state-source-and-shift-punct-linkage.md` | Accepted |
| 0041 | 0041. 快捷面板的「全/半角」只驱动 `ascii_punct`（全角 = 中文标点），数字与其他符号恒半角；点按钮不抢宿主焦点 | `docs/adr/0041-punct-width-drives-ascii-punct-only.md` | Accepted |
| 0042 | 0042. 会话门禁前置到「杀旧实例」之前；前端补拉改为连续失败阈值 + 按会话计数；诊断日志带毫秒时间戳 | `docs/adr/0042-session-gate-precedes-server-shutdown.md` | Accepted |
| 0043 | 0043. 标点语言在提交边界转换：纯标点提交按 `ascii_punct` 转半角/全角，不引入 `full_shape` 选表 | `docs/adr/0043-punct-language-conversion-at-commit-boundary.md` | Accepted |
| 0044 | 0044. 语言栏项退出常驻托盘：摘除 `TF_LBI_STYLE_SHOWNINTRAY`，保留语言栏项本身（状态文字 / 左键面板 / 右键菜单） | `docs/adr/0044-language-bar-item-exits-persistent-tray.md` | Superseded by 0053 |
| 0045 | 0045. 发布版本号由 `env.bat` 钉死，`build.bat` 不再无条件覆盖 | `docs/adr/0045-product-version-pinned-by-env-bat.md` | Accepted |
| 0051 | 0051. 快捷设置栏位置按「工作区比例」锚定，分辨率/显示器变化时重锚，锚点以 v2 落盘 | `docs/adr/0051-quickpanel-position-anchored-to-workarea-ratio.md` | Accepted |
| 0052 | 0052. 快捷设置栏按方向 A 重绘：32-bit BGRA DIB 自建 src-over 合成 + `UpdateLayeredWindow`，半透明面板体 / 发丝描边 / 分层软投影 | `docs/adr/0052-quickpanel-direction-a-layered-translucent-theme.md` | Accepted |
| 0053 | 0053. 语言栏项永久隐藏：托盘「中英」图标改用 `TF_LBI_STYLE_HIDDENSTATUSCONTROL` + `TF_LBI_STATUS_HIDDEN`（修订 0044） | `docs/adr/0053-langbar-item-permanently-hidden.md` | Accepted |
| 0054 | 0054. 客户端密钥派生：自实现 PBKDF2-HMAC-SHA256 + HKDF（CNG 的 PBKDF2 默认 PRF=SHA-1、且无 HKDF），salt 按邮箱确定性派生 | `docs/adr/0054-client-key-derivation-and-salt-strategy.md` | Accepted |
| 0055 | 0055. 同步引擎调度与收敛：单后台线程 + 事件唤醒（无轮询），防抖 5 分钟 / 推送全局间隔 15 分钟 / 定时 60 分钟拉取 | `docs/adr/0055-cloud-sync-engine-scheduling-and-convergence.md` | Accepted |
| 0056 | 0056. 本地改动钩子：进程内直连（函数指针槽），不新增 IPC 消息 | `docs/adr/0056-local-change-hook-in-process-direct-link.md` | Accepted |
| 0057 | 0057. item_key 的 TAB 分隔符是客户端既有契约，服务端字符集必须放行 TAB | `docs/adr/0057-item-key-tab-separator-contract.md` | Accepted |
| 0058 | 0058 · 验证码发信通道改走第三方 HTTPS 邮件 API（Resend 兼容） | `docs/adr/0058-third-party-https-mail-api-channel.md` | Accepted |
| 0059 | 0059. item_key 对服务端不透明：以口令派生的 HMAC 身份替代明文词条 | `docs/adr/0059-item-key-opaque-mac-identity.md` | Accepted |
| 0060 | 0060. 空闲 CPU 判据口径统一为「占单核」；单核口径的测量窗口下限 16 s；性能归因必须以 A/B 对照为前提 | `docs/adr/0060-idle-cpu-single-core-window-and-attribution-method.md` | Accepted |
| 0061 | 0061. 用户词典同步的 rime 生命周期口径：Start/End 必须配对，levers 调用一律加 SEH 护栏，生命周期操作必须互斥 | `docs/adr/0061-rime-lifecycle-paired-maintenance-and-seh-guards.md` | Accepted |
| 0062 | 0062. 云同步的维护准入闸门：无活跃输入会话才允许 finalize，用户会话不得被同步打断 | `docs/adr/0062-cloud-sync-maintenance-gate-and-session-preservation.md` | Accepted（决策 1 由 0065 修订） |
| 0063 | 0063. 账号页信息架构：按登录态互斥的两套视图 + 四个独立子窗口（验证码 / 注册 / 找回口令 / 设备与云数据） | `docs/adr/0063-account-page-information-architecture-and-state-views.md` | Proposed |
| 0064 | 0064. 服务端「忘记密码 / 重置口令」端点：两段式 start/confirm + 独立重置码表（用途隔离）+ 服务端只收派生 auth_key | `docs/adr/0064-server-password-reset-endpoints.md` | Proposed |
| 0065 | 0065. 云同步维护准入闸门的新判据：「最近有输入」+ 未上屏组合串 + 会话惰性复活（修订 0062 决策 1） | `docs/adr/0065-cloud-sync-gate-idle-criteria-and-session-revival.md` | Accepted |
| 0066 | 0066. 账号与同步窗口的槽位状态机：清槽位提前于反注册 + 复用前探活 + 关闭统一走 WM_CLOSE | `docs/adr/0066-account-window-slot-state-machine.md` | Accepted |
| 0067 | 0067. 孤儿 IPC 会话回收：客户端自报宿主 pid + 服务端惰性清扫（只在「pid 已知且该进程确实不在」时回收） | `docs/adr/0067-orphan-ipc-session-reclaim.md` | Accepted |
| 0068 | 0068. 账号页 UI 的 DPI 等比缩放：布局表以 96dpi 为基准、整表按有效 DPI 等比缩放（修复 >150% 缩放下换钥提示被裁，ADR 0063 几何口径修订） | `docs/adr/0068-account-ui-dpi-proportional-scaling.md` | Accepted |
| 0069 | 0069. 账号页「最近一次同步时间与结果」的可见性：把 `sync_status()` 写进 `kIdSyncStatus`(1017)（补上 spec 100 FR-016 的实现缺失；1017 此前永远停在占位文案） | `docs/adr/0069-account-sync-status-observability.md` | Accepted |
| 0070 | 0070. 同步路径补 401→续期→重试：访问令牌过期不再让同步持续失败（续期以回调注入，同步客户端不碰凭据） | `docs/adr/0070-sync-path-token-refresh-retry.md` | Accepted |
| 0071 | 0071. 云端形态非法的旧条目不再毒化整轮同步：开箱侧按写回口径跳过并单独计数，本地解析侧同口径收窄，`JoinDictRow` 改为显式报错 | `docs/adr/0071-malformed-cloud-entry-skip-instead-of-poisoning-round.md` | Accepted |
| 0072 | 0072. 成功态「最近同步」显示本轮提示：结构化 notices 通道（成功态 1017 不再丢弃轮次 message；无提示时文案逐字不变） | `docs/adr/0072-sync-round-notices-visible-in-success-status.md` | Accepted |
| 0073 | 0073. 客户端推送分批对齐服务端上限：单批 64 条 + 编译期护栏（**决策 5 已被 0074 修订**） | `docs/adr/0073-client-push-batch-aligns-with-server-limit.md` | Accepted（决策 5 由 0074 修订） |
| 0074 | 0074. 推送批量吞吐：服务端并发化 + 客户端批量/超时重估（修订 0073 决策 5） | `docs/adr/0074-push-batch-throughput-server-concurrency-and-client-timeout.md` | Accepted |
| 0075 | 0075. 注册发信失败按「永久拒绝 / 临时故障 / 配置错误」分流：上游 4xx ⇒ 422 `mail_recipient_rejected`，失败注册一律回滚（DELETE 优先、UPDATE 失效化降级），诊断头带上游 status 与回滚结果 | `docs/adr/0075-register-mail-rejection-semantics-and-failed-registration-rollback.md` | Accepted |
| 0076 | 0076. 推送写放大治理与失败注册零写入化：写预算护栏（超限 429 零写入）、设备/令牌上限、失败注册与重发改「先发信后落库」（批次 BR） | `docs/adr/0076-cloud-write-amplification-governance-and-zero-write-registration.md` | Accepted |
| 0077 | 0077. 云同步存储架构改桶级索引：D1 从「逐条索引」降为「设备 × 桶」双维索引，词条包落 R2，写入量与词条数解耦（批次 BR-①f） | `docs/adr/0077-bucket-level-sync-storage-architecture.md` | Proposed |
| 0080 | 0080. U1 对象写入补偿语义：版本化 key、提交后删旧对象、孤儿兜底 GC | `docs/adr/0080-u1-object-write-compensation-versioned-key-and-orphan-gc.md` | Accepted |
| 0081 | 0081. 云同步判据④替代口径与 BR-①g 规则 1 v2（桶空间真实库存证据）+ F3 桶端点 HTTP 状态诊断行（**草案**，未生效） | `docs/adr/0081-cloud-sync-criterion-four-substitute-and-bucket-rule-one-v2-draft.md` | Draft |
| 0082 | 0082. 用户词典快照的「新鲜度 + 归属」护栏：导出侧只认**本轮被改写**且归属当前 uid 的快照，杜绝「上一轮陈旧快照冒充本轮导出」（阶段 3 P0 假空修复） | `docs/adr/0082-userdict-snapshot-freshness-and-ownership-guards.md` | Accepted |

- Numbers `0002`-`0006` are **unused**: no ADR file has ever carried
  those numbers (`git log --diff-filter=D -- docs/adr/` returns nothing, and
  `git ls-tree HEAD docs/adr/` lists only the files above). Pick the next
  free number rather than filling the gap.
- The **Status** column is copied from each ADR's own status field. The
  label differs by generation (`- **Status**:` in 0007-0013,
  `- **状态**:` in 0014-0024, a `## Status` section in 0001), so read the
  ADR itself for the authoritative value.

## When to write an ADR

Write one when the decision:

- pins the project to a constraint that future changes will have to
  honor (e.g. "we ship only x86 because of PPL + librime Win32-only"),
- introduces a new vocabulary term that belongs in `CONTEXT.md` §3,
- changes an existing invariant (`CONTEXT.md` §4) or constitution
  principle (`.specify/memory/constitution.md`),
- is the kind of choice where "we did this six months ago, why?"
  is a real question future-you (or a future skill) will ask.

Do **not** write an ADR for:

- a bug fix with a clear root cause (use `.specify/memory/lessons-learned.md`),
- an implementation detail inside a single module (use a code comment),
- a routine feature spec (use `.specify/specs/NNN-*/`).

## File format

Filename: `NNNN-kebab-case-summary.md`, zero-padded to four digits.
Start at `0001`. Pick the next number that does not collide with an
existing file in this directory.

Each ADR is **self-contained** and uses the four-section MADR shape:

```markdown
# NNNN. Title

- **Status**: Proposed | Accepted | Superseded by NNNN
- **Date**: YYYY-MM-DD
- **Deciders**: <name, agent, or "Fluxing maintainers">
- **Related**: <issue #>, <spec NNN>, <PR #> (any of these, as applicable)

## Context

What was the situation? What forces were at play? What constraints
(constitutional, technical, user-data) shaped the choice?

## Decision

What was chosen? State it in the imperative ("We …", "The fork …").
If alternatives were considered, list them with a one-line rejection
reason each.

## Consequences

What becomes easier? What becomes harder? What new constraints does
this impose on future changes? If the decision is reversible, say so;
if it is not, say *that* too.
```

### Worked example (skeleton, do **not** add unless a real decision matches)

```markdown
# 0001. WeaselServer runs as Protected Process Light on Windows

- **Status**: Accepted
- **Date**: 2026-07-09
- **Deciders**: Fluxing maintainers
- **Related**: constitution §P7, lessons L17, L18

## Context

WeaselServer supervises the RIME engine and must survive arbitrary
user logon activity. On Windows, PPL prevents standard user processes
from terminating or injecting into the supervisor, which protects
user-dictionary integrity against tampering by malware running as the
same user. The cost is that legitimate replacement of WeaselServer.exe
during an upgrade also fails — `taskkill /F` is denied, and the new
binary will not load until the user logs out or reboots.

## Decision

WeaselServer.exe ships as a PPL binary. Installer upgrades replace
the file on disk but the running process is replaced only at the next
logon or reboot. The user is informed via a "logout to apply update"
prompt at the end of the installer.

## Consequences

- ✅ User-dictionary integrity is preserved against same-user tampering.
- ✅ Crash-recovery is simpler (WeaselServer cannot be killed mid-deploy).
- ⚠️ Inner-loop testing of WeaselServer changes requires a logout/reboot
  per iteration; this is the dominant cost in PPL-aware development.
- ⚠️ Auto-updates cannot apply in-session; users on long-running RDP
  sessions must explicitly log out for upgrades to take effect.
```

## Lifecycle

- `Status: Proposed` — drafted but not yet adopted; expect revisions.
- `Status: Accepted` — adopted. This is the canonical record of the
  decision. Do not edit the body of an accepted ADR; supersede it
  with a new ADR that links back.
- `Status: Superseded by NNNN` — replaced by a later decision. The
  file stays in the directory for history; do not delete.

## Cross-references

- **Vocabulary updates**: if an ADR introduces a new term, add it to
  `CONTEXT.md` §3 in the same change.
- **Invariant updates**: if an ADR changes a rule in `CONTEXT.md` §4
  or `.specify/memory/constitution.md`, the change is **major** and
  requires an amendment to the constitution (governance §Amendment
  Process) and a fresh ADR.
- **Spec linkage**: if a spec implements a decision recorded here,
  cite the ADR number in `spec.md` and `plan.md`.

## See also

- [CONTEXT.md §7](../CONTEXT.md#7-adrs-architecture-decision-records) —
  the consumer-facing description of this directory
- [AGENTS.md §9](AGENTS.md#9-handoff--relay-prompt-mandatory) — the
  stage-completion handoff + relay-prompt requirement
- [docs/agents/domain.md](docs/agents/domain.md) — the consumer rules
  for `CONTEXT.md` and `docs/adr/`
- [.specify/memory/constitution.md](.specify/memory/constitution.md) —
  binding principles and the amendment process
