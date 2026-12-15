@echo off
setlocal
cd /d "%~dp0..\work\local-ai\ComfyUI"
curl.exe -fsS --max-time 2 http://127.0.0.1:8188/system_stats >nul 2>&1
if not errorlevel 1 (
    start "" "http://127.0.0.1:8188"
    exit /b 0
)
set "HF_HUB_CACHE=%~dp0..\work\local-ai\cache\hub"
set "TORCH_HOME=%~dp0..\work\local-ai\cache\torch"
"..\venv\Scripts\python.exe" main.py --listen 127.0.0.1 --port 8188 --auto-launch --offline --lowvram --output-directory "%~dp0..\work\local-ai\outputs"
if errorlevel 1 pause
