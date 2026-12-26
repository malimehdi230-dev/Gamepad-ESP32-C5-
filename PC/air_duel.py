"""Air Duel | The404Engineer. Serial game console on the right, webcam on the left."""

import argparse
import contextlib
import hashlib
import math
import random
import time
from pathlib import Path
from urllib.request import urlopen

import numpy as np
import cv2 as cv
import serial
from serial.tools.list_ports import comports

MODEL = "https://storage.googleapis.com/mediapipe-models/hand_landmarker/hand_landmarker/float16/1/hand_landmarker.task"
DIGEST = "fbc2a30080c3c557093b5ddfc334698132eb341044ccee322ccf8bcf3607cde1"
CYAN, RED, WHITE, DIM = (230, 239, 75), (86, 102, 255), (239, 244, 248), (163, 146, 120)
WINDOW = "PIXEL OS  /  AIR DUEL"
BONES = [(0, 1), (0, 5), (5, 9), (9, 13), (13, 17), (17, 0)]
BONES += [(a + j, a + j + 1) for a in (1, 5, 9, 13, 17) for j in range(3)]


def get_model():
    p = Path(__file__).with_name("hand_landmarker.task")
    if not p.exists():
        print("Fetching the Google hand model once. Camera frames stay on your laptop.")
        with urlopen(MODEL, timeout=60) as r:
            data = r.read()
        if hashlib.sha256(data).hexdigest() != DIGEST:
            raise ValueError("Unexpected model. Download cancelled.")
        p.write_bytes(data)
    if hashlib.sha256(p.read_bytes()).hexdigest() != DIGEST:
        raise ValueError(
            "Invalid hand_landmarker.task. Move it out of PC and try again."
        )
    return str(p)


def camera_tracker(ctx, index):
    import mediapipe as mp

    v = mp.tasks.vision
    options = v.HandLandmarkerOptions(
        base_options=mp.tasks.BaseOptions(model_asset_path=get_model()),
        running_mode=v.RunningMode.VIDEO,
        num_hands=1,
    )
    model = ctx.enter_context(v.HandLandmarker.create_from_options(options))
    cam = cv.VideoCapture(index)
    ctx.callback(cam.release)
    if not cam.isOpened():
        raise RuntimeError(
            "Camera unavailable. Close other camera apps or try --camera 1."
        )
    cam.set(cv.CAP_PROP_FRAME_WIDTH, 640)
    cam.set(cv.CAP_PROP_FRAME_HEIGHT, 480)
    stamp = 0

    def track():
        nonlocal stamp
        ok, frame = cam.read()
        if not ok:
            raise RuntimeError("Camera frame missing.")
        rgb = cv.cvtColor(cv.flip(frame, 1), cv.COLOR_BGR2RGB)
        stamp = max(stamp + 1, int(time.monotonic() * 1000))
        sample = mp.Image(image_format=mp.ImageFormat.SRGB, data=rgb)
        out = model.detect_for_video(sample, stamp)
        if not out.hand_landmarks:
            return None
        return [(pt.x, pt.y) for pt in out.hand_landmarks[0]]

    return track


def decode(line):
    try:
        name, x, y, b = line.decode("ascii").strip().split(",")
        x, y, b = int(x), int(y), int(b)
        if name == "P404" and abs(x) <= 100 and abs(y) <= 100 and 0 <= b < 128:
            return x, y, b
    except (UnicodeError, ValueError):
        pass


def packet(a, b, tracking):
    return f"D,{a},{b},{int(tracking)}\n".encode("ascii")


def limit(x, a, b):
    return max(a, min(x, b))


def label(f, word, x, y, size, color=WHITE, center=False, weight=2):
    face = cv.FONT_HERSHEY_DUPLEX
    width = cv.getTextSize(word, face, size, weight)[0][0]
    cv.putText(
        f,
        word,
        (round(x - width / 2) if center else x, y),
        face,
        size,
        color,
        weight,
        cv.LINE_AA,
    )


class Match:
    def __init__(self):
        self.l = self.r = 316.0
        self.score = [0, 0]
        self.started = False
        self.over = False
        self.serve()

    def serve(self):
        self.trail = []
        self.x, self.y = 540.0, 318.0
        self.dx = random.choice([-415.0, 415.0])
        self.dy = random.choice([-143.0, 143.0])
        self.clock = 0.82

    def update(self, dt, hand, stick, action, ready):
        if action and self.over:
            self.__init__()
            return
        if action and ready:
            self.started = True
        self.l += (limit(hand, 173, 457) - self.l) * min(1, dt * 17)
        self.r = limit(self.r + stick * dt * 5.8, 173, 457)
        if not self.started or self.over or not ready:
            return
        if self.clock > 0:
            self.clock -= dt
            return
        steps = max(1, math.ceil(dt / 0.009))
        for _ in range(steps):
            self.x += self.dx * dt / steps
            self.y += self.dy * dt / steps
            if self.y < 132 or self.y > 498:
                self.y = limit(self.y, 132, 498)
                self.dy *= -1
            for px, py, sign in ((90, self.l, 1), (990, self.r, -1)):
                if (
                    self.dx * sign < 0
                    and abs(self.x - px) <= 12
                    and abs(self.y - py) < 60
                ):
                    self.dx = sign * min(940, abs(self.dx) * 1.09)
                    self.dy = limit((self.y - py) * 8.5, -420, 420)
                    self.x = px + 13 * sign
            if self.x < 34 or self.x > 1046:
                who = 0 if self.x > 1046 else 1
                self.score[who] += 1
                self.over = self.score[who] == 3
                self.serve()
                break
        self.trail = (self.trail + [(round(self.x), round(self.y))])[-12:]

    def render(self, hand, connected, points=None, demo=False, auto=False):
        f = np.full((620, 1080, 3), (26, 17, 12), np.uint8)
        cv.rectangle(f, (34, 122), (1046, 508), (38, 26, 17), -1)
        for i in range(54, 1046, 28):
            for j in range(141, 507, 28):
                cv.circle(f, (i, j), 1, (64, 46, 34), -1)
        for y in range(130, 500, 24):
            cv.line(f, (540, y), (540, y + 8), DIM, 1)
        cv.rectangle(f, (34, 122), (1046, 508), (90, 71, 51), 2)
        label(f, "AIR DUEL", 34, 53, 1.12, WHITE, weight=2)
        label(f, "PIXEL OS     /     @The404Engineer", 36, 87, 0.53, DIM, weight=1)
        label(f, "HAND", 394, 77, 0.61, CYAN)
        label(f, "STICK", 615, 77, 0.61, RED)
        label(f, f"{self.score[0]}  {self.score[1]}", 540, 87, 1.94, WHITE, True, 3)
        label(f, "FIRST TO 3", 909, 56, 0.62, WHITE)
        label(
            f,
            "DEMO" if demo else "USB LINK" if connected else "OFFLINE",
            909,
            86,
            0.52,
            CYAN if connected else RED,
        )
        for x, y, c in [(80, self.l, CYAN), (1000, self.r, RED)]:
            cv.line(f, (x, int(y) - 46), (x, int(y) + 46), c, 14, cv.LINE_AA)
        for i, p in enumerate(self.trail):
            cv.circle(
                f, p, 2 + i // 3, (62 + i * 7, 42 + i * 6, 27 + i * 5), -1, cv.LINE_AA
            )
        cv.circle(f, (round(self.x), round(self.y)), 10, WHITE, -1, cv.LINE_AA)
        if self.over:
            msg = ("HAND" if self.score[0] == 3 else "STICK") + " WINS   /   A TO RESET"
        elif not connected:
            msg = "SELECT AIR DUEL ON THE MINI"
        elif not hand:
            msg = "SHOW YOUR HAND TO RESUME" if self.started else "SHOW YOUR HAND"
        elif not self.started:
            msg = "A TO SERVE   /   SPACE"
        elif self.clock > 0:
            msg = "READY"
        else:
            msg = ""
        if msg:
            cv.rectangle(f, (225, 273), (855, 354), (24, 18, 15), -1)
            label(f, msg, 540, 326, 0.95, WHITE, True)
        if points:
            xs, ys = zip(*points)
            z = 72 / max(max(xs) - min(xs), max(ys) - min(ys), 0.01)
            p = [
                (
                    round(80 + (x - (min(xs) + max(xs)) / 2) * z),
                    round(564 + (y - (min(ys) + max(ys)) / 2) * z),
                )
                for x, y in points
            ]
            for a, b in BONES:
                cv.line(f, p[a], p[b], CYAN, 2, cv.LINE_AA)
            for v in p:
                cv.circle(f, v, 2, WHITE, -1)
        label(f, "AUTO LEFT" if demo else "PALM HEIGHT", 133, 562, 0.57, CYAN)
        label(f, "R  RESET     /     ESC  QUIT", 540, 563, 0.55, DIM, True, 1)
        label(f, "AUTO RIGHT" if auto else "JOYSTICK Y", 851, 562, 0.57, RED)
        return f


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--port", help="COM port, e.g. COM10")
    p.add_argument("--camera", type=int, default=0)
    p.add_argument(
        "--demo",
        action="store_true",
        help="Computer-controlled left paddle, optional Mini",
    )
    p.add_argument("--list", action="store_true")
    p.add_argument("--self-test", action="store_true")
    p.add_argument("--check-model", action="store_true")
    args = p.parse_args()
    if args.list:
        for port in comports():
            print(port.device, port.description)
        return
    if args.self_test:
        assert decode(b"P404,0,-51,1\n") == (0, -51, 1) and decode(b"nonsense") is None
        assert packet(3, 2, True) == b"D,3,2,1\n"
        game = Match()
        for i in range(5000):
            game.update(1 / 30, 180, 100, i == 0, True)
            if game.over:
                break
        assert (
            game.over
            and max(game.score) == 3
            and game.render(True, True).shape == (620, 1080, 3)
        )
        print("Serial format, scoring and rendering OK")
        return
    if args.check_model:
        import mediapipe as mp

        v = mp.tasks.vision
        with v.HandLandmarker.create_from_model_path(get_model()) as detector:
            img = mp.Image(
                image_format=mp.ImageFormat.SRGB, data=np.zeros((240, 320, 3), np.uint8)
            )
            assert not detector.detect(img).hand_landmarks
        print("Model inference OK")
        return
    if not args.demo and not args.port:
        p.error("Specify --port or select --demo.")
    with contextlib.ExitStack() as ctx:
        track = None if args.demo else camera_tracker(ctx, args.camera)
        port = (
            ctx.enter_context(
                serial.Serial(args.port, 115200, timeout=0, write_timeout=0.12)
            )
            if args.port
            else None
        )
        cv.namedWindow(WINDOW, cv.WINDOW_NORMAL)
        cv.resizeWindow(WINDOW, 1080, 620)
        ctx.callback(cv.destroyAllWindows)
        last = time.monotonic()
        seen = sent = -100
        game = Match()
        buf = b""
        stick = old = 0
        hand_y = 315
        key = -1
        while True:
            points = track() if track else None
            now = time.monotonic()
            dt = limit(now - last, 0.0001, 0.065)
            last = now
            action = key == 32
            if port:
                buf += port.read(min(port.in_waiting, 4096))
                while b"\n" in buf:
                    line, buf = buf.split(b"\n", 1)
                    data = decode(line)
                    if data:
                        _, stick, b = data
                        action = action or bool(b & ~old & 1)
                        old = b
                        seen = now
                if len(buf) > 256:
                    buf = b""
            else:
                stick = limit((game.y - game.r) * 6, -100, 100)
            linked = not port or now - seen < 0.38
            tracking = bool(points) or args.demo
            if points:
                hand_y = 315 + (points[9][1] - 0.5) * 520
            elif args.demo:
                hand_y = 315 + 115 * math.sin(2.7 * now)
            if key in (ord("r"), ord("R")):
                game = Match()
            game.update(dt, hand_y, stick if linked else 0, action, linked and tracking)
            if port and linked and now - sent > 0.06:
                port.write(packet(*game.score, tracking))
                sent = now
            cv.imshow(
                WINDOW, game.render(tracking, linked, points, args.demo, not port)
            )
            key = cv.waitKey(12 if args.demo else 1) & 255
            if (
                key in (27, 81, 113)
                or cv.getWindowProperty(WINDOW, cv.WND_PROP_VISIBLE) < 1
            ):
                break


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        pass
    except Exception as ex:
        raise SystemExit(f"Air Duel stopped. {ex}")
