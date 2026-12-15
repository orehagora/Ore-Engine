"""Select the saved Ore conversation in local model's Windows interface."""
import sys

import uiautomation as ui


def select_chat(window):
    sidebar = window.GroupControl(Name="App sidebar")
    if not sidebar.Exists(1) or sidebar.IsOffscreen:
        expand = window.ButtonControl(Name="Show sidebar")
        if expand.Exists(1):
            expand.GetInvokePattern().Invoke()
    chat = sidebar.ButtonControl(Name="Chat")
    if not chat.Exists(2):
        return False
    chat.GetInvokePattern().Invoke()
    title = sidebar.TextControl(Name="Ore Project")
    if not title.Exists(3):
        return False
    row = title.GetParentControl()
    while row and row.ControlTypeName != "ButtonControl":
        row = row.GetParentControl()
    if row is None:
        return False
    row.GetInvokePattern().Invoke()
    return window.ButtonControl(Name="stream-everything-local").Exists(3)


if __name__ == "__main__":
    sys.exit(0 if select_chat(ui.ControlFromHandle(int(sys.argv[1]))) else 1)
