#!/usr/bin/env python3
"""Local-only dashboard simulator. No hardware access or persisted data."""
import argparse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
import time

PAGE = (Path(__file__).resolve().parents[1] / "dashboard" / "index.html").read_bytes()
START = time.monotonic()
def telemetry(elapsed, epoch):
    elapsed = max(0, int(elapsed))
    cycles, phase = divmod(elapsed, 120)
    running = phase >= 60
    return {
        "version": "0.2.0-preview", "source": "simulation", "calibrated": False,
        "engine": "running" if running else "stopped", "boot_id": 1,
        "runtime_seconds": 462240 + cycles * 60 + max(0, phase - 60),
        "starter_v": 14.1 if running else 12.7,
        "buffer_v": 28.0 if running else 25.6,
        "l1_v": 120.1 if running else 0.0, "l2_v": 119.8 if running else 0.0,
        "starter_min_v": 12.7, "buffer_min_v": 25.6, "clock_epoch": int(epoch),
        "last_exercise_epoch": 0, "exercise_days": 14, "exercise_status": "due",
        "storage_ok": False, "observed_run": False,
        "command_mode": "locked", "commands_enabled": False,
        "start_precheck": "preview_only", "last_command": "none",
    }

class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path == "/":
            body, mime = PAGE, "text/html; charset=utf-8"
        elif self.path == "/api/status":
            body = json.dumps(telemetry(time.monotonic()-START, time.time())).encode()
            mime = "application/json"
        else:
            self.send_error(404)
            return
        self.send_response(200)
        self.send_header("Content-Type", mime)
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--port", type=int, default=8080)
    a = p.parse_args()
    with ThreadingHTTPServer(("127.0.0.1", a.port), Handler) as server:
        print(f"Simulation: http://127.0.0.1:{server.server_port}", flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
