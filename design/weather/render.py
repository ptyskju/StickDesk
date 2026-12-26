#!/usr/bin/env python3
"""Draws the five weather designs with the watch's own code, to sideways.png and upright.png in this folder.

  python3 design/weather/render.py M5GFX_FOLDER [LANGUAGE THEME FAHRENHEIT]    numbers as in ui.h, by default 0 0 0

Needs the same as tools/preview.py: g++, zlib, Pillow and the M5GFX library. The dog is in dog.py, one character per pixel.
"""
import concurrent.futures, os, pathlib, subprocess, sys, tempfile
from PIL import Image

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parent.parent


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    gfx = pathlib.Path(sys.argv[1]).expanduser().resolve() / "src"
    lang, theme, fahrenheit = (sys.argv[2:5] + ["0", "0", "0"][len(sys.argv) - 2:])[:3]
    subprocess.run([sys.executable, "gen.py"], cwd=HERE, check=True)
    flags = ["-O1", "-w", "-DHOST_TEST", "-DLGFX_LINUX_FB", f"-I{gfx}", f"-I{ROOT / 'tools/preview'}", f"-I{ROOT / 'StickWatch'}"]
    sources = [HERE / "main.cpp", *(gfx / "lgfx/v1").glob("*.cpp"), *(gfx / "lgfx").glob("[Fui]*/**/*.c*")]
    with tempfile.TemporaryDirectory() as tmp, concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        def compile_(job):
            i, src = job
            cxx = src.suffix == ".cpp"
            subprocess.run(["g++" if cxx else "gcc", *(["-std=c++17"] if cxx else []), *flags, "-c", src, "-o", f"{tmp}/{i}.o"], check=True)
            return f"{tmp}/{i}.o"
        subprocess.run(["g++", *pool.map(compile_, enumerate(sources)), "-o", f"{tmp}/render", "-lz", "-lpthread"], check=True)
        for name, w, h in (("sideways", 240, 135), ("upright", 135, 240)):
            raw = subprocess.run([f"{tmp}/render", lang, theme, str(w), str(h), fahrenheit], check=True, capture_output=True).stdout
            out = Image.new("RGB", (8 * (w + 6) + 6, 5 * (h + 6) + 6), (60, 60, 60))
            for i in range(40):   # design by design, eight temperatures each
                out.paste(Image.frombytes("RGB", (w, h), raw[i * w * h * 3:(i + 1) * w * h * 3]), (6 + i % 8 * (w + 6), 6 + i // 8 * (h + 6)))
            out.save(HERE / f"{name}.png", optimize=True)


if __name__ == "__main__":
    main()
