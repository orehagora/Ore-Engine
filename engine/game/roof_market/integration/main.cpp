#include "campaign.h"

// Keep the shared worker's camera and editor entry points available to the
// existing game modules. This executable starts at the verification title.
#define main ore_ordinary_worker_entry
#include "../../main.cpp"
#undef main

int main(int argc, char** argv) {
  return roof_market::native_entry(argc, argv);
}
