#include "log.h"
#include <windows.h>
#include <commdlg.h>
#include <objbase.h>
#include <fstream>
#include <iterator>
#include <thread>
#pragma comment(lib,"comdlg32.lib")

std::string quote_arg(const std::string& arg);

namespace PlatformFight {
namespace {
std::wstring creator_wide(const std::string& t) {
  const int n=MultiByteToWideChar(CP_UTF8,0,t.data(),int(t.size()),nullptr,0);
  std::wstring w(size_t(std::max(n,0)),L'\0');
  if (n>0) MultiByteToWideChar(CP_UTF8,0,t.data(),int(t.size()),w.data(),n);
  return w;
}
std::string creator_narrow(const std::wstring& w) {
  const int n=WideCharToMultiByte(CP_UTF8,0,w.data(),int(w.size()),nullptr,0,nullptr,nullptr);
  std::string t(size_t(std::max(n,0)),'\0');
  if (n>0) WideCharToMultiByte(CP_UTF8,0,w.data(),int(w.size()),t.data(),n,nullptr,nullptr);
  return t;
}
std::string creator_run(const std::filesystem::path& file,const std::string& body,std::string& out,int& code) {
  {
    std::ofstream f(file,std::ios::binary|std::ios::trunc);
    f<<body;
    if (!f) return "Could not write the request";
  }
  const std::wstring root=std::filesystem::absolute(std::filesystem::path(creator_wide(data_root()))).wstring();
  std::wstring line=creator_wide("python "+quote_arg(creator_narrow((std::filesystem::path(root)/"tools"/"custom_fighter.py").wstring()))+" submit-json "+quote_arg(creator_narrow(file.wstring())));
  SECURITY_ATTRIBUTES sa{sizeof sa,nullptr,TRUE};
  HANDLE rd=nullptr, wr=nullptr;
  if (!CreatePipe(&rd,&wr,&sa,0)) return "Could not start the saver";
  SetHandleInformation(rd,HANDLE_FLAG_INHERIT,0);
  STARTUPINFOW si{};
  si.cb=sizeof si;
  si.dwFlags=STARTF_USESTDHANDLES;
  si.hStdInput=INVALID_HANDLE_VALUE;
  si.hStdOutput=wr;
  si.hStdError=INVALID_HANDLE_VALUE;
  PROCESS_INFORMATION pi{};
  const BOOL started=CreateProcessW(nullptr,line.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,root.c_str(),&si,&pi);
  CloseHandle(wr);
  if (!started) { CloseHandle(rd); return "Could not start python"; }
  const ULONGLONG deadline=GetTickCount64()+30000;
  char buffer[4096];
  auto drain=[&] {
    for (DWORD ready=0,n=0; PeekNamedPipe(rd,nullptr,0,nullptr,&ready,nullptr) && ready &&
         ReadFile(rd,buffer,std::min<DWORD>(ready,sizeof buffer),&n,nullptr) && n;) out.append(buffer,n);
  };
  bool late=false;
  for (;;) {
    drain();
    if (WaitForSingleObject(pi.hProcess,25)==WAIT_OBJECT_0) { drain(); break; }
    if (GetTickCount64()>deadline) { TerminateProcess(pi.hProcess,1); WaitForSingleObject(pi.hProcess,5000); late=true; break; }
  }
  DWORD status=1;
  GetExitCodeProcess(pi.hProcess,&status);
  code=late?-1:int(status);
  CloseHandle(rd);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  return late?"Saving timed out":"";
}
}
std::shared_ptr<CreatorTask> creator_submit(std::string body) {
  auto task=std::make_shared<CreatorTask>();
  std::thread([task,body=std::move(body)] {
    static std::atomic<unsigned> serial{0};
    std::error_code ec;
    const auto dir=std::filesystem::temp_directory_path(ec);
    if (ec) task->error="No temporary folder";
    else {
      const auto file=dir/("ore_custom_fighter_"+std::to_string(GetCurrentProcessId())+"_"+std::to_string(GetTickCount64())+"_"+std::to_string(serial++)+".json");
      try { task->error=creator_run(file,body,task->out,task->code); }
      catch (...) { task->error="Saving failed"; }
      std::filesystem::remove(file,ec);
    }
    task->done=true;
  }).detach();
  return task;
}
std::shared_ptr<CreatorTask> creator_pick_photo() {
  auto task=std::make_shared<CreatorTask>();
  std::thread([task] {
    const HRESULT com=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);
    wchar_t file[4096]{};
    OPENFILENAMEW dialog{};
    dialog.lStructSize=sizeof dialog;
    dialog.lpstrFilter=L"Pictures (PNG, JPEG, WebP)\0*.png;*.jpg;*.jpeg;*.webp\0";
    dialog.lpstrFile=file;
    dialog.nMaxFile=DWORD(std::size(file));
    dialog.lpstrTitle=L"Add photo";
    dialog.Flags=OFN_EXPLORER|OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR|OFN_HIDEREADONLY;
    if (GetOpenFileNameW(&dialog)) task->out=creator_narrow(file);
    if (SUCCEEDED(com)) CoUninitialize();
    task->done=true;
  }).detach();
  return task;
}
}
