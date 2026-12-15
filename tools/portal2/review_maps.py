"""Pair a direct study image with the production Ore capture at each map entry."""

from collections import defaultdict
from html import escape
from os.path import relpath
from pathlib import Path

from campaign import LABELS, ROOT, STUDY, read
from story import table


def main():
    evidence = ROOT / "work/portal2-playthrough"
    study = STUDY / "mechanics"
    destination = evidence / "visual-review"
    destination.mkdir(exist_ok=True)
    groups = defaultdict(list)
    for row in table(study / "map-mechanics.csv"):
        branch = "solo" if row["route"] == "Solo" else "coop"
        groups[branch].append((row["map_id"],row["chapter_or_course"],row["map"],
                               study/row["source_still"],row["visible_in_still"]))
    for row in table(study / "motion-chambers.csv"):
        branch = "motion-coop" if row["branch"] == "coop" else row["branch"]
        groups[branch].append((row["map_id"],LABELS[branch],"Chamber "+row["chamber"],
                               study/row["first_frame"],row["first_observed_state"]))
    html = ['<!doctype html><html lang="en"><meta charset="utf-8">',
            '<meta name="viewport" content="width=device-width,initial-scale=1">',
            '<title>Portal 2 · Ore map comparisons</title><style>',
            'body{font:16px/1.45 system-ui,sans-serif;color:#e7edf0;background:#172027;max-width:1050px;margin:auto;padding:1em}',
            'img{width:100%;max-height:300px;object-fit:contain;background:#0c1115} h2{margin-top:2em} h3{margin-bottom:.25em}',
            'p{margin:.25em 0 .65em}a{color:#9dd9e6}figure{margin:0}section{display:grid;grid-template-columns:1fr 1fr;gap:12px}',
            'figcaption{font-size:.88em;color:#bdccd1}article{margin-bottom:1.5em}nav a{margin-right:1em}</style>',
            '<h1>Portal 2 in Ore</h1><p>Each pair shows a source frame and the corresponding map in a published Ore playthrough. Camera angles and moments can differ. Select an image to see it at full size.</p>',
            '<nav>' + ''.join(f'<a href="#{b}">{escape(label.title())}</a>' for b,label in LABELS.items()) + '</nav>']
    def picture(path, label):
        if not path.is_file():
            raise ValueError(f"Missing comparison image: {path}")
        link = escape(Path(relpath(path.resolve(),destination)).as_posix(),quote=True)
        return f'<figure><a href="{link}"><img loading="lazy" src="{link}" alt="{escape(label)}"></a><figcaption>{escape(label)}</figcaption></figure>'
    for branch,label in LABELS.items():
        rows = groups[branch]
        played = [r["id"] for r in read(evidence/branch/"route.json") if r["passed"] and "__" not in r["id"]]
        if played != [r[0] for r in rows]:
            raise ValueError(f"Source and production map order differ for {branch}")
        html.append(f'<h2 id="{branch}">{escape(label.title())}</h2>')
        for i,(stage,chapter,name,source,note) in enumerate(rows,1):
            frame = evidence/branch/f"entry-{stage}.png"
            if stage == "sp_a1_intro1":
                source = STUDY/"inventory/model-views/originals/Sp_a1_intro10001.jpg"
                frame = evidence/branch/"01-bedroom.png"
                note = "Opening relaxation room."
            html.extend([f'<article><h3>{i}. {escape(name)}</h3><p>{escape(chapter)} · <code>{escape(stage)}</code></p><section>',
                         picture(source,"Source"),picture(frame,"Ore"),"</section>",
                         f'<p>{escape(note)}</p></article>'])
    (destination/"maps.html").write_text("\n".join(html) + "\n</html>\n", encoding="utf-8")


if __name__ == "__main__":
    main()
