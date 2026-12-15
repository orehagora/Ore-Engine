"""Windows launch options for unattended Ore agents and their console helpers."""
import os
import subprocess


def background_console(creationflags=0):
    if os.name != "nt":
        return {}
    # A hidden console also gives nested PowerShell and cmd processes a console
    # to inherit. Suppressing only the parent's console can leave children visible.
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = subprocess.SW_HIDE
    return {"startupinfo": startup, "creationflags": creationflags | subprocess.CREATE_NEW_CONSOLE}
