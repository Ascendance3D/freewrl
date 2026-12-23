#!/usr/bin/env python3
"""Browser smoke test for the FreeWRL WebAssembly build.
Usage: smoke_test.py [build_dir]   (default: two levels up, i.e. freex3d/)
Needs: pip install playwright pillow && playwright install chromium"""
import functools, http.server, io, re, sys, threading, time
from pathlib import Path
from PIL import Image
from playwright.sync_api import sync_playwright

build = Path(sys.argv[1] if len(sys.argv) > 1 else Path(__file__).resolve().parents[2]).resolve()
out = Path(__file__).resolve().parent
BAD = re.compile(r"Aborted|RuntimeError|SHADER PROGRAM ERROR|No compiled shaders|"
                 r"program not valid|GL_INVALID|WebGL: INVALID|sampler", re.I)

class Quiet(http.server.SimpleHTTPRequestHandler):
    def log_message(self, *a): pass

server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), functools.partial(Quiet, directory=str(build)))
threading.Thread(target=server.serve_forever, daemon=True).start()
log, errors, shot = [], [], None
with sync_playwright() as p:
    browser = p.chromium.launch(args=["--use-angle=swiftshader", "--enable-unsafe-swiftshader"])
    page = browser.new_page(viewport={"width": 1280, "height": 1100})
    page.on("console", lambda m: log.append(m.text))
    page.on("pageerror", lambda e: errors.append(str(e)))
    try:
        page.goto(f"http://127.0.0.1:{server.server_port}/freewrl.html", timeout=30000)
        end = time.time() + 120
        while time.time() < end and not errors:
            page.wait_for_timeout(500)
            if sum(l.startswith("FRAME ") for l in log) >= 3 and any("PARSE done" in l for l in log):
                break
        shot = page.locator("#canvas").screenshot(timeout=30000)
    except Exception as e:
        errors.append(f"harness: {e}".splitlines()[0])
    browser.close()
server.shutdown()
(out / "smoke_console.log").write_text("\n".join(log + errors))

colours = 0
if shot:
    (out / "smoke_canvas.png").write_bytes(shot)
    img = Image.open(io.BytesIO(shot)).convert("RGB")
    w, h = img.size
    # Centre only, so the HUD bar cannot make a blank scene pass.
    centre = img.crop((w // 4, h // 4, 3 * w // 4, 3 * h // 4))
    colours = len(centre.getcolors(maxcolors=w * h))

bad = [l for l in log if BAD.search(l)]
results = {
    "no page errors": not errors,
    "scene parsed": any("PARSE done" in l for l in log),
    "frames advance": sum(l.startswith("FRAME ") for l in log) >= 2,
    "no shader/GL errors": not bad,
    "something drawn in centre": colours > 1,
}
for name, ok in results.items():
    print("ok  " if ok else "FAIL", name)
for l in (errors + bad)[:8]:
    print("    >", l[:200])
sys.exit(not all(results.values()))
