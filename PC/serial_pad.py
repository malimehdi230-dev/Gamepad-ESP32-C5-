"""Pixel OS 2.0 | ESP8266 serial gamepad. Default mode only prints keys."""
import argparse
import ctypes
import re
import sys
import time

KEYS = {0x25: "Left", 0x26: "Up", 0x27: "Right", 0x28: "Down",
        90: "Z", 88: "X", 32: "Space"}


def parse(line):
    if not re.fullmatch(rb"G404,-?[0-9]{1,3},-?[0-9]{1,3},[0-9]{1,3}\r?\n", line):
        return None
    x, y, mask = map(int, line[5:].split(b","))
    if max(abs(x), abs(y)) > 100 or mask > 127:
        return None
    return {key for key, active in zip(KEYS, (x < -35, y < -35, x > 35, y > 35,
                                              mask & 1, mask & 2, mask & 4)) if active}


def run(port, user=None):
    held = set()
    last = time.monotonic()

    def change(keys):
        if keys == held:
            return
        if user is None:
            print(" + ".join(KEYS[k] for k in sorted(keys)) or "Released", flush=True)
        else:
            for vk in sorted(held ^ keys, key=lambda k: k in keys):
                flags = int(0x25 <= vk <= 0x28) | (0 if vk in keys else 2)
                user.keybd_event(vk, user.MapVirtualKeyW(vk, 0), flags, 0)
        held.clear()
        held.update(keys)

    try:
        while user is None or not user.GetAsyncKeyState(0x1B) & 0x8000:
            keys = parse(port.read_until(b"\n", 48))
            if keys is not None:
                last = time.monotonic()
                change(keys)
            elif time.monotonic() - last > 0.3:
                change(set())
    finally:
        change(set())


def main():
    import serial
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port", help="e.g. COM10")
    parser.add_argument("--play", action="store_true", help="send keys to foreground window on Windows")
    args = parser.parse_args()
    if args.play and sys.platform != "win32":
        parser.error("--play requires Windows")
    user = ctypes.windll.user32 if args.play else None
    print("Select Gamepad after connecting. Ctrl+C stops the bridge.")
    if user:
        print("Keys go to the focused window. Press Esc to stop. Starting in 3 seconds.")
        time.sleep(3)
    try:
        with serial.Serial(args.port, 115200, timeout=0.05) as port:
            run(port, user)
    except KeyboardInterrupt:
        pass
    except serial.SerialException as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
