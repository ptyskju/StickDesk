#!/usr/bin/env python3
"""Stamp an assembled site: writes version.json and fills in the page version and the service worker's file list.

usage: site.py SITE_DIR APP_VERSION   (run after the firmware files are in place)
"""
import hashlib, json, pathlib, re, sys

site, version = pathlib.Path(sys.argv[1]), sys.argv[2]
sha = lambda path: hashlib.sha256(path.read_bytes()).hexdigest()


def replace(path, pattern, new):
    text, n = re.subn(pattern, lambda _: new, path.read_text(), count=1, flags=re.M)
    if n != 1:
        sys.exit(f"{path}: {pattern!r} not found")
    path.write_text(text)


manifest = json.loads((site / "manifest.json").read_text())
build = manifest["builds"][0]
files = [{"path": p["path"], "offset": p["offset"], "size": (site / p["path"]).stat().st_size, "sha256": sha(site / p["path"])}
         for p in build["parts"]]
(site / "version.json").write_text(json.dumps(
    {"name": manifest["name"], "version": manifest["version"], "app": version, "chipFamily": build["chipFamily"], "files": files}, indent=2))

replace(site / "index.html", r'<meta name="app-version" content="[^"]*">', f'<meta name="app-version" content="{version}">')

# A switched-off worker (tools/sw-off.js) has nothing to fill in.
if "const FILES" in (site / "sw.js").read_text():
    shell = ["index.html", "app.js", "app.webmanifest"]
    for folder in ("esp-web-tools/*.js", "fonts/*.woff2", "icons/*.png"):
        shell += sorted(p.relative_to(site).as_posix() for p in site.glob(folder))
    hashes = {("./" if p == "index.html" else p): sha(site / p) for p in shell}
    replace(site / "sw.js", r"^const VERSION = .*$", f"const VERSION = {json.dumps(version)};")
    replace(site / "sw.js", r"^const FILES = .*$", f"const FILES = {json.dumps(hashes)};")
