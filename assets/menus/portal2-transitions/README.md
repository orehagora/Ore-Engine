# Ore campaign transition art

Regenerate the eight opaque RGB PNG plates from the repository root with `python tools/portal2/loading_plates.py`. The generator uses Pillow, NumPy and trimesh. The menu launch uses the chamber interior from the [archived PC loading view](../../../library/refs/portal_2_clean/images/originals/pc-loading.jpg). The co-op plates project Ore's shipped Atlas and P-body meshes onto a conveyor and render the Atlas parts in front, side and exploded views. The two solo shutter emblems are drawn procedurally.

Each plate is 960 × 540 pixels. Solo native lettering starts at x=443 and is centered vertically around y=270. The modern, historical and launch screens reserve the lower-right margin for runtime progress. The co-op illustrations fill one shared screen until the robots return to play.

| File | Intended state |
| --- | --- |
| `solo-modern.png` | Solo facility map load |
| `solo-historical.png` | Historical facility map load |
| `menu-launch.png` | Launch from the menu |
| `coop-hub.png` | Co-op Hub entry or course selection departure |
| `coop-course-01.png` | Front engineering view |
| `coop-course-02.png` | Side engineering view |
| `coop-course-03.png` | Parts begin to separate |
| `coop-course-04.png` | Exploded view, held until the destination finishes loading |

Present the course plates in numeric order on a single shared screen. The footage illustrates the order of the views and the switch back to split-screen play. Runtime chooses the dwell times according to the available load window.

The documented PC solo lift departure and arrival informed the dark facility variants. The Chapter 6 load informed a separate historical palette. The Xbox 360 co-op captures informed the shared art treatment and the assembly sequence. The menu-launch evidence informed the use of a chamber illustration. [Solo walkthrough ledger](../../../library/refs/portal_2_source/WALKTHROUGHS.md) · [Historical transition, 1:36:15](https://www.youtube.com/watch?v=_ultSvNZCdc&t=5775s) · [Co-op Hub review](../../../library/refs/portal_2_source/coop_review/README.md) · [Co-op chamber transfer, 10:38](https://www.youtube.com/watch?v=ibUFeSYcCGk&t=638s) · [Menu-launch reference](../../../library/refs/portal_2_clean/images/source-views.csv)
