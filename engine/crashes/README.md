# Crash reports

- `open/` new reports, one file per crash: `<section>_<yyyymmdd_hhmmss>.txt` (`_2`, `_3` ... if two land in the same second). Section is `game`, `room` or `shell`.
- `fixed/` a report moves here once the code that caused it is fixed.
- `selftest/` reports made on purpose by `OreEngine.exe --selftest`.

A worker crash report is plain text:

```
section: game
build: 3
kind: exception            (or abort / pure virtual call / invalid parameter)
exception_code: 0xC0000005
address: 00007FF6...

call stack:
  #00 00007ff6... debug_crash_now+0x1c  E:\...\engine\core\worker.cpp:14
  ...

last log lines:
(the worker's last 200 log lines)
```

A hang is written by the shell when a worker's heartbeat is older than 2 seconds; it has `kind: hang` and the worker's last status string instead of a call stack.
