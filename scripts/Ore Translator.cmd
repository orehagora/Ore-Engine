@echo off
setlocal
cd /d "%~dp0.."
python -X utf8 tools\ore_translator.py
if errorlevel 1 pause
