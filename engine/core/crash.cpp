#include "crash.h"
#include "log.h"
#include <windows.h>
#include <dbghelp.h>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <ctime>

static const char* g_section = "unknown";
static int g_build;

std::string crash_write_report(const char* section, const std::string& body) {
  time_t t = time(nullptr);
  tm lt;
  localtime_s(&lt, &t);
  char stamp[32];
  strftime(stamp, sizeof stamp, "%Y%m%d_%H%M%S", &lt);
  CreateDirectoryA(ore_path("crashes").c_str(), nullptr);
  CreateDirectoryA(ore_path("crashes/open").c_str(), nullptr);
  for (int i = 1; i < 100; i++) { // two crashes in one second must not overwrite each other
    std::string path = ore_path(std::string("crashes/open/") + section + "_" + stamp + (i > 1 ? "_" + std::to_string(i) : "") + ".txt");
    HANDLE f = CreateFileA(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) continue;
    DWORD n;
    WriteFile(f, body.data(), (DWORD)body.size(), &n, nullptr);
    CloseHandle(f);
    return path;
  }
  return "";
}

static std::string stack_text(CONTEXT c) {
  HANDLE proc = GetCurrentProcess();
  char exe[MAX_PATH];
  GetModuleFileNameA(nullptr, exe, MAX_PATH);
  *strrchr(exe, '\\') = 0; // search the exe's own folder for its pdb first
  SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
  SymInitialize(proc, exe, TRUE);
  STACKFRAME64 f{};
  f.AddrPC.Offset = c.Rip, f.AddrPC.Mode = AddrModeFlat;
  f.AddrFrame.Offset = c.Rbp, f.AddrFrame.Mode = AddrModeFlat;
  f.AddrStack.Offset = c.Rsp, f.AddrStack.Mode = AddrModeFlat;
  std::string s;
  for (int i = 0; i < 64; i++) {
    if (!StackWalk64(IMAGE_FILE_MACHINE_AMD64, proc, GetCurrentThread(), &f, &c, nullptr, SymFunctionTableAccess64,
                     SymGetModuleBase64, nullptr) || !f.AddrPC.Offset)
      break;
    char buf[sizeof(SYMBOL_INFO) + 256]{};
    auto* sym = (SYMBOL_INFO*)buf;
    sym->SizeOfStruct = sizeof(SYMBOL_INFO), sym->MaxNameLen = 255;
    DWORD64 off64 = 0;
    DWORD off = 0;
    IMAGEHLP_LINE64 line{sizeof line};
    char row[600];
    const char* name = SymFromAddr(proc, f.AddrPC.Offset, &off64, sym) ? sym->Name : "?";
    if (SymGetLineFromAddr64(proc, f.AddrPC.Offset, &off, &line))
      snprintf(row, sizeof row, "  #%02d %016llx %s+0x%llx  %s:%lu\n", i, f.AddrPC.Offset, name, off64, line.FileName, line.LineNumber);
    else
      snprintf(row, sizeof row, "  #%02d %016llx %s+0x%llx\n", i, f.AddrPC.Offset, name, off64);
    s += row;
  }
  SymCleanup(proc);
  return s;
}

static void report(const char* what, unsigned long code, void* addr, const CONTEXT& c) {
  char head[400];
  snprintf(head, sizeof head, "section: %s\nbuild: %d\nkind: %s\nexception_code: 0x%08lX\naddress: %p\n\ncall stack:\n",
           g_section, g_build, what, code, addr);
  crash_write_report(g_section, head + stack_text(c) + "\nlast log lines:\n" + log_tail());
}

static LONG WINAPI on_exception(EXCEPTION_POINTERS* ep) {
  report("exception", ep->ExceptionRecord->ExceptionCode, ep->ExceptionRecord->ExceptionAddress, *ep->ContextRecord);
  return EXCEPTION_EXECUTE_HANDLER;
}

static void report_here_and_die(const char* what) {
  CONTEXT c;
  RtlCaptureContext(&c);
  report(what, 0, (void*)c.Rip, c);
  TerminateProcess(GetCurrentProcess(), 3);
}

void crash_uninstall() {
  SetUnhandledExceptionFilter(nullptr);
  signal(SIGABRT, SIG_DFL);
  _set_purecall_handler(nullptr);
  _set_invalid_parameter_handler(nullptr);
}

void crash_install(const char* section, int build) {
  g_section = section, g_build = build;
  SetUnhandledExceptionFilter(on_exception);
  signal(SIGABRT, [](int) { report_here_and_die("abort"); });
  _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
  _set_purecall_handler([] { report_here_and_die("pure virtual call"); });
  _set_invalid_parameter_handler([](const wchar_t*, const wchar_t*, const wchar_t*, unsigned, uintptr_t) {
    report_here_and_die("invalid parameter");
  });
}
