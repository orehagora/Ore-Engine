@echo off
setlocal
if not defined ORE_BLENDER set "ORE_BLENDER=blender.exe"
if /I "%~x1"==".blend" (
  start "" "%ORE_BLENDER%" --factory-startup "%~f1" --python "%~dp0..\tools\blender\model_editor.py"
) else if "%~1"=="" (
  start "" "%ORE_BLENDER%" --factory-startup --python "%~dp0..\tools\blender\model_editor.py" -- --empty
) else (
  start "" "%ORE_BLENDER%" --factory-startup --python "%~dp0..\tools\blender\model_editor.py" -- --empty "%~f1"
)
