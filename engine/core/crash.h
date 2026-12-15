#pragma once
#include <string>

// Installs SEH + abort/pure-call/invalid-parameter handlers that write crashes/open/<section>_<time>.txt.
void crash_install(const char* section, int build);
void crash_uninstall();
// Writes body to a new crashes/open/<section>_<yyyymmdd_hhmmss>.txt and returns its path (used by the shell for hangs).
std::string crash_write_report(const char* section, const std::string& body);
