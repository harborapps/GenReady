# PlatformIO pre-build hook; also supports direct invocation.
from pathlib import Path
def embed(project):
    source = project / "dashboard" / "index.html"
    dest = project / "include" / "dashboard_generated.h"
    html = source.read_text(encoding="utf-8")
    delimiter = "GENREADY_HTML"
    if f'){delimiter}"' in html:
        raise ValueError("Raw string delimiter collision")
    dest.write_text('#pragma once\n#include <Arduino.h>\nstatic const char DASHBOARD[] PROGMEM = R"' +
                    delimiter + '(' + html + ')' + delimiter + '";\n', encoding="utf-8")
if "Import" not in globals():
    embed(Path(__file__).resolve().parents[1])
else:
    Import("env")
    embed(Path(env.subst("$PROJECT_DIR")))
