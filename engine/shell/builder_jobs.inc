// The shell owns requests. Only the broker publishes approved game bindings.
namespace MechanicJobs {
using J=nlohmann::json;
static J approved=J::object(), status=J::object();
static size_t revision=0;
static HANDLE worker=nullptr;
static ULONGLONG pollAt=0, startAt=0;
static std::string message;
static bool interactive=false;
static fs::path root() {return res_path("res://work/studio-mechanics");}
static bool enqueue(const fs::path& file,const std::string& id) {
  std::error_code ec;
  fs::create_directories(file.parent_path(),ec);
  if(ec) return false;
  if(fs::exists(file,ec)) {
    auto prior=J::parse(read_text(file.string()),nullptr,false);
    return prior.is_object() && prior.value("id","")==id;
  }
  return write_atomic(file.string(),J{{"id",id}}.dump());
}
static fs::path request_path(const std::string& id) {
  return root()/"inbox"/(std::to_string(std::hash<std::string>{}(id))+".json");
}
static std::string phase(const std::string& id) {
  if(!status.contains(id)) return {};
  auto p=status.at(id).value("phase","");
  if(!g_auto_generation && p!="Ready" && p!="Rejected" && p!="Blocked") return "Queued";
  return p;
}
static bool request(const std::string& id) {
  if(!interactive || approved.contains(id)) return false;
  std::error_code ec;
  if(fs::exists(request_path(id),ec)) return true;
  if(!enqueue(request_path(id),id)) {
    message="Unable to save the mechanic request";return false;
  }
  status[id]={{"phase","Queued"}};
  message=id+" queued";
  pollAt=0;
  return true;
}
static J keys() {
  J ids=J::array();
  for(auto& [id,job]:approved.items()) ids.push_back(id);
  return ids;
}
static bool refresh() {
  auto now=GetTickCount64();
  if(now<pollAt) return false;
  pollAt=now+1200;
  auto registry=res_path("res://library/catalog/studio_approved.json");
  std::error_code ec;
  bool changed=false;
  if(fs::exists(registry,ec)) {
    auto next=J::parse(read_text(registry),nullptr,false);
    if(next.is_object() && next!=approved) {
      approved=std::move(next);++revision;changed=true;
    }
  }
  if(!interactive) return changed;
  int code=0;
  if(worker && agent_finished(worker,code)) {
    CloseHandle(worker);worker=nullptr;
    startAt=now+(code?30000:3000);
    if(code && g_auto_generation) message="Queue paused. Retrying in 30 seconds.";
  }
  auto file=root()/"status.json";
  if(fs::exists(file,ec)) {
    auto next=J::parse(read_text(file.string()),nullptr,false);
    if(next.is_object()) status=std::move(next);
  }
  int waiting=0;
  for(fs::directory_iterator it(root()/"inbox",ec),end;!ec && it!=end;it.increment(ec)) {
    if(it->path().extension()!=".json") continue;
    auto row=J::parse(read_text(it->path().string()),nullptr,false);
    if(!row.is_object()) continue;
    auto id=row.value("id","");
    if(id.empty() || approved.contains(id)) continue;
    ++waiting;
    auto p=phase(id);
    if(p.empty() || p=="Rejected" || p=="Blocked") status[id]={{"phase","Queued"}};
  }
  if(!waiting) {
    if(message.find("queued")!=std::string::npos || message.starts_with("Starting mechanic")) message.clear();
    return changed;
  }
  if(!g_auto_generation) {
    message=std::to_string(waiting)+" queued. Auto Generation is off.";
  } else if(!worker && now>=startAt) {
    auto script=res_path("res://tools/studio_mechanic_jobs.py");
    const char* args[]={"pythonw.exe",script.c_str(),nullptr};
    worker=start_agent(args);
    startAt=now+10000;
    message=worker?"Starting mechanic queue":"Python unavailable. Requests saved.";
  }
  return changed;
}
}
