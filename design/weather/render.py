#!/usr/bin/env python3
"""Draws the four versions of the weather app with the watch's own code, side by side in options.png in this folder.

  python3 design/weather/render.py M5GFX_FOLDER [LANGUAGE THEME FAHRENHEIT WEATHER]    numbers as in ui.h, WEATHER from DEMO in main.cpp, by default all 0

Needs the same as tools/preview.py: g++, zlib, Pillow and the M5GFX library. The dog is in dog.py, one character per pixel.
"""
import concurrent.futures, os, pathlib, subprocess, sys, tempfile
from PIL import Image, ImageDraw, ImageFont

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parent.parent
NAMES = "A  Strip", "B  Hills", "C  Column", "D  Big number"


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    gfx = pathlib.Path(sys.argv[1]).expanduser().resolve() / "src"
    lang, theme, fahrenheit, weather = (sys.argv[2:6] + ["0"] * 4)[:4]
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
        out = Image.new("RGB", (4 * 516 + 36, 48 + 270 + 24 + 480 + 36), (24, 26, 29))
        pen, font = ImageDraw.Draw(out), ImageFont.load_default(26)
        for w, h, top in ((240, 135, 48), (135, 240, 342)):
            raw = subprocess.run([f"{tmp}/render", lang, theme, str(w), str(h), fahrenheit, weather, "900"], check=True, capture_output=True).stdout
            for i, name in enumerate(NAMES):
                shot = Image.frombytes("RGB", (w, h), raw[i * w * h * 3:(i + 1) * w * h * 3]).resize((w * 2, h * 2), Image.NEAREST)
                out.paste(shot, (36 + i * 516 + 240 - w, top))
                pen.text((36 + i * 516, 10), name, (244, 241, 234), font)
        out.save(HERE / "options.png", optimize=True)


if __name__ == "__main__":
    main()
