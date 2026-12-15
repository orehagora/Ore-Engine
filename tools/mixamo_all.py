"""Downloads every Mixamo animation (FBX, without skin, 30 fps) into assets/anims/mixamo_fbx_all/<clip>.fbx.
    py -3.13 tools/mixamo_all.py            # all of them; resumes, skips files already there
    py -3.13 tools/mixamo_all.py --limit 3  # a few, to test
    py -3.13 tools/mixamo_all.py --probe    # only list what the login sees
Opens a plain Chrome window with its own saved profile ($MIXAMO_MCP_DIR/chrome_profile); if it is
not logged in, the owner logs in there once and the run goes on by itself.
Then: blender -b --factory-startup --python tools/blender/mixamo_to_clip.py -- all
which makes assets/anims/mixamo/<clip>.json; any actor plays it with Actor::play("<clip>") (loaded on first play).
Names: Mixamo's name in lower snake case; a repeated name gets _2, _3 ... (kept stable in mixamo/index.json)."""
import io, json, os, re, subprocess, sys, time, urllib.request, zipfile
from playwright.sync_api import sync_playwright
from local_paths import local_path

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
PROFILE = os.path.join(local_path("MIXAMO_MCP_DIR", "mixamo-mcp"), "chrome_profile")  # a Chrome of its own: the main Chrome profile cannot be attached to
CHROME = r"C:\Program Files\Google\Chrome\Application\chrome.exe"
FBX = os.path.join(ROOT, "assets", "anims", "mixamo_fbx_all")
INDEX = os.path.join(ROOT, "assets", "anims", "mixamo", "index.json")
API = "https://www.mixamo.com/api/v1"
# Runs in the page: same origin, the page's own token. Returns parsed JSON or {"_error": ...}.
CALL = """async ([method, url, body]) => {
  const r = await fetch(url, {method, headers: {Accept: 'application/json', 'Content-Type': 'application/json',
    Authorization: 'Bearer ' + localStorage.access_token, 'X-Api-Key': 'mixamo2'}, body: body ? JSON.stringify(body) : undefined});
  const t = await r.text();
  try { const j = JSON.parse(t); return r.ok ? j : {_error: r.status, ...j}; } catch (e) { return {_error: r.status, text: t.slice(0, 300)}; }
}"""


def slug(s):
    return re.sub(r"[^a-z0-9]+", "_", s.lower()).strip("_") or "clip"


def save(index):  # write then swap: a reader (or a crash) never sees half a file
    for _ in range(5):
        try:
            json.dump(index, open(INDEX + ".tmp", "w"), indent=0)
            return os.replace(INDEX + ".tmp", INDEX)
        except OSError:
            time.sleep(1)


def logged_in(page):
    try:  # the login hops through adobe.com; a page mid-navigation just means "not yet"
        return "mixamo.com" in page.url and page.evaluate("() => !!localStorage.access_token")
    except Exception:
        return False


def main():
    args = sys.argv[1:]
    limit = int(args[args.index("--limit") + 1]) if "--limit" in args else 10 ** 9
    os.makedirs(FBX, exist_ok=True), os.makedirs(os.path.dirname(INDEX), exist_ok=True)
    index = json.load(open(INDEX)) if os.path.exists(INDEX) else {}  # mixamo id -> {clip, name, description, type}
    with sync_playwright() as pw:
        # Adobe refuses logins in a browser Playwright launches ("browser not secure"), so start plain Chrome and attach.
        chrome = subprocess.Popen([CHROME, "--remote-debugging-port=9333", "--user-data-dir=" + PROFILE, "--no-first-run",
                                   "https://www.mixamo.com/#/?page=1&type=Motion%2CMotionPack"])
        for _ in range(30):
            try:
                ctx = pw.chromium.connect_over_cdp("http://127.0.0.1:9333").contexts[0]
                break
            except Exception:
                time.sleep(1)
        print("waiting for a Mixamo login in the browser window", flush=True)
        while not (page := next((p for p in ctx.pages if logged_in(p)), None)):
            time.sleep(2)
        def call(m, u, b=None):  # Mixamo answers 429 "Too many requests" when pushed: wait it out, then go on
            for wait in (30, 60, 120, 240, 480):
                r = page.evaluate(CALL, [m, u, b])
                if r.get("_error") != 429:
                    return r
                print("rate limited, waiting", wait, "s", flush=True)
                time.sleep(wait)
            return r
        char = call("GET", API + "/characters/primary")
        char_id = char.get("primary_character_id") or char.get("id")
        if not char_id:
            sys.exit("no primary character: " + json.dumps(char)[:300])
        print("character", char_id, char.get("name", ""), flush=True)

        products, p, pages = [], 1, 1
        while p <= pages:
            r = call("GET", f"{API}/products?page={p}&limit=96&order=&type=Motion%2CMotionPack&query=")
            if "_error" in r:
                sys.exit(f"product list page {p}: {r}")
            products += r["results"]
            pages = r["pagination"]["num_pages"]
            p += 1
        print(len(products), "animations and packs", flush=True)
        if "--probe" in args:
            print(json.dumps(products[:3], indent=1)[:2000])
            return

        taken = {v["clip"] for v in index.values()}
        done = 0
        for prod in products:
            if done >= limit:
                break
            pid = prod["id"]
            if pid not in index:
                base, n = slug(prod["name"]), 1
                clip = base
                while clip in taken:
                    n += 1
                    clip = f"{base}_{n}"
                taken.add(clip)
                index[pid] = {"clip": clip, "name": prod["name"], "description": prod.get("description", ""), "type": prod["type"]}
            clip = index[pid]["clip"]
            if os.path.exists(os.path.join(FBX, clip + ".fbx")) or os.path.exists(os.path.join(FBX, clip)):
                continue
            try:
                export(call, char_id, prod, clip)
                done += 1
            except Exception as e:  # one bad clip must not stop a run of thousands
                print("FAILED", clip, e, flush=True)
                if "has been closed" in str(e):  # the Chrome window is gone: every next clip would fail too
                    save(index)
                    sys.exit("the Chrome window was closed; run again to resume")
            save(index)
        save(index)
        chrome.terminate()
    print("done:", done, "downloaded this run")


def export(call, char_id, prod, clip):
    det = call("GET", f"{API}/products/{prod['id']}?similar=0&character_id={char_id}")
    if "_error" in det:
        raise RuntimeError(det)
    motions = [det["details"]] if det["type"] == "Motion" else det["details"]["motions"]
    hashes = [{**m["gms_hash"], "params": ",".join(str(v[1]) for v in m["gms_hash"]["params"])} for m in motions]
    r = call("POST", API + "/animations/export", {"character_id": char_id, "gms_hash": hashes, "product_name": prod["name"],
             "type": det["type"], "preferences": {"format": "fbx7", "skin": "false", "fps": "30", "reducekf": "0"}})
    if "_error" in r:
        raise RuntimeError(r)
    for _ in range(180):
        m = call("GET", f"{API}/characters/{char_id}/monitor")
        if m.get("status") == "completed":
            data = urllib.request.urlopen(m["job_result"], timeout=120).read()
            break
        if m.get("status") not in ("processing", None):
            raise RuntimeError(m)
        time.sleep(1)
    else:
        raise RuntimeError("export timed out")
    if data[:2] == b"PK":  # a motion pack: a zip of FBX files -> <clip>/<name>.fbx
        os.makedirs(os.path.join(FBX, clip), exist_ok=True)
        for n in zipfile.ZipFile(io.BytesIO(data)).namelist():
            if n.lower().endswith(".fbx"):
                open(os.path.join(FBX, clip, slug(os.path.splitext(os.path.basename(n))[0]) + ".fbx"), "wb").write(
                    zipfile.ZipFile(io.BytesIO(data)).read(n))
    else:
        open(os.path.join(FBX, clip + ".fbx"), "wb").write(data)
    print("saved", clip, len(data), "bytes", flush=True)


if __name__ == "__main__":
    main()
