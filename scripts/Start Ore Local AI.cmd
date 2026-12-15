@echo off
setlocal
cd /d "%~dp0..\"
echo Opening Ore Local AI...
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File "%~dp0..\tools\local_ai\open_chat.ps1"
if errorlevel 1 (
    pause
    exit /b 1
)
set "LMS=%USERPROFILE%\.lmstudio\bin\lms.exe"
"%LMS%" server start --port 1234
if errorlevel 1 goto failed
"%LMS%" ps | findstr /i /c:"ore-local-orchestrator" >nul
if errorlevel 1 (
    "%LMS%" load nvidia_orchestrator-8b --gpu 0.20 --context-length 4096 --parallel 1 --identifier ore-local-orchestrator -y
    if errorlevel 1 goto failed
)
exit /b 0
:failed
pause
exit /b 1
