@echo off
setlocal
cd /d "%~dp0..\"
echo This uses your Hugging Face account to download Picture Maker to E:.
echo Review model access at https://huggingface.co/black-forest-labs/flux-3-image-klein-comfy
"work\local-ai\venv\Scripts\hf.exe" auth whoami >nul 2>&1
if errorlevel 1 (
    "work\local-ai\venv\Scripts\hf.exe" auth login
    if errorlevel 1 exit /b 1
)
"work\local-ai\venv\Scripts\python.exe" tools\local_ai\picture_download.py
if errorlevel 1 (
    pause
    exit /b 1
)
"work\local-ai\venv\Scripts\python.exe" -c "import sys; sys.path.insert(0,'tools/local_ai'); from chat import make_image; from PIL import Image; output=make_image('A single blue ceramic mug on a plain gray background, studio lighting.'); image=Image.open(output); image.load(); assert image.size==(640,480); print('Verified Picture Maker output:',output)"
pause
