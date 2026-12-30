"""Packs the sounds of the launcher into res/sounds.bin.

usage: uv run --no-project --with numpy python launcher/tools/make_sounds.py WAV_DIR

WAV_DIR holds mono 22,050 Hz 16-bit files: hover1.wav, hover2.wav, lute.wav and so on. Every sample
becomes four bits of IMA ADPCM, each file one stream that starts at value 0 and step 0.
"""

from __future__ import annotations

import re
import struct
import sys
import wave
from pathlib import Path

import numpy as np

LAUNCHER = Path(__file__).resolve().parent.parent
# The order of the enum in src/sound.h.
SOUNDS = [
    "hover",
    "tick",
    "untick",
    "circle",
    "press",
    "page",
    "unroll",
    "slide",
    "type",
    "pour",
    "stamp",
    "leaf",
    "error",
    "chest",
    "bell",
    "chime",
    "doves",
    "splash",
    "goose",
    "smith",
    "cat",
    "crane",
    "dragon",
    "thunder",
    "rocket",
    "burst",
    "star",
    "fanfare",
    "quack",
    "hole",
    "lute",
    "day",
    "night",
    "rain",
    "wind",
]
RATE = 22050
TURN = (-1, -1, -1, -1, 2, 4, 6, 8)


def step_table() -> list[int]:
    """Reads the table from src/sound.c, which decodes with it."""
    text = (LAUNCHER / "src/sound.c").read_text()
    found = re.search(r"steps\[89\] = \{(.*?)\}", text, re.DOTALL)
    if not found:
        raise SystemExit("make_sounds: no step table in src/sound.c")
    return [int(n) for n in found.group(1).split(",")]


def read(path: Path) -> np.ndarray:
    with wave.open(str(path)) as f:
        if (f.getnchannels(), f.getsampwidth(), f.getframerate()) != (1, 2, RATE):
            raise SystemExit(f"make_sounds: {path.name} is not mono 16-bit at {RATE} Hz")
        return np.frombuffer(f.readframes(f.getnframes()), dtype="<i2")


def encode(samples: np.ndarray, steps: list[int]) -> tuple[bytes, float]:
    """Returns the packed samples and the loudest deviation from the original."""
    codes = bytearray((len(samples) + 1) // 2)
    value = index = 0
    worst = 0
    for i, sample in enumerate(samples.tolist()):
        step = steps[index]
        gap = sample - value
        code = 8 if gap < 0 else 0
        gap = abs(gap)
        change = step >> 3
        for bit, part in ((4, step), (2, step >> 1), (1, step >> 2)):
            if gap >= part:
                code |= bit
                gap -= part
                change += part
        value = max(-32768, min(32767, value - change if code & 8 else value + change))
        index = max(0, min(88, index + TURN[code & 7]))
        worst = max(worst, abs(value - sample))
        codes[i >> 1] |= code << (4 if i & 1 else 0)
    return bytes(codes), worst / 32768


def main() -> None:
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    folder = Path(sys.argv[1])
    steps = step_table()
    takes: list[tuple[int, int, bytes]] = []
    for number, name in enumerate(SOUNDS):
        files = sorted(
            p for p in folder.glob(f"{name}*.wav") if re.fullmatch(name + r"\d*", p.stem)
        )
        if not files:
            raise SystemExit(f"make_sounds: no {name}*.wav in {folder}")
        for path in files:
            samples = read(path)
            data, worst = encode(samples, steps)
            takes.append((number, len(samples), data))
            print(f"{path.stem:10} {len(data) / 1024:7.1f} KiB, off by at most {worst:.3f}")
    at = 8 + 12 * len(takes)
    head = bytearray(b"TOWS" + struct.pack("<I", len(takes)))
    body = bytearray()
    for number, count, data in takes:
        head += struct.pack("<III", number, at + len(body), count)
        body += data
    out = LAUNCHER / "res/sounds.bin"
    out.write_bytes(head + body)
    print(f"{out.name} {len(head + body) / 1024:.0f} KiB")


if __name__ == "__main__":
    main()
