#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude test/native/test_core.cpp -o build/test_core
./build/test_core
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude test/native/test_commands.cpp -o build/test_commands
./build/test_commands
echo "Command gate tests passed"
g++ -std=c++17 -Wall -Wextra -Werror -Idisplay/include display/test/test_display.cpp -o build/test_display
./build/test_display
echo "Display logic tests passed"
python3 scripts/embed_dashboard.py
python3 - <<'PY'
from pathlib import Path
import re
text=Path("dashboard/index.html").read_text()
script=re.search(r"<script>(.*?)</script>", text, re.S).group(1)
Path("build/dashboard.js").write_text(script)
PY
if command -v node >/dev/null; then node --check build/dashboard.js; fi
python3 - <<'PY'
from scripts.demo_server import telemetry
a=telemetry(0,1800000000)
b=telemetry(90,1800000090)
c=telemetry(150,1800000150)
assert a["source"] == "simulation" and not a["storage_ok"]
assert a["engine"] == "stopped" and b["engine"] == "running"
assert b["runtime_seconds"] == a["runtime_seconds"] + 30
assert c["runtime_seconds"] == a["runtime_seconds"] + 60
print("Simulator tests passed")
PY
