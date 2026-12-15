@echo off
setlocal
cd /d "%~dp0..\"
if exist "work\local-ai\venv\Scripts\python.exe" (
    "work\local-ai\venv\Scripts\python.exe" "tools\new_model.py" %*
) else (
    python "tools\new_model.py" %*
)
if errorlevel 1 (
    pause
    exit /b 1
)
