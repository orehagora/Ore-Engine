@echo off
setlocal
set "ore_bin=%~dp0..\engine\build\bin\RelWithDebInfo"
set "ore_shell=%ore_bin%\OreEngine.exe"
if exist "%ore_bin%\OreEngine.next.exe" (
  rem A shell built while Ore was open can be installed on the next launch.
  python -c "import os; from pathlib import Path; live = Path(os.environ['ore_shell']); pending = live.with_suffix('.next.exe'); pending.replace(live) if not live.exists() or pending.stat().st_mtime_ns > live.stat().st_mtime_ns else None"
  if errorlevel 1 exit /b 1
)
if exist "%ore_shell%" (start "" /d "%ore_bin%" "%ore_shell%") else (echo OreEngine.exe is not built yet: run engine\build.cmd first. & pause)
