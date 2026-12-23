from playwright.sync_api import sync_playwright
import functools, http.server, io, re, sys, threading, time
from pathlib import Path

build = Path(sys.argv[1] if len(sys.argv) > 1 else Path(__file__).resolve().parents[2]).resolve()

class Quiet(http.server.SimpleHTTPRequestHandler):
    def log_message(self, *a): pass

server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), functools.partial(Quiet, directory=str(build)))
threading.Thread(target=server.serve_forever, daemon=True).start()
log, errors, shot = [], [], None

with sync_playwright() as p:
    browser = p.chromium.launch()
    
    # Enable video recording on the browser context
    context = browser.new_context(
        record_video_dir="videos/",
        record_video_size={"width": 1280, "height": 720} # Optional resolution
    )
    
    page = context.new_page()
    # page.wait_for_timeout(2000) # Perform actions here
    # page = browser.new_page(viewport={"width": 1280, "height": 1100})
    page.on("console", lambda m: log.append(m.text))
    page.on("pageerror", lambda e: errors.append(str(e)))
    try:
        page.goto(f"http://127.0.0.1:{server.server_port}/freewrl.html", timeout=30000)
    
        page.wait_for_timeout(120000)        # Retrieve the auto-generated file path if needed
        video_path = page.video.path()
        
        # You MUST close the context for the video to finish writing to disk
        context.close()
    except Exception as e:
        errors.append(f"harness: {e}".splitlines()[0])
    browser.close()
    print(f"Video saved to: {video_path}")
server.shutdown()
