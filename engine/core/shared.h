#pragma once
// The one block of shared memory between the shell and a worker. Plain struct, no locks:
// the shell compares `frame` to see a new picture; a torn frame for one frame is fine.
#include <cstdint>

constexpr uint32_t kShmMagic = 0x4F52450A; // "ORE\n"
constexpr uint32_t kShmVersion = 10;
constexpr int kShmMaxPixels = 1920 * 1080;

enum WorkerState : uint32_t { WS_STARTING, WS_RUNNING, WS_SAVING };
enum ShellCommand : uint32_t { CMD_NONE, CMD_SAVE_AND_EXIT, CMD_DEBUG_CRASH, CMD_DEBUG_HANG, CMD_SET_PROMPT };
enum class GameGenerationPhase : uint32_t { Idle, Planning, Building };

struct ShmInput {
  uint8_t keys[512];   // SDL scancodes, 1 = down; all 0 when the area has no focus
  float mouse_x, mouse_y; // in worker pixels
  uint32_t mouse_buttons;
  char text[64];       // text typed this frame
};

struct ShmPrompt {     // one prompt box, written by the worker whose area it is
  char area[16];       // "streamer" / "room" / "game"; empty = unused
  char current[640];   // the prompt now in the box's area (UTF-8, at most 150 characters)
  char status[1024];   // its status line (stream.gd's _status for that box)
  float progress;      // the loading ring: 0-1 while the area loads, -1 free (stream.gd progress())
  GameGenerationPhase generation; // the game prompt's in-flight API or build phase
};

// A one-way ring of events (stream.gd's game.happened and the stream's own inputs): the writer fills e[head % N]
// and then bumps head; the reader keeps its own tail. A reader more than N behind loses the oldest.
struct ShmEvent { char name[16]; char what[240]; };
constexpr int kShmEvents = 64;
struct ShmEvents { uint32_t head; ShmEvent e[kShmEvents]; };

struct ShmChatRow { char who[64]; char colour[8]; char text[640]; uint32_t reading; };
struct ShmScreen {     // the stream's texts, filled by the room worker; the shell only draws them
  ShmChatRow chat[10];
  uint32_t chat_rows;
  char caption[256];   // _caption: the word being said, upper case
  char mode[160];      // _mode under the television
  char prompt_label[720]; // "Streamer prompt: ..."
  uint32_t game_only;  // numpad -: the game alone over the whole window
};

struct ShmHeader {
  uint32_t magic, version;
  uint32_t width, height;   // written by the worker
  uint64_t frame;           // incremented by the worker after each picture
  uint64_t heartbeat;       // GetTickCount64() of the worker's last loop
  uint32_t state;           // WorkerState
  ShmInput input;           // written by the shell
  float window_mouse[2];    // written by the shell: the pointer over the whole window, 0-1
  uint32_t debug;           // written by the shell: the F1 debug overlay is on
  uint32_t building;        // written by the shell: a background build is running (the watchdog only logs dips meanwhile)
  uint32_t focused;         // written by the shell: the window has the keyboard focus
  uint32_t typing;          // written by the shell: a prompt or chat box has the cursor (game.gd _typing)
  uint32_t pad;             // written by the shell: a controller is connected (core/pad.h)
  uint32_t idle_hold;       // written by the shell: the editor is open or a prompt is loading (no idle takeover meanwhile)
  uint32_t mouse_look;      // written by the game worker: the mouse is captured for mouse look (stream.gd mouse_look)
  uint32_t free;            // written by the worker: a free moment (the game loading, on its title/menu or win screen, or paused; the room building no prompt): a held agent build or a changed record goes in now
  uint32_t cmd;             // ShellCommand, one slot
  uint32_t cmd_seq;         // shell bumps it to issue a new command
  uint32_t cmd_done;        // the worker sets it to cmd_seq once that command is handled
  char cmd_text[1024];      // state file path for save; "<area>\n<prompt>" for set-prompt ("ask\non|off": the Ask Claude switch)
  char status[384];         // written by the worker every frame
  ShmPrompt prompts[2];     // written by the worker every frame
  char screen_status[1024]; // the stream's one status line (_status) as this worker last set it
  uint64_t screen_status_at; // when: the shell shows the latest of the two workers'
  char audio[16];           // the SDL audio driver the worker's sound opened ("" = none yet)
  float frame_ms[256];      // the worker's frame times, frame_ms[frame % 256] (the self-test's 60 fps check)
  float frame_cpu_ms[256];  // the render thread's CPU time in each of those frames (-1 unknown)
  ShmEvents to_shell;       // written by the worker
  ShmEvents from_shell;     // written by the shell (input, and the other worker's events copied over)
  ShmScreen screen;         // room worker only
};

struct ShmBlock {
  ShmHeader h;
  uint8_t pixels[kShmMaxPixels * 4]; // RGBA, bottom row first (glReadPixels order)
};
