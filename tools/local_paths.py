import json
import os

_FILE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "local_paths.json")


def local_path(name, default=""):
    if os.environ.get(name):
        return os.environ[name]
    try:
        with open(_FILE, encoding="utf-8") as f:
            return json.load(f).get(name) or default
    except (OSError, ValueError):
        return default


if __name__ == "__main__":
    os.environ["ORE_LOCAL_PATHS_CHECK"] = "from-env"
    assert local_path("ORE_LOCAL_PATHS_CHECK") == "from-env"
    assert local_path("ORE_NO_SUCH_NAME", "fallback") == "fallback"
    print("RESULT PASS")
