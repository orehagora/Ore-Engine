#include "speech_voice.h"
#include <windows.h>
#include <sapi.h>
#include <winrt/base.h>
#include <algorithm>

struct TipVoice::Impl {
  ISpVoice* voice = nullptr;
  HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

  explicit Impl(bool alternate) {
    if (SUCCEEDED(com) || com == RPC_E_CHANGED_MODE)
      CoCreateInstance(__uuidof(SpVoice), nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&voice));
    if (!voice || !alternate) return;
    voice->SetRate(2);
    ISpObjectTokenCategory* category = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(SpObjectTokenCategory), nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&category)))) return;
    IEnumSpObjectTokens* tokens = nullptr;
    if (SUCCEEDED(category->SetId(SPCAT_VOICES, FALSE)) && SUCCEEDED(category->EnumTokens(nullptr, nullptr, &tokens))) {
      ISpObjectToken* current = nullptr;
      voice->GetVoice(&current);
      LPWSTR current_id = nullptr;
      if (current) {
        current->GetId(&current_id);
        current->Release();
      }
      ISpObjectToken* token = nullptr;
      while (tokens->Next(1, &token, nullptr) == S_OK) {
        LPWSTR id = nullptr;
        token->GetId(&id);
        bool preferred = id && current_id && wcscmp(id, current_id) != 0 && SUCCEEDED(voice->SetVoice(token));
        CoTaskMemFree(id);
        token->Release();
        if (preferred) break;
      }
      CoTaskMemFree(current_id);
      tokens->Release();
    }
    category->Release();
  }

  ~Impl() {
    if (voice) voice->Release();
    if (SUCCEEDED(com)) CoUninitialize();
  }
};

TipVoice::~TipVoice() { delete impl_; }

bool TipVoice::say(const std::string& text) {
  if (text.empty() || gain_ <= 0) return false;
  if (!impl_) impl_ = new Impl(alternate_);
  if (!impl_->voice) return false;
  impl_->voice->SetVolume(static_cast<USHORT>(gain_ * 100));
  return SUCCEEDED(impl_->voice->Speak(winrt::to_hstring(text).c_str(), SPF_ASYNC | SPF_IS_NOT_XML, nullptr));
}

void TipVoice::stop() {
  if (impl_ && impl_->voice) impl_->voice->Speak(nullptr, SPF_ASYNC | SPF_PURGEBEFORESPEAK, nullptr);
}

void TipVoice::volume(float gain) {
  gain_ = std::clamp(gain, 0.0f, 1.0f);
  if (impl_ && impl_->voice) impl_->voice->SetVolume(static_cast<USHORT>(gain_ * 100));
}

bool TipVoice::speaking() const {
  return impl_ && impl_->voice && impl_->voice->WaitUntilDone(0) == S_FALSE;
}
