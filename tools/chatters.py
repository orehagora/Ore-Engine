"""Who chats on Twitch: save the chat, learn nicknames, and hand a named viewer's profile picture to a streamer prompt.

  python tools/chatters.py watch <channel>      save the chat, signed out (Ore starts this itself when its chat connects)
  python tools/chatters.py guide "<prompt>"     print the profile picture a streamer prompt should be guided by
  python tools/chatters.py nick <login> <name>  link a nickname by hand
  python tools/chatters.py test                 self-check, no network
"""
import json
import os
import re
import socket
import ssl
import sys
import tempfile
import time
import urllib.request
from pathlib import Path

HOME = Path(__file__).resolve().parents[1] / "library/chatters"
BOTS = {"streamelements", "nightbot", "moobot", "fossabot", "streamlabs", "soundalerts"}
SCAN_EVERY = 600  # seconds between nickname scans, and only when someone new has chatted
LINKED = 3        # times a nickname must be heard before a prompt may use it
MANUAL = 99       # a hand-linked nickname; scans keep it
# Everyday words that happen to start a username ("the" for thegamer99) are never nicknames.
COMMON = set("""the and you for are but not all can was one our out get has him his her how man new now old see two
way who boy did its let put say she too use that with have this will your from they know want been good much some time
very when come here just like long make many over such take than them well were what yeah nice love game play stream
chat best cool mean real then maybe lets going hello please thanks call""".split())
SELF = re.compile(r"\b(?:call me|my name is|my name's|i go by|aka)\s+@?(\w{2,25})")
LINE = re.compile(r"^(?:@(\S+) )?:(\w+)!\S+ PRIVMSG #\w+ :(.*)$")
PICTURE = re.compile(r'property="og:image" content="(https://static-cdn\.jtvnw\.net/jtv_user_pictures/[^"]+\.(?:png|jpe?g))"')
GUIDE_TEXT = ("The attached picture is this viewer's profile picture: base the streamer on it. If it shows a person or a "
              "character, keep their look as an original design. If it shows anything else (a logo, an object, an animal, "
              "text, a pattern or a scene), invent a human-like character who embodies it, with its colours, shapes and "
              "theme as their hair, clothes and accessories. The result is always one seated character, never the "
              "picture itself.")


def load(home):
    try:
        return json.loads((home / "chatters.json").read_text(encoding="utf-8"))
    except FileNotFoundError:
        return {"new": False, "people": {}}


def save(home, store):
    with tempfile.NamedTemporaryFile("w", encoding="utf-8", dir=home, delete=False) as out:
        json.dump(store, out, ensure_ascii=False, indent="\t")
    os.replace(out.name, home / "chatters.json")


def parse(line):
    found = LINE.match(line)
    if not found:
        return None
    tags, login, text = found.groups()
    name = re.search(r"(?:^|;)display-name=([^;]+)", tags or "")
    return login.lower(), name.group(1) if name else login, text


def record(home, store, login, name, text, now):
    with open(home / "chat.jsonl", "a", encoding="utf-8") as log:
        log.write(json.dumps({"t": int(now), "login": login, "name": name, "text": text}, ensure_ascii=False) + "\n")
    person = store["people"].get(login)
    if not person:
        person = store["people"][login] = {"name": name, "count": 0, "nicknames": {}}
        store["new"] = True
    person["name"] = name
    person["count"] += 1


def scan(home, store):
    # shortcut: rereads the whole log each scan, fine for one channel's chat; keep a byte offset if it gets slow
    people = store["people"]
    heard = {login: {} for login in people}
    with open(home / "chat.jsonl", encoding="utf-8") as log:
        for row in map(json.loads, log):
            author, text = row["login"], row["text"].lower()
            if author not in people:
                continue
            for nick in SELF.findall(text):  # "call me dave": the author says it, so it counts at once
                if nick not in people and nick not in COMMON:
                    heard[author][nick] = heard[author].get(nick, 0) + LINKED
            for word in set(re.findall(r"[@\w]+", text)):  # "gg max": a short form of exactly one other chatter
                if len(word) < 3 or word[0] == "@" or word in people or word in COMMON:
                    continue
                owners = [login for login, p in people.items()
                          if login != author and (login.startswith(word) or p["name"].lower().startswith(word))]
                if len(owners) == 1:
                    heard[owners[0]][word] = heard[owners[0]].get(word, 0) + 1
    for login, person in people.items():
        person["nicknames"] = {**heard[login], **{n: c for n, c in person["nicknames"].items() if c >= MANUAL}}
    store["new"] = False


def who(store, prompt):
    """The chatter a prompt names: an exact username, or a nickname linked to exactly one chatter."""
    people = store["people"]
    for word in re.findall(r"\w+", prompt.lower()):
        if word in people:
            return word
        owners = [login for login, p in people.items() if p["nicknames"].get(word, 0) >= LINKED]
        if len(owners) == 1:
            return owners[0]
    return None


def fetch(url):
    request = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
    with urllib.request.urlopen(request, timeout=15) as reply:
        return reply.read(8_000_000)


def avatar(home, login, fetch=fetch):
    # Kept once saved; delete the file to pick up a changed profile picture.
    folder = home / "avatars"
    for saved in folder.glob(login + ".*"):
        return saved
    # Twitch's default pictures and missing channels do not match, so they give no guide.
    found = PICTURE.search(fetch("https://www.twitch.tv/" + login).decode("utf-8", "replace"))
    if not found:
        return None
    folder.mkdir(parents=True, exist_ok=True)
    saved = folder / (login + Path(found.group(1)).suffix)
    saved.write_bytes(fetch(found.group(1)))
    return saved


def guide(prompt, home=HOME, fetch=fetch):
    """Path of the profile picture to guide this streamer prompt, or None. Never stops a build."""
    try:
        login = who(load(home), prompt)
        return avatar(home, login, fetch) if login else None
    except Exception as error:
        print("chatters: no guide:", error, file=sys.stderr)
        return None


def watch(channel, home=HOME):
    import ctypes
    ctypes.windll.kernel32.CreateMutexW(None, False, "Local\OreChatters")
    if ctypes.windll.kernel32.GetLastError() == 183:  # already running: two copies would save every line twice
        return
    if re.fullmatch(r"[0-9a-f]{24}", channel):  # Ore passes its StreamElements account ID
        channel = json.loads(fetch("https://api.streamelements.com/kappa/v2/channels/" + channel))["username"]
    channel = channel.lower().lstrip("#")
    if not re.fullmatch(r"\w{3,25}", channel):
        raise SystemExit("Not a Twitch channel name: " + channel)
    home.mkdir(parents=True, exist_ok=True)
    store, scanned = load(home), time.time()
    while True:
        try:
            plain = socket.create_connection(("irc.chat.twitch.tv", 6697), timeout=30)
            with ssl.create_default_context().wrap_socket(plain, server_hostname="irc.chat.twitch.tv") as chat:
                chat.sendall(f"CAP REQ :twitch.tv/tags\r\nNICK justinfan{int(time.time()) % 90000 + 10000}\r\nJOIN #{channel}\r\n".encode())
                chat.settimeout(400)  # Twitch pings about every five minutes; longer silence means a dead line
                print("chatters: saving chat from", channel)
                rest = b""
                while data := chat.recv(4096):
                    *lines, rest = (rest + data).split(b"\r\n")
                    for line in (raw.decode("utf-8", "replace") for raw in lines):
                        if line.startswith("PING"):
                            chat.sendall(b"PONG :tmi.twitch.tv\r\n")
                        elif (said := parse(line)) and said[0] not in BOTS:
                            record(home, store, *said, time.time())
                            save(home, store)
                    if store["new"] and time.time() - scanned > SCAN_EVERY:
                        scan(home, store)
                        save(home, store)
                        scanned = time.time()
        except OSError as error:
            print("chatters: reconnecting:", error)
        time.sleep(5)


def test():
    with tempfile.TemporaryDirectory() as folder:
        home, store = Path(folder), {"new": False, "people": {}}
        assert parse("@badges=;display-name=Maxwell88;x=1 :maxwell88!maxwell88@maxwell88.tmi.twitch.tv PRIVMSG #ore :hi all") == ("maxwell88", "Maxwell88", "hi all")
        assert parse(":tmi.twitch.tv 001 justinfan1 :Welcome, GLHF!") is None
        said = [("maxwell88", "hi all"), ("bigdave_x", "gg max"), ("zed", "nice one max"), ("zed", "max the goat"),
                ("zed", "@bigdave_x the best"), ("bigdave_x", "call me Davo"), ("zed", "big play"), ("zed", "the the the")]
        for login, text in said:
            record(home, store, login, login.title(), text, 0)
        assert store["new"]
        scan(home, store)
        save(home, store)
        people = load(home)["people"]
        assert not load(home)["new"] and people["zed"]["count"] == 5
        assert people["maxwell88"]["nicknames"] == {"max": 3}, people
        assert people["bigdave_x"]["nicknames"] == {"davo": LINKED, "big": 1}, people
        assert who(store, "a wizard like MAX") == "maxwell88" and who(store, "davo as a knight") == "bigdave_x"
        assert who(store, "zed in armour") == "zed" and who(store, "big robot") is None and who(store, "the king") is None
        pages = {"https://www.twitch.tv/maxwell88": b'<meta property="og:image" content="https://static-cdn.jtvnw.net/jtv_user_pictures/a-profile_image-300x300.png"/>',
                 "https://static-cdn.jtvnw.net/jtv_user_pictures/a-profile_image-300x300.png": b"PNG",
                 "https://www.twitch.tv/zed": b'<meta property="og:image" content="https://static-cdn.jtvnw.net/user-default-pictures-uv/x-profile_image-300x300.png"/>'}
        picture = guide("max as a pirate", home, pages.__getitem__)
        assert picture == home / "avatars/maxwell88.png" and picture.read_bytes() == b"PNG"
        assert guide("max again", home, None) == picture  # saved: no second download
        assert guide("zed", home, pages.__getitem__) is None and guide("nobody here", home, None) is None
    print("chatters: ok")


if __name__ == "__main__":
    command, args = (sys.argv[1:2] or ["help"])[0], sys.argv[2:]
    if command == "watch" and len(args) == 1:
        watch(args[0])
    elif command == "guide" and len(args) == 1:
        print(guide(args[0]) or "")
    elif command == "nick" and len(args) == 2:
        store = load(HOME)
        store["people"][args[0].lower()]["nicknames"][args[1].lower()] = MANUAL
        save(HOME, store)
    elif command == "test":
        test()
    else:
        raise SystemExit(__doc__)
