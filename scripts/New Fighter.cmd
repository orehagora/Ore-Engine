@echo off
setlocal
cd /d "%~dp0..\"
if exist "work\local-ai\venv\Scripts\python.exe" (
    "work\local-ai\venv\Scripts\python.exe" tools\fighter_splash.py
) else (
    python tools\fighter_splash.py
)
if errorlevel 1 pause
