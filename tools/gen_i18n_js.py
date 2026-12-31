#!/usr/bin/env python3
# Build-time helper: bundles src/web/locales and src/web/flags into one script.
# CR_I18N.tr[lang] is a list in the order of CR_I18N.keys; a missing
# translation is "", and i18n.js then falls back to the English key.
#
# Usage: gen_i18n_js.py <js_out_path>

import json
import re
import sys
from pathlib import Path

WEB = Path(__file__).resolve().parent.parent / "src" / "web"


def dump(value):
    return json.dumps(value, ensure_ascii=False, separators=(",", ":"))


def main():
    keys = json.loads((WEB / "locales" / "keys.json").read_text(encoding="utf-8"))
    tr = {}
    for path in sorted((WEB / "locales").glob("*.json")):
        if path.name != "keys.json":
            table = json.loads(path.read_text(encoding="utf-8"))
            tr[path.stem] = [table.get(k, "") for k in keys]
    flags = {p.stem: re.sub(r">\s+<", "><", p.read_text(encoding="utf-8").strip())
             for p in sorted((WEB / "flags").glob("*.svg"))}
    with open(sys.argv[1], "w", encoding="utf-8", newline="\n") as f:
        f.write("var CR_I18N = %s;\n" % dump({"keys": keys, "tr": tr}))
        f.write("var CR_FLAGS = %s;\n" % dump(flags))


if __name__ == "__main__":
    main()
