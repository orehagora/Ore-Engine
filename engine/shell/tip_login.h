#pragma once
// The StreamElements Account ID and JWT, kept between runs so the owner enters them once.
// Encrypted with Windows DPAPI for the signed-in Windows user, stored outside the repo:
// %LOCALAPPDATA%\OreEngine\streamelements.bin (another user or PC cannot read it).
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wincrypt.h>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#pragma comment(lib, "crypt32.lib")

inline std::filesystem::path tip_login_path() {
  wchar_t* base = nullptr;
  size_t n = 0;
  std::filesystem::path dir = _wdupenv_s(&base, &n, L"LOCALAPPDATA") == 0 && base ? base : L".";
  free(base);
  return dir / L"OreEngine" / L"streamelements.bin";
}

inline bool save_tip_login(const std::string& room, const std::string& token, const std::filesystem::path& path = tip_login_path()) {
  std::string plain = room + '\n' + token;
  DATA_BLOB in{static_cast<DWORD>(plain.size()), reinterpret_cast<BYTE*>(plain.data())}, out{};
  const bool sealed = CryptProtectData(&in, L"Ore StreamElements", nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out);
  SecureZeroMemory(plain.data(), plain.size());
  if (!sealed) return false;
  std::error_code ec;
  std::filesystem::create_directories(path.parent_path(), ec);
  std::ofstream f(path, std::ios::binary | std::ios::trunc);
  f.write(reinterpret_cast<const char*>(out.pbData), out.cbData);
  LocalFree(out.pbData);
  return static_cast<bool>(f);
}

inline bool load_tip_login(std::string& room, std::string& token, const std::filesystem::path& path = tip_login_path()) {
  std::ifstream f(path, std::ios::binary);
  std::string sealed((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
  if (sealed.empty()) return false;
  DATA_BLOB in{static_cast<DWORD>(sealed.size()), reinterpret_cast<BYTE*>(sealed.data())}, out{};
  if (!CryptUnprotectData(&in, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) return false;
  std::string plain(reinterpret_cast<const char*>(out.pbData), out.cbData);
  SecureZeroMemory(out.pbData, out.cbData);
  LocalFree(out.pbData);
  const auto nl = plain.find('\n');
  if (nl != std::string::npos) room = plain.substr(0, nl), token = plain.substr(nl + 1);
  SecureZeroMemory(plain.data(), plain.size());
  return nl != std::string::npos && !room.empty() && !token.empty();
}

inline void forget_tip_login(const std::filesystem::path& path = tip_login_path()) {
  std::error_code ec;
  std::filesystem::remove(path, ec);
}
