"""Run the desktop editor, or render a grid-map JSON to a PNG sheet."""

import argparse
import math
import tkinter as tk
from pathlib import Path
from tkinter import filedialog, messagebox, simpledialog, ttk

from PIL import ImageTk

from grid_map_contour import cut_contour, smooth_contour
from grid_map_document import (
    BACKGROUND, COLORS, FULL_CELL, MAX_FLOORS, MUTED, PAPER, TEXT,
    Floor, GridMap, clip_polygon, dimension_cells, plan_bounds, render_elevation,
    render_plan, render_sheet,
)


SAMPLE = Path(__file__).resolve().parents[1] / "library" / "layouts" / "grid_maps" / "switchyard.json"
MAP_FILES = [("Grid map", "*.json"), ("All files", "*.*")]
HINTS = {
    "Paint": "Drag to fill whole squares.",
    "Erase": "Drag to remove squares.",
    "Cut": "Drag across a filled cell. The light preview is the area kept. Shift reverses the cut.",
    "Contour": "Draw a loop around the area to remove. Release to cut across cells with a smoothed edge.",
    "Label": "Click a cell to edit its label. Clear the label to remove it.",
}


class Editor:
    def __init__(self, root, path):
        self.root = root
        self.document = GridMap.load(path) if path else GridMap()
        self.path = Path(path) if path else None
        self.saved = self.snapshot()[0]
        self.active = 0
        self.history = []
        self.redo_stack = []
        self.gesture = None
        self.pending = None
        self.image = None
        self.image_size = (800, 550)

        root.geometry("1280x800")
        root.minsize(850, 640)
        root.configure(background=BACKGROUND)
        root.protocol("WM_DELETE_WINDOW", self.close)
        self.make_style()
        self.make_ui()
        self.refresh()

    def make_style(self):
        style = ttk.Style(self.root)
        style.theme_use("clam")
        self.root.option_add("*Font", "{Segoe UI} 10")
        style.configure(".", background=PAPER, foreground=TEXT, bordercolor="#354b5a",
                        lightcolor=PAPER, darkcolor=PAPER, troughcolor=BACKGROUND,
                        fieldbackground=BACKGROUND, insertcolor=TEXT)
        style.configure("TButton", background="#253946", padding=(9, 6), relief="flat")
        style.map("TButton", background=[("active", "#355364")], foreground=[("disabled", MUTED)])
        style.configure("Accent.TButton", background=COLORS[0], foreground=BACKGROUND)
        style.map("Accent.TButton", background=[("active", "#97e6da")])
        style.configure("TRadiobutton", indicatorcolor=BACKGROUND, padding=(4, 5))
        style.map("TRadiobutton", indicatorcolor=[("selected", COLORS[0])])
        style.configure("TEntry", padding=4)
        style.map("TEntry", foreground=[("disabled", MUTED)])
        style.configure("Title.TLabel", font=("Segoe UI Semibold", 22))
        style.configure("Heading.TLabel", font=("Segoe UI Semibold", 11))
        style.configure("Muted.TLabel", foreground=MUTED)

    def make_ui(self):
        self.title = tk.StringVar()
        self.width = tk.StringVar()
        self.depth = tk.StringVar()
        self.cell = tk.StringVar()
        self.floor_name = tk.StringVar()
        self.gap = tk.StringVar()
        self.floor_height = tk.StringVar()
        self.summary = tk.StringVar()
        self.hint = tk.StringVar()
        self.mode = tk.StringVar(value="Paint")
        self.view = tk.StringVar(value="Top")
        self.zoom = tk.StringVar(value="100%")

        header = ttk.Frame(self.root, padding=(18, 11))
        header.pack(fill="x", padx=12, pady=(12, 8))
        ttk.Label(header, text="Grid Map Editor", style="Title.TLabel").pack(side="left")
        for label, command in reversed((
            ("New", self.new), ("Open…", self.open_map), ("Sample", self.open_sample),
            ("Save…", self.save), ("Export PNG…", self.export),
        )):
            ttk.Button(header, text=label, command=command,
                       style="Accent.TButton" if label.startswith("Export") else "TButton").pack(
                           side="right", padx=(5, 0))

        body = ttk.Frame(self.root, style="TFrame")
        body.pack(fill="both", expand=True, padx=12, pady=(0, 12))
        sidebar = ttk.Frame(body, padding=(14, 10))
        sidebar.pack(side="left", fill="y")
        sidebar.columnconfigure(1, weight=1)
        ttk.Label(sidebar, text="Map dimensions", style="Heading.TLabel").grid(
            row=0, columnspan=2, sticky="w", pady=(0, 5))
        self.entry(sidebar, 1, "Name", self.title)
        self.entry(sidebar, 2, "Width (m)", self.width)
        self.entry(sidebar, 3, "Depth (m)", self.depth)
        self.entry(sidebar, 4, "Square size (m)", self.cell)
        ttk.Button(sidebar, text="Apply dimensions", command=self.resize_map).grid(
            row=5, columnspan=2, sticky="ew", pady=(6, 4))
        ttk.Label(sidebar, textvariable=self.summary, style="Muted.TLabel").grid(
            row=6, columnspan=2, sticky="w")
        ttk.Separator(sidebar).grid(row=7, columnspan=2, sticky="ew", pady=12)
        ttk.Label(sidebar, text="Floors", style="Heading.TLabel").grid(row=8, columnspan=2, sticky="w")

        floor_list = ttk.Frame(sidebar)
        floor_list.grid(row=9, columnspan=2, sticky="ew", pady=(6, 4))
        self.floor_list = tk.Listbox(floor_list, height=4, width=25, borderwidth=0,
                                     highlightthickness=1, highlightbackground="#354b5a",
                                     background=BACKGROUND, foreground=TEXT, selectbackground="#2a575e",
                                     selectforeground=TEXT, exportselection=False)
        self.floor_list.pack(side="left", fill="both", expand=True)
        scrollbar = ttk.Scrollbar(floor_list, orient="vertical", command=self.floor_list.yview)
        scrollbar.pack(side="right", fill="y")
        self.floor_list.configure(yscrollcommand=scrollbar.set)
        self.floor_list.bind("<<ListboxSelect>>", self.select_floor)

        ttk.Button(sidebar, text="Add floor…", command=self.add_floor).grid(row=10, column=0, sticky="ew")
        self.remove_button = ttk.Button(sidebar, text="Remove…", command=self.remove_floor)
        self.remove_button.grid(row=10, column=1, sticky="ew", padx=(5, 0))
        self.entry(sidebar, 11, "Floor name", self.floor_name)
        self.gap_entry = self.entry(sidebar, 12, "Gap below (m)", self.gap)
        ttk.Label(sidebar, textvariable=self.floor_height, style="Muted.TLabel").grid(
            row=13, columnspan=2, sticky="w")
        ttk.Button(sidebar, text="Apply floor", command=self.edit_floor).grid(
            row=14, columnspan=2, sticky="ew", pady=(5, 0))

        work = ttk.Frame(body, padding=(8, 0, 8, 8))
        work.pack(side="left", fill="both", expand=True)
        toolbar = ttk.Frame(work)
        toolbar.pack(fill="x", pady=(3, 6))
        for name in ("Top", "Front", "Side"):
            ttk.Radiobutton(toolbar, text=name, variable=self.view, value=name,
                            command=self.change_view).pack(side="left")
        ttk.Separator(toolbar, orient="vertical").pack(side="left", fill="y", padx=7)
        self.zoom_box = ttk.Combobox(toolbar, textvariable=self.zoom, width=6, state="readonly",
                                     values=("100%", "150%", "200%", "300%", "400%"))
        self.zoom_box.pack(side="left")
        self.zoom_box.bind("<<ComboboxSelected>>", self.change_view)
        self.redo_button = ttk.Button(toolbar, text="Redo", command=self.redo)
        self.redo_button.pack(side="right", padx=(5, 0))
        self.undo_button = ttk.Button(toolbar, text="Undo", command=self.undo)
        self.undo_button.pack(side="right")

        tools = ttk.Frame(work)
        tools.pack(fill="x", pady=(0, 5))
        self.mode_buttons = []
        for name in HINTS:
            button = ttk.Radiobutton(tools, text=name, variable=self.mode, value=name, command=self.update_hint)
            button.pack(side="left")
            self.mode_buttons.append(button)
        ttk.Label(work, textvariable=self.hint, style="Muted.TLabel", wraplength=550).pack(
            side="bottom", fill="x", pady=(6, 0))

        surface = ttk.Frame(work)
        surface.pack(fill="both", expand=True)
        surface.columnconfigure(0, weight=1)
        surface.rowconfigure(0, weight=1)
        self.canvas = tk.Canvas(surface, highlightthickness=0, background=PAPER)
        self.canvas.grid(row=0, column=0, sticky="nsew")
        horizontal = ttk.Scrollbar(surface, orient="horizontal", command=self.canvas.xview)
        horizontal.grid(row=1, column=0, sticky="ew")
        vertical = ttk.Scrollbar(surface, orient="vertical", command=self.canvas.yview)
        vertical.grid(row=0, column=1, sticky="ns")
        self.canvas.configure(xscrollcommand=horizontal.set, yscrollcommand=vertical.set)
        self.image_item = self.canvas.create_image(0, 0, anchor="nw")
        self.canvas.bind("<Configure>", lambda event: self.schedule_draw())
        self.canvas.bind("<ButtonPress-1>", self.start_gesture)
        self.canvas.bind("<B1-Motion>", self.drag_gesture)
        self.canvas.bind("<ButtonRelease-1>", self.end_gesture)
        self.canvas.bind("<ButtonPress-2>", lambda event: self.canvas.scan_mark(event.x, event.y))
        self.canvas.bind("<B2-Motion>", lambda event: self.canvas.scan_dragto(event.x, event.y, gain=1))
        for shortcut, command in (("<Control-s>", self.save), ("<Control-o>", self.open_map),
                                  ("<Control-z>", self.undo), ("<Control-y>", self.redo)):
            self.root.bind(shortcut, lambda event, action=command: self.shortcut(action, event))

    def entry(self, parent, row, label, variable):
        ttk.Label(parent, text=label).grid(row=row, column=0, sticky="w", pady=2)
        entry = ttk.Entry(parent, textvariable=variable, width=15)
        entry.grid(row=row, column=1, sticky="ew", padx=(8, 0), pady=2)
        return entry

    def shortcut(self, action, event):
        if action not in (self.undo, self.redo) or not isinstance(event.widget, ttk.Entry):
            action()
            return "break"

    def snapshot(self):
        doc = self.document
        copy = GridMap(doc.title, doc.columns, doc.rows, doc.cell, [
            Floor(floor.name, floor.gap, floor.cells.copy(), floor.labels.copy()) for floor in doc.floors
        ])
        return copy, getattr(self, "active", 0)

    def record(self, before):
        if before[0] == self.document:
            return
        self.history.append(before)
        del self.history[:-24]
        self.redo_stack.clear()
        self.update_history()

    def update_history(self):
        self.undo_button.state(["!disabled" if self.history else "disabled"])
        self.redo_button.state(["!disabled" if self.redo_stack else "disabled"])
        suffix = " *" if self.document != self.saved else ""
        self.root.title(f"{self.document.title}{suffix} | Grid Map Editor")

    def undo(self):
        if self.history and not self.gesture:
            self.redo_stack.append(self.snapshot())
            self.document, self.active = self.history.pop()
            self.refresh()

    def redo(self):
        if self.redo_stack and not self.gesture:
            self.history.append(self.snapshot())
            self.document, self.active = self.redo_stack.pop()
            self.refresh()

    def refresh(self):
        doc = self.document
        self.title.set(doc.title)
        self.width.set(f"{doc.columns * doc.cell:.12g}")
        self.depth.set(f"{doc.rows * doc.cell:.12g}")
        self.cell.set(f"{doc.cell:.12g}")
        self.summary.set(f"{doc.columns} × {doc.rows} cells")
        self.refresh_floors()
        self.update_history()
        self.update_hint()
        self.schedule_draw()

    def refresh_floors(self):
        levels = list(self.document.levels())
        self.floor_list.delete(0, "end")
        for elevation, floor in levels:
            self.floor_list.insert("end", f"{floor.name}  ·  {elevation:g} m")
        self.floor_list.selection_set(self.active)
        self.floor_list.see(self.active)
        self.refresh_floor_entry()

    def refresh_floor_entry(self):
        elevation, floor = list(self.document.levels())[self.active]
        self.floor_name.set(floor.name)
        self.gap.set(f"{floor.gap:.12g}")
        self.floor_height.set(f"Elevation {elevation:g} m")
        self.gap_entry.state(["!disabled" if self.active else "disabled"])
        self.remove_button.state(["!disabled" if self.active else "disabled"])

    def select_floor(self, _event):
        selection = self.floor_list.curselection()
        if selection and not self.gesture:
            self.active = selection[0]
            self.refresh_floor_entry()
            self.schedule_draw()

    def resize_map(self):
        try:
            cell = float(self.cell.get())
            columns, rows = dimension_cells(float(self.width.get()), float(self.depth.get()), cell)
        except (ValueError, OverflowError) as error:
            self.error("Grid dimensions", error)
            return
        doc = self.document
        cropping = any(x >= columns or z >= rows for floor in doc.floors
                       for x, z in (floor.cells.keys() | floor.labels.keys()))
        if cropping and not messagebox.askyesno("Crop grid?", "Remove cells and labels outside the new bounds?",
                                                 parent=self.root):
            return
        before = self.snapshot()
        doc.title = self.title.get().strip()[:80] or "Untitled map"
        doc.columns, doc.rows, doc.cell = columns, rows, cell
        if cropping:
            for floor in doc.floors:
                floor.cells = {pos: shape for pos, shape in floor.cells.items()
                               if pos[0] < columns and pos[1] < rows}
                floor.labels = {pos: label for pos, label in floor.labels.items()
                                if pos[0] < columns and pos[1] < rows}
        self.record(before)
        self.refresh()

    def add_floor(self):
        if len(self.document.floors) >= MAX_FLOORS:
            self.error("Add floor", f"The map supports up to {MAX_FLOORS} floors.")
            return
        gap = simpledialog.askfloat("Add floor", "Distance above the highest floor (m)",
                                    parent=self.root, initialvalue=3, minvalue=0.001, maxvalue=10_000)
        if gap is None:
            return
        before = self.snapshot()
        self.active = len(self.document.floors)
        self.document.floors.append(Floor(f"Floor {self.active + 1}", gap))
        self.view.set("Top")
        self.change_view()
        self.record(before)
        self.refresh()

    def edit_floor(self):
        try:
            gap = float(self.gap.get()) if self.active else 0
            if self.active and not 0.001 <= gap <= 10_000:
                raise ValueError("Use a gap between 0.001 and 10,000 m.")
        except ValueError as error:
            self.error("Floor spacing", error)
            return
        before = self.snapshot()
        floor = self.document.floors[self.active]
        floor.name = self.floor_name.get().strip()[:40] or f"Floor {self.active + 1}"
        floor.gap = gap
        self.record(before)
        self.refresh_floors()
        self.schedule_draw()

    def remove_floor(self):
        if not self.active:
            return
        if not messagebox.askyesno("Remove floor?", "Remove this floor and its layout?", parent=self.root):
            return
        before = self.snapshot()
        del self.document.floors[self.active]
        self.active -= 1
        self.record(before)
        self.refresh()

    def update_hint(self):
        top = self.view.get() == "Top"
        self.hint.set(HINTS[self.mode.get()] if top else "Projected floor footprints at their saved elevations.")
        for button in self.mode_buttons:
            button.state(["!disabled" if top else "disabled"])
        self.zoom_box.configure(state="readonly" if top else "disabled")

    def change_view(self, _event=None):
        self.canvas.xview_moveto(0)
        self.canvas.yview_moveto(0)
        self.update_hint()
        self.schedule_draw()

    def schedule_draw(self):
        if self.pending is None:
            self.pending = self.root.after(16, self.draw)

    def draw(self):
        self.pending = None
        view = self.view.get()
        zoom = int(self.zoom.get()[:-1]) / 100 if view == "Top" else 1
        self.image_size = (max(300, round(self.canvas.winfo_width() * zoom)),
                           max(240, round(self.canvas.winfo_height() * zoom)))
        if view == "Top":
            guide = None
            contour = None
            if self.gesture and self.gesture["mode"] == "Cut":
                x, z = self.gesture["start"]
                guide = x, z, self.gesture["end"], self.gesture["preview"]
            if self.gesture and self.gesture["mode"] == "Contour":
                contour = self.gesture["preview"]
            picture = render_plan(self.document, self.active, self.image_size, guide, contour)
        else:
            picture = render_elevation(self.document, 0 if view == "Front" else 1, self.image_size, self.active)
        self.image = ImageTk.PhotoImage(picture)
        self.canvas.itemconfigure(self.image_item, image=self.image)
        self.canvas.configure(scrollregion=(0, 0, *self.image_size))

    def grid_point(self, event):
        origin_x, origin_z, cell = plan_bounds(self.image_size, self.document)
        return ((self.canvas.canvasx(event.x) - origin_x) / cell,
                (self.canvas.canvasy(event.y) - origin_z) / cell)

    def start_gesture(self, event):
        if self.view.get() != "Top":
            return
        mode = self.mode.get()
        x, z = self.grid_point(event)
        if mode != "Contour" and not (0 <= x < self.document.columns and 0 <= z < self.document.rows):
            return
        key = math.floor(x), math.floor(z)
        floor = self.document.floors[self.active]
        if mode == "Label":
            self.edit_label(floor, key)
            return
        if mode == "Cut" and key not in floor.cells:
            self.hint.set("Paint a square before cutting it.")
            return
        self.update_hint()
        self.gesture = {"mode": mode, "start": (x, z), "last": (x, z), "end": None,
                        "preview": (), "before": self.snapshot(), "points": [(x, z)], "step": 0.12}
        self.drag_gesture(event)

    def drag_gesture(self, event):
        gesture = self.gesture
        if gesture is None:
            return
        x, z = self.grid_point(event)
        doc = self.document
        cells = doc.floors[self.active].cells
        if gesture["mode"] == "Cut":
            start_x, start_z = gesture["start"]
            key = math.floor(start_x), math.floor(start_z)
            if math.hypot(x - start_x, z - start_z) >= 0.08:
                # Preview and commit the same half-plane. Shift retains the opposite side.
                gesture["end"] = x, z
                a, b = (start_x - key[0], start_z - key[1]), (x - key[0], z - key[1])
                parts = (clip_polygon(part, a, b, keep_left=bool(event.state & 1)) for part in cells[key])
                gesture["preview"] = tuple(part for part in parts if part)
            else:
                gesture["end"] = None
        elif gesture["mode"] == "Contour":
            x = min(max(x, -2), doc.columns + 2)
            z = min(max(z, -2), doc.rows + 2)
            points = gesture["points"]
            if math.dist(points[-1], (x, z)) >= gesture["step"]:
                if len(points) >= 128:
                    points[:] = points[::2]
                    gesture["step"] *= 2
                points.append((x, z))
            # Closing the stroke twice at the same point would create a degenerate edge.
            loop = points[:-1] if len(points) > 3 and math.dist(points[0], points[-1]) < gesture["step"] else points
            gesture["preview"] = smooth_contour(loop)
        else:
            x = min(max(x, -1), doc.columns + 1)
            z = min(max(z, -1), doc.rows + 1)
            last_x, last_z = gesture["last"]
            dx, dz = x - last_x, z - last_z
            steps = max(1, math.ceil(max(abs(dx), abs(dz)) * 4))
            for step in range(steps + 1):
                cx = math.floor(last_x + dx * step / steps)
                cz = math.floor(last_z + dz * step / steps)
                if 0 <= cx < doc.columns and 0 <= cz < doc.rows:
                    if gesture["mode"] == "Paint":
                        cells[cx, cz] = FULL_CELL
                    else:
                        cells.pop((cx, cz), None)
            gesture["last"] = x, z
        self.schedule_draw()

    def end_gesture(self, event):
        gesture = self.gesture
        if gesture is None:
            return
        self.drag_gesture(event)
        if gesture["mode"] == "Cut" and gesture["end"] is not None:
            key = tuple(map(math.floor, gesture["start"]))
            cells = self.document.floors[self.active].cells
            if gesture["preview"]:
                cells[key] = gesture["preview"]
            else:
                self.hint.set("The cut would remove the whole cell. Use Erase to remove it.")
        if gesture["mode"] == "Contour":
            doc = self.document
            try:
                cut_contour(doc.floors[self.active].cells, gesture["preview"], doc.columns, doc.rows)
            except ValueError as error:
                self.hint.set(str(error))
        self.gesture = None
        self.record(gesture["before"])
        self.schedule_draw()

    def edit_label(self, floor, key):
        label = simpledialog.askstring("Cell label", "Label text", parent=self.root,
                                       initialvalue=floor.labels.get(key, ""))
        if label is None:
            return
        before = self.snapshot()
        if label.strip():
            floor.labels[key] = label.strip()[:40]
        else:
            floor.labels.pop(key, None)
        self.record(before)
        self.schedule_draw()

    def error(self, title, error):
        messagebox.showerror(title, str(error), parent=self.root)

    def can_replace(self):
        if self.document == self.saved:
            return True
        decision = messagebox.askyesnocancel("Save changes?", "Save changes to the current map?",
                                              parent=self.root)
        return decision is False or (decision is True and self.save())

    def close(self):
        if self.can_replace():
            self.root.destroy()

    def replace(self, document, path=None):
        self.document, self.path, self.active = document, path, 0
        self.saved = self.snapshot()[0]
        self.history.clear()
        self.redo_stack.clear()
        self.zoom.set("100%")
        self.view.set("Top")
        self.change_view()
        self.refresh()

    def new(self):
        if self.can_replace():
            self.replace(GridMap())

    def open_map(self):
        path = filedialog.askopenfilename(parent=self.root, filetypes=MAP_FILES)
        if path:
            self.load(Path(path))

    def open_sample(self):
        self.load(SAMPLE, as_sample=True)

    def load(self, path, as_sample=False):
        try:
            document = GridMap.load(path)
        except (OSError, ValueError) as error:
            self.error("Open map", error)
            return
        if self.can_replace():
            self.replace(document, None if as_sample else path)

    def save(self):
        path = self.path
        if path is None:
            name = filedialog.asksaveasfilename(parent=self.root, defaultextension=".json", filetypes=MAP_FILES)
            if not name:
                return False
            path = Path(name)
        try:
            self.document.save(path)
        except OSError as error:
            self.error("Save map", error)
            return False
        self.path = path
        self.saved = self.snapshot()[0]
        self.update_history()
        return True

    def export(self):
        name = filedialog.asksaveasfilename(parent=self.root, defaultextension=".png",
                                            filetypes=[("PNG image", "*.png")])
        if not name:
            return
        try:
            render_sheet(self.document).save(name)
        except OSError as error:
            self.error("Export PNG", error)
            return
        self.hint.set(f"Exported {Path(name).name}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("document", nargs="?", type=Path, help="Grid-map JSON file to open")
    parser.add_argument("--render", type=Path, metavar="PNG", help="Export the document without opening the editor")
    args = parser.parse_args()
    try:
        if args.render:
            if not args.document:
                parser.error("--render requires a grid-map JSON file")
            render_sheet(GridMap.load(args.document)).save(args.render)
        else:
            root = tk.Tk()
            Editor(root, args.document)
            root.mainloop()
    except (OSError, ValueError) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
