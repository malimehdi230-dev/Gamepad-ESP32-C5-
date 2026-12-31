"""Build the offline arcade with Python and ziglang 0.13.0."""
import base64
from pathlib import Path
import subprocess
import sys
import tempfile
root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as d:
    wasm = Path(d) / "cart.wasm"
    subprocess.run([sys.executable, "-m", "ziglang", "c++", "-target", "wasm32-freestanding",
                    "-std=c++17", "-Oz", "-fno-builtin", "-nostdlib", "-fno-exceptions", "-fno-rtti",
                    "-I", str(root/"ESP32-C5"/"PixelTFT"), "-Wl,--no-entry", "-Wl,--export-memory",
                    "-o", str(wasm), str(root/"tools"/"web.cpp")], check=True)
    source = (root/"tools"/"preview.template").read_text(encoding="utf-8")
    (root/"Play.html").write_text(source.replace("EMBED_CART",base64.b64encode(wasm.read_bytes()).decode()),encoding="utf-8")
