"""Create a local side-by-side gallery of saved splash and static sheet pairs."""
from html import escape
from pathlib import Path
import json
import os

root = Path(__file__).resolve().parents[1]
out = root / "work/fighter-sheets"
art = root / "assets/games/smash_bros_ultimate/roster_portraits"
sources = json.loads((art / "sources.json").read_text(encoding="utf8"))
cards = []
count = 0
for item in sources:
    key, name = item["id"], escape(item["name"])
    record = out / (key + ".json")
    ref = Path(os.path.relpath(root / item["splash"], out)).as_posix()
    job = json.loads(record.read_text(encoding="utf8")) if record.exists() else {}
    panel = '<p>Sheet pending</p>'
    if "sheet" in job and (root / job["sheet"]).is_file():
        count += 1
        sheet = (root / job["sheet"]).relative_to(out).as_posix()
        panel = f'<a href="{sheet}"><img loading="lazy" alt="{name} full body" src="{sheet}"></a>'
    cards.append(f'''<article id="{key}"><h2>{name} <small>{key}</small></h2>
    <div><a href="{ref}"><img loading="lazy" alt="{name} splash" src="{ref}"></a>{panel}</div>
    <footer>Roster splash &nbsp; / &nbsp; Picture Maker reference sheet
    {' &nbsp; · &nbsp; <a href="'+key+'.json">Workflow</a>' if job else ''}</footer></article>''')
page = '''<!doctype html><html lang="en"><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Ore • Fighter reference sheets</title>
<style>
body{max-width:1280px;margin:0 auto;padding:2vw 4vw;background:#10121a;color:#f6f6fb;font:16px system-ui}
header{position:sticky;top:0;background:#10121af7;padding:14px 0;display:flex;align-items:center;gap:16px;flex-wrap:wrap;border-bottom:1px solid #414558}
h1{font-size:22px;margin:0}h2{font-size:24px}small,footer,span{color:#abb4cb;font-weight:400;font-size:14px}
input{background:#252938;color:white;border:1px solid #515970;border-radius:8px;padding:10px;font:inherit;margin-left:auto}
article{padding:12px 0 28px;border-bottom:1px solid #34394d;scroll-margin-top:80px}
div{display:grid;grid-template-columns:1fr 1.75fr;gap:1.2vw;align-items:center}
img{display:block;width:100%;border-radius:6px}footer{margin-top:12px}a{color:#90bcff}
@media(max-width:680px){div{grid-template-columns:1fr}input{margin:0;width:100%}}
</style><header><h1>Ore / Fighter references</h1><span>COUNT static sheets</span>
<input aria-label="Find fighter" placeholder="Find fighter" type="search"></header>
<main>'''.replace("COUNT",f"{count} of {len(sources)}") + ''.join(cards) + '''</main>
<script>document.querySelector("input").oninput=e=>document.querySelectorAll("article").forEach(a=>a.hidden=!a.querySelector("h2").textContent.toLowerCase().includes(e.target.value.toLowerCase().trim()))</script></html>'''
(out / "index.html").write_text(page,encoding="utf8")
print(count,len(sources))
