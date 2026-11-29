// spec 100 阶段 D · T305 用户词典后端（rime levers 实现）
//
// 只进 WeaselServer 工程，不进 test/TestFluxingCloud（单测用假实现）。
//
// ★
// 通道（真相源：docs/research/fluxing-cloud-2026-11/userdict-merge-semantics.md）
//   导出 = `backup_user_dict`（快照，含墓碑 / dee / 逐条 tick / /tick）
//   还原 = `restore_user_dict`（内部即 UserDbMerger：abs(commits) 择优、
//          dee 取 max、tick 抬升；幂等）
//   **不用** export/import：那对原语会丢 dee/tick、跳过墓碑、把 -1 放大成
//   -2、把 0 写成垃圾条目，还会给不存在的库静默建库。
//
// ★ 互斥（CLAUDE.md 硬约束 + leveldb LOCK）
//   备份 / 还原必须发生在「维护态」里。维护态必须经由
//   RimeWithWeaselHandler（它会一并清掉会话表），而 handler 归
//   WeaselServerApp 所有 ⇒ 这里通过 CloudUserDictIo 的维护态钩子回调。
//
// PCH 纪律：PrecompiledHeader=NotUsing + 自带 #define NOMINMAX。

#define NOMINMAX

#include "CloudUserDictIo.h"

#include "../../include/FluxingDiagLog.h"

#include <rime_api.h>
#include <rime_levers_api.h>

// spec 100 阶段 D：维护态宿主（WeaselServerApp 传入它的 handler）。
#include "CloudMaintenanceHost.h"
#include <RimeWithWeasel.h>

// 批次 AQ · rime 生命周期互斥体（ADR 0061）。
#include "FluxingRimeLifecycle.h"

#include <windows.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace fluxing {
namespace cloud {

namespace {

// 维护态宿主（WeaselServerApp 注册）。
RimeWithWeaselHandler* g_maintenance_host = nullptr;

std::wstring Utf8ToWide(const std::string& s) {
  if (s.empty())
    return std::wstring();
  const int n =
      MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
  if (n <= 0)
    return std::wstring();
  std::wstring w((size_t)n, L'\0');
  MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
  return w;
}

std::string WideToUtf8(const std::wstring& w) {
  if (w.empty())
    return std::string();
  const int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(),
                                    nullptr, 0, nullptr, nullptr);
  if (n <= 0)
    return std::string();
  std::string s((size_t)n, '\0');
  WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], n, nullptr,
                      nullptr);
  return s;
}

bool ReadFileText(const std::wstring& path, std::string* out) {
  std::ifstream in(path.c_str(), std::ios::binary);
  if (!in)
    return false;
  std::ostringstream ss;
  ss << in.rdbuf();
  *out = ss.str();
  return true;
}

bool WriteFileText(const std::wstring& path, const std::string& text) {
  std::ofstream out(path.c_str(), std::ios::binary | std::ios::trunc);
  if (!out)
    return false;
  out.write(text.data(), (std::streamsize)text.size());
  out.flush();
  return out.good();
}

RimeLeversApi* GetLevers() {
  RimeModule* module = RimeFindModule("levers");
  if (module == nullptr || module->get_api == nullptr)
    return nullptr;
  return reinterpret_cast<RimeLeversApi*>(module->get_api());
}

// ---------------------------------------------------------------------------
// ★ SEH 护栏（ADR 0061）
//
// 崩溃根因：rime 一旦 finalize，Registry 被清空 ⇒ levers 里的
// UserDb::Require("userdb") 返回 nullptr ⇒ UserDictManager::GetUserDictList
// 里 component->extension() 空指针解引用 ⇒ 0xC0000005。
//
// 这里把每个 levers 调用都包进 __try/__except：访问冲突一律降级成
// 「本轮失败 + 中文错误」，**绝不让它变成进程崩溃**。
//
// ⚠ MSVC 规定：含 __try 的函数不能有需要对象展开的局部变量 ⇒ 这些函数
//   刻意只收指针 / 整数，不放任何 C++ 对象。
// ---------------------------------------------------------------------------

// 返回 1 = 初始化成功，0 = 正常返回「没有词典」，-1 = 访问冲突。
int SafeUserDictIteratorInit(RimeLeversApi* levers, RimeUserDictIterator* iter) {
  __try {
    return levers->user_dict_iterator_init(iter) ? 1 : 0;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return -1;
  }
}

// 返回 1 = 取到名字，0 = 枚举结束，-1 = 访问冲突。
int SafeNextUserDict(RimeLeversApi* levers,
                      RimeUserDictIterator* iter,
                      const char** name) {
  __try {
    const char* n = levers->next_user_dict(iter);
    if (name != nullptr)
      *name = n;
    return n != nullptr ? 1 : 0;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    if (name != nullptr)
      *name = nullptr;
    return -1;
  }
}

void SafeUserDictIteratorDestroy(RimeLeversApi* levers,
                                 RimeUserDictIterator* iter) {
  __try {
    levers->user_dict_iterator_destroy(iter);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    // 访问冲突：忽略（迭代器已经不可用）。
  }
}

bool SafeBackupUserDict(RimeLeversApi* levers, const char* dict) {
  __try {
    return levers->backup_user_dict(dict) ? true : false;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool SafeRestoreUserDict(RimeLeversApi* levers, const char* snapshot) {
  __try {
    return levers->restore_user_dict(snapshot) ? true : false;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

std::string RimeUserId() {
  RimeApi* rime = rime_get_api();
  if (rime == nullptr || rime->get_user_id == nullptr)
    return std::string();
  const char* uid = rime->get_user_id();
  if (uid == nullptr)
    return std::string();
  return std::string(uid);
}

// 快照的候选落点。librime 的 sync_dir 在「跑过部署」与「没跑过部署」两种
// 装机状态下指向不同位置（T102 §3.4）⇒ 逐个候选找第一个存在的。
std::vector<std::wstring> SnapshotCandidates(const std::string& dict) {
  std::vector<std::wstring> out;
  const std::wstring file = Utf8ToWide(dict) + L".userdb.txt";
  RimeApi* rime = rime_get_api();

  if (rime != nullptr) {
    char buf[1024];
    buf[0] = '\0';
    if (rime->get_user_data_sync_dir != nullptr) {
      rime->get_user_data_sync_dir(buf, sizeof(buf));
      if (buf[0] != '\0')
        out.push_back(Utf8ToWide(buf) + L"\\" + file);
    }
    const std::string uid = RimeUserId();
    if (!uid.empty()) {
      char udir[1024];
      udir[0] = '\0';
      if (rime->get_user_data_dir_s != nullptr) {
        rime->get_user_data_dir_s(udir, sizeof(udir));
        if (udir[0] != '\0')
          out.push_back(Utf8ToWide(udir) + L"\\sync\\" + Utf8ToWide(uid) +
                        L"\\" + file);
      }
    }
  }

  wchar_t cwd[MAX_PATH];
  cwd[0] = L'\0';
  if (GetCurrentDirectoryW(MAX_PATH, cwd) != 0) {
    std::wstring base = std::wstring(cwd) + L"\\sync";
    const std::string uid = RimeUserId();
    if (!uid.empty())
      base += L"\\" + Utf8ToWide(uid);
    out.push_back(base + L"\\" + file);
  }
  return out;
}

// ★ 阶段 3（ADR 0082）：快照文件的探测值（Windows 侧采集）。
struct SnapshotProbe {
  bool existed = false;
  unsigned long long size = 0;
  unsigned long long write_ticks = 0;
};

bool ProbeSnapshotFile(const std::wstring& path, SnapshotProbe* out) {
  if (out == nullptr)
    return false;
  out->existed = false;
  out->size = 0;
  out->write_ticks = 0;
  WIN32_FILE_ATTRIBUTE_DATA data;
  ZeroMemory(&data, sizeof(data));
  if (GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data) == 0)
    return false;
  out->existed = true;
  out->size = (static_cast<unsigned long long>(data.nFileSizeHigh) << 32) |
              static_cast<unsigned long long>(data.nFileSizeLow);
  out->write_ticks =
      (static_cast<unsigned long long>(data.ftLastWriteTime.dwHighDateTime)
       << 32) |
      static_cast<unsigned long long>(data.ftLastWriteTime.dwLowDateTime);
  return true;
}

// ★ 阶段 3：挑选「本轮 backup 真的改写了」的快照候选。
//   旧口径（FindSnapshotFile）= **候选存在即用** ⇒ 可能读到上一轮的陈旧
//   快照（假空 / 陈旧导出）。新口径 = 必须本轮被改写（新建 / 大小变化 /
//   最后写入时间变新）；多个候选都被改写时优先取属于当前 uid 目录的那个。
//   返回候选下标；没有合格候选 ⇒ -1（调用方必须判失败，**不得**回退到
//   旧候选继续导出陈旧内容）。
int FindFreshenedSnapshotIndex(const std::vector<std::wstring>& candidates,
                               const std::vector<SnapshotProbe>& before) {
  const std::string uid = RimeUserId();
  int first_fresh = -1;
  int first_owned = -1;
  for (size_t i = 0; i < candidates.size() && i < before.size(); ++i) {
    SnapshotProbe after;
    ProbeSnapshotFile(candidates[i], &after);
    UserDictSnapshotProbe b;
    b.existed = before[i].existed;
    b.size = before[i].size;
    b.write_ticks = before[i].write_ticks;
    UserDictSnapshotProbe a;
    a.existed = after.existed;
    a.size = after.size;
    a.write_ticks = after.write_ticks;
    if (!IsUserDictSnapshotFreshened(b, a))
      continue;
    if (first_fresh < 0)
      first_fresh = static_cast<int>(i);
    if (first_owned < 0 &&
        IsUserDictSnapshotOwnedByUserId(WideToUtf8(candidates[i]), uid))
      first_owned = static_cast<int>(i);
  }
  if (first_owned >= 0)
    return first_owned;
  return first_fresh;
}

// rime 生命周期锁（进程内唯一）：云同步轮之间、以及云同步轮与部署器维护之间
// 互斥（ADR 0061）。拿不到就跳过本轮，绝不阻塞用户输入。
constexpr DWORD kLifecycleWaitMs = 2000;
fluxing::rime_lifecycle::ScopedRimeLifecycleLock g_rime_lifecycle_lock;

std::wstring TempSnapshotPath(const std::string& dict) {
  wchar_t tmp[MAX_PATH];
  tmp[0] = L'\0';
  if (GetTempPathW(MAX_PATH, tmp) == 0)
    return std::wstring();
  std::wstring path(tmp);
  if (!path.empty() && path[path.size() - 1] != L'\\')
    path += L'\\';
  path += L"fluxing_cloud_" + Utf8ToWide(dict) + L"_" +
          std::to_wstring(GetCurrentProcessId()) + L".userdb.txt";
  return path;
}

class RimeUserDictBackend : public IUserDictBackend {
 public:
  // ADR 0062: 维护准入闸门 —— 问维护态宿主（= RimeWithWeaselHandler）。
  //
  // 宿主没注册时**放行**：那时的失败会被 BeginMaintenance 用既有的中文
  // 原因报出来（「输入法引擎尚未就绪，无法进入维护模式。」），不必在这里
  // 改口径。
  bool CheckMaintenanceGate(std::string* reason) const override {
    if (reason != nullptr)
      reason->clear();
    if (g_maintenance_host == nullptr)
      return true;
    return g_maintenance_host->CanEnterMaintenance(reason);
  }

  bool BeginMaintenance(std::string* err) override {
    // ADR 0062 纵深防御：进入维护前再问一次闸门。
    // 正常路径上协调器已在 SyncOnce 最前面挡过一次；这里防的是别的调用方
    // 直接摸到本后端。失败时由协调器复查闸门 => 归类为「跳过」而非「失败」。
    std::string gate_reason;
    if (!CheckMaintenanceGate(&gate_reason)) {
      if (err)
        *err = MaintenanceGateSkipMessage();
      return false;
    }
    // ★ 修复（ADR 0061 · 崩溃根因）：
    //   旧实现只调 StartMaintenance()（= rime_api->finalize()，会清空 Registry）
    //   就去用 levers ⇒ UserDb::Require("userdb") 返回 nullptr ⇒ 0xC0000005。
    //   现在 Start 之后**立刻 End**：EndMaintenance 在 m_disabled 时会
    //   Initialize() ⇒ 组件重新注册、rime 回到可用态 ⇒ levers 拿得到有效的
    //   userdb 组件；而且此刻没有会话，用户库处于「无人占用」的独占态，
    //   leveldb 的 LOCK 不会与我们自己打开的实例冲突。
    //
    // ★ 另加一把 rime 生命周期锁：同一时刻只允许一轮「需要独占用户库」的操作。
    if (!g_rime_lifecycle_lock.Acquire(
            fluxing::rime_lifecycle::DefaultLockName(), kLifecycleWaitMs)) {
      if (err)
        *err = "输入法引擎正忙（可能正在部署或上一轮同步尚未结束），本轮跳过用户词典同步。";
      return false;
    }
    std::string begin_err;
    if (!CallCloudBeginMaintenance(&begin_err)) {
      g_rime_lifecycle_lock.Release();
      if (err)
        *err = begin_err.empty() ? "无法进入用户词典维护模式。" : begin_err;
      return false;
    }
    std::string end_err;
    if (!CallCloudEndMaintenance(&end_err)) {
      g_rime_lifecycle_lock.Release();
      if (err)
        *err = end_err.empty() ? "输入法引擎未能回到可用状态。" : end_err;
      return false;
    }
    return true;
  }

  bool EndMaintenance(std::string* err) override {
    // rime 已在 Begin 里回到可用态，这里只释放生命周期锁。
    if (!g_rime_lifecycle_lock.held()) {
      if (err)
        *err = "用户词典维护态未持有。";
      return false;
    }
    g_rime_lifecycle_lock.Release();
    return true;
  }

  bool ExportUserDict(std::string* out, std::string* err) override {
    if (out == nullptr) {
      if (err)
        *err = "内部错误：词典导出目标为空。";
      return false;
    }
    out->clear();

    RimeLeversApi* levers = GetLevers();
    if (levers == nullptr) {
      if (err)
        *err = "rime 的词典管理模块不可用。";
      return false;
    }
    if (levers->user_dict_iterator_init == nullptr ||
        levers->next_user_dict == nullptr ||
        levers->user_dict_iterator_destroy == nullptr ||
        levers->backup_user_dict == nullptr) {
      if (err)
        *err = "rime 的词典备份接口不可用。";
      return false;
    }

    RimeUserDictIterator iter;
    const int init = SafeUserDictIteratorInit(levers, &iter);
    if (init < 0) {
      // 访问冲突：rime 刚被 finalize（Registry 已清空）⇒ 本轮放弃，绝不崩进程。
      if (err)
        *err = "输入法引擎当前不可用（可能正在部署），本轮跳过用户词典同步。";
      return false;
    }
    if (init == 0) {
      if (err)
        *err = "没有找到可同步的用户词典。";
      return false;
    }
    std::vector<std::string> dicts;
    const char* name = nullptr;
    for (;;) {
      const int step = SafeNextUserDict(levers, &iter, &name);
      if (step < 0) {
        SafeUserDictIteratorDestroy(levers, &iter);
        if (err)
          *err = "输入法引擎当前不可用（可能正在部署），本轮跳过用户词典同步。";
        return false;
      }
      if (step == 0)
        break;
      dicts.push_back(std::string(name));
    }
    SafeUserDictIteratorDestroy(levers, &iter);

    // 逐词典收集备份文本（「空内容」的判定统一放在过滤器里 · 单一真相源）。
    std::vector<std::string> backups;
    std::size_t stale_skipped = 0;
    for (size_t i = 0; i < dicts.size(); ++i) {
      // ★ 阶段 3：备份**之前**先探测候选快照 ⇒ 事后可判定本轮是否改写了它。
      const std::vector<std::wstring> candidates = SnapshotCandidates(dicts[i]);
      std::vector<SnapshotProbe> before;
      before.reserve(candidates.size());
      for (size_t c = 0; c < candidates.size(); ++c) {
        SnapshotProbe probe;
        ProbeSnapshotFile(candidates[c], &probe);
        before.push_back(probe);
      }
      // 备份失败的词典（不存在 / 锁不住）直接跳过，不算整体失败。
      const bool backup_ok = SafeBackupUserDict(levers, dicts[i].c_str());
      if (!backup_ok)
        continue;
      // ★ 阶段 3：只接受「本轮真的被改写」的快照 —— 陈旧快照一律不导出
      //   （旧口径 = 候选存在即用 ⇒ 假空 / 陈旧导出）。
      const int picked = FindFreshenedSnapshotIndex(candidates, before);
      if (picked < 0) {
        ++stale_skipped;
        continue;
      }
      std::string text;
      if (!ReadFileText(candidates[picked], &text))
        continue;
      backups.push_back(text);
    }

    // ★ ADR 0078 D2：**空内容不算导出成功**（空文件 / 只有元信息行）。
    //   旧口径在这里无条件 ++exported ⇒ 空快照会被当成正常内容上传到云端。
    //   ★ 语义订正（2026-11-29 取证）：还原侧是 UserDbMerger **合并**
    //   （librime/src/rime/lever/user_dict_manager.cc:73-105）⇒ 空快照
    //   **不会**清空本机词典；危害是「空 / 陈旧内容污染云端」。
    //   判据与还原侧同一份口径（R7）。
    std::vector<std::string> kept;
    std::size_t skipped_empty = 0;
    FilterUserDictTextsByContent(backups, &kept, &skipped_empty);
    for (std::size_t i = 0; i < kept.size(); ++i) {
      out->append(kept[i]);
      if (!out->empty() && out->at(out->size() - 1) != '\n')
        out->append("\n");
    }
    const int exported = static_cast<int>(kept.size());

    // 诊断行（事件驱动、不依赖调试器；ADR 0066 已坐实 OutputDebugStringW
    // 在无调试器机器上抓不到）。**只落计数，绝不落词条明文。**
    diag::AppendLine("cloudsync", "userdict export_empty_skipped=" +
                                      std::to_string(skipped_empty));
    // ★ 阶段 3：陈旧快照被丢弃的计数（本轮 backup 没改写任何候选）。
    diag::AppendLine("cloudsync", "userdict snapshot_stale_skipped=" +
                                      std::to_string(stale_skipped));

    if (exported == 0) {
      if (err)
        *err = skipped_empty > 0 ? "用户词典备份失败：备份内容为空。"
                                 : "用户词典备份失败：没有可导出的词典。";
      return false;
    }
    return true;
  }

  bool ImportUserDict(const std::string& text,
                      int* imported,
                      std::string* err) override {
    if (imported != nullptr)
      *imported = 0;

    RimeLeversApi* levers = GetLevers();
    if (levers == nullptr) {
      if (err)
        *err = "rime 的词典管理模块不可用。";
      return false;
    }
    if (levers->restore_user_dict == nullptr) {
      if (err)
        *err = "rime 的词典还原接口不可用。";
      return false;
    }

    std::vector<std::string> sections;
    std::string split_err;
    if (!SplitUserDictSnapshotSections(text, &sections, &split_err)) {
      if (err)
        *err = split_err;
      return false;
    }

    // ★ ADR 0078 D3：**0 数据行的段拒绝还原**（不写临时文件、不调 restore）。
    //   否则一份空快照会被送进 rime 的 UserDbMerger ⇒ 可能把本地的用户词典
    //   清空。判据口径与导出侧同一个函数（单一真相源 · R7）。
    std::vector<std::string> restorable;
    std::size_t rejected_empty = 0;
    FilterUserDictTextsByContent(sections, &restorable, &rejected_empty);

    int count = 0;
    std::string last_err;
    for (size_t i = 0; i < restorable.size(); ++i) {
      // 段首的 "#@/db_name" 决定这一段还原到哪个词典。
      std::string dict;
      const size_t nl = restorable[i].find('\n');
      const std::string first = restorable[i].substr(
          0, nl == std::string::npos ? restorable[i].size() : nl);
      const size_t tab = first.find('\t');
      if (tab != std::string::npos)
        dict = first.substr(tab + 1);

      const std::wstring path = TempSnapshotPath(dict);
      if (path.empty()) {
        last_err = "无法定位临时目录。";
        continue;
      }
      if (!WriteFileText(path, restorable[i])) {
        last_err = "写入临时快照失败。";
        continue;
      }
      // 批次 AQ · ADR 0061：restore 同样走 SEH 护栏 ⇒ rime 被 finalize
      // 期间访问冲突只会让本段失败，绝不崩进程。
      const bool ok = SafeRestoreUserDict(levers, WideToUtf8(path).c_str());
      DeleteFileW(path.c_str());
      if (!ok) {
        last_err = "还原词典「" + dict + "」失败。";
        continue;
      }
      ++count;
    }

    // 诊断行：事件驱动、只落计数（不落任何条目明文）。
    diag::AppendLine("cloudsync", "userdict import_empty_rejected=" +
                                      std::to_string(rejected_empty));

    if (count == 0) {
      if (err)
        *err = rejected_empty > 0
                   ? "用户词典还原失败：快照内容为空。"
                   : (last_err.empty() ? "词典还原失败。" : last_err);
      return false;
    }
    if (imported != nullptr)
      *imported = count;
    return true;
  }
};

}  // namespace

std::unique_ptr<IUserDictBackend> CreateRimeUserDictBackend() {
  return std::unique_ptr<IUserDictBackend>(new RimeUserDictBackend());
}

// 实现体留在 fluxing::cloud 内（要访问匿名命名空间里的 g_maintenance_host）；
// 全局入口见文件末尾，必须与 CloudMaintenanceHost.h 的声明严格一致。
void RegisterCloudMaintenanceHostImpl(RimeWithWeaselHandler* handler) {
  g_maintenance_host = handler;
  fluxing::cloud::SetCloudMaintenanceHooks(
      [](std::string* err) -> bool {
        if (g_maintenance_host == nullptr) {
          if (err)
            *err = "输入法引擎尚未就绪，无法进入维护模式。";
          return false;
        }
        g_maintenance_host->StartMaintenance();
        return true;
      },
      [](std::string* err) -> bool {
        if (g_maintenance_host == nullptr) {
          if (err)
            *err = "输入法引擎尚未就绪，无法退出维护模式。";
          return false;
        }
        g_maintenance_host->EndMaintenance();
        return true;
      });
}

}  // namespace cloud
}  // namespace fluxing

// 全局入口：WeaselServerApp 在构造期调用它注册维护态宿主。
// ★ 必须放在命名空间外 —— 声明在 CloudMaintenanceHost.h 里是全局作用域，
//   定义若留在 fluxing::cloud 内会得到不同的名字修饰 ⇒ LNK2001。
void RegisterCloudMaintenanceHost(RimeWithWeaselHandler* handler) {
  fluxing::cloud::RegisterCloudMaintenanceHostImpl(handler);
}
