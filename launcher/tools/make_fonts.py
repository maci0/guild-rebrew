# /// script
# requires-python = ">=3.12,<3.14"
# dependencies = ["fonttools==4.60.1", "uharfbuzz==0.51.6"]
# ///
"""Bake the launcher's typefaces into res/fonts.bin.

Usage: uv run launcher/tools/make_fonts.py FONT_DIR

FONT_DIR holds the variable fonts from https://github.com/google/fonts, unchanged:
GrenzeGotisch[wght].ttf, Alegreya[wght].ttf and Alegreya-Italic[wght].ttf (SIL Open Font License 1.1).

Format, little endian: "GFNT", u16 faces, then per face
  u16 units per em, s16 ascent, s16 descent, s16 x height, s16 cap height, u16 glyphs, u16 pairs
  glyphs * (u16 code point, s16 advance, u32 offset into the outline data)
  pairs  * (u16 left, u16 right, s16 kern), sorted by left and right
  u32 bytes of outline data, then the data: per glyph u8 contours, per contour u16 points, per point s16 x, s16 y, u8 on
"""

import struct
import sys
from io import BytesIO
from pathlib import Path

import uharfbuzz as hb
from fontTools.pens.recordingPen import DecomposingRecordingPen
from fontTools.pens.ttGlyphPen import TTGlyphPen
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont

FACES = [
    ("GrenzeGotisch[wght].ttf", 760),
    ("GrenzeGotisch[wght].ttf", 560),
    ("Alegreya[wght].ttf", 470),
    ("Alegreya[wght].ttf", 720),
    ("Alegreya-Italic[wght].ttf", 470),
]
CHARS = (
    "".join(chr(c) for c in range(0x20, 0x7F)) + "ÄÖÜäöüßéèêáàâíìîóòôúùûçñæøåÉ" + "–‘’‚“”„…·•×←→§°©"
)


def outline(font: TTFont, name: str) -> bytes:
    """Quadratic contours with components resolved."""
    glyphs = font.getGlyphSet()
    pen = TTGlyphPen(None)
    recording = DecomposingRecordingPen(glyphs)
    glyphs[name].draw(recording)
    recording.replay(pen)
    glyph = pen.glyph()
    out = bytearray()
    if glyph.numberOfContours <= 0:
        return b"\0"
    out.append(glyph.numberOfContours)
    start = 0
    for end in glyph.endPtsOfContours:
        out += struct.pack("<H", end + 1 - start)
        for i in range(start, end + 1):
            x, y = glyph.coordinates[i]
            out += struct.pack("<hhB", round(x), round(y), glyph.flags[i] & 1)
        start = end + 1
    return bytes(out)


def kerning(data: bytes, chars: str) -> list[tuple[int, int, int]]:
    """Measure every pair with HarfBuzz, so class kerning in GPOS needs no reader in the launcher."""
    font = hb.Font(hb.Face(data))
    features = {"liga": False, "calt": False, "clig": False, "dlig": False}

    def width(text: str) -> int:
        buffer = hb.Buffer()
        buffer.add_str(text)
        buffer.guess_segment_properties()
        hb.shape(font, buffer, features)
        return sum(position.x_advance for position in buffer.glyph_positions)

    single = {c: width(c) for c in chars}
    pairs = []
    for left in chars:
        for right in chars:
            kern = width(left + right) - single[left] - single[right]
            if abs(kern) > 4:
                pairs.append((ord(left), ord(right), kern))
    return sorted(pairs)


def face(path: Path, weight: int) -> bytes:
    font = instantiateVariableFont(TTFont(path), {"wght": weight})
    buffer = BytesIO()
    font.save(buffer)
    cmap = font.getBestCmap()
    chars = "".join(sorted(c for c in set(CHARS) if ord(c) in cmap))
    missing = sorted(set(CHARS) - set(chars))
    if missing:
        print(f"{path.name} lacks {''.join(missing)}", file=sys.stderr)
    glyphs = bytearray()
    data = bytearray()
    for c in chars:
        name = cmap[ord(c)]
        glyphs += struct.pack("<HhI", ord(c), font["hmtx"][name][0], len(data))
        data += outline(font, name)
    pairs = kerning(buffer.getvalue(), chars)
    os2 = font["OS/2"]
    hhea = font["hhea"]
    head = struct.pack(
        "<HhhhhHH",
        font["head"].unitsPerEm,
        hhea.ascent,
        hhea.descent,
        os2.sxHeight,
        os2.sCapHeight,
        len(chars),
        len(pairs),
    )
    kerns = b"".join(struct.pack("<HHh", *pair) for pair in pairs)
    print(f"{path.name} {weight}: {len(chars)} glyphs, {len(pairs)} pairs, {len(data)} bytes")
    return head + bytes(glyphs) + kerns + struct.pack("<I", len(data)) + bytes(data)


def main() -> None:
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    source = Path(sys.argv[1])
    faces = [face(source / name, weight) for name, weight in FACES]
    target = Path(__file__).resolve().parent.parent / "res" / "fonts.bin"
    target.write_bytes(b"GFNT" + struct.pack("<H", len(faces)) + b"".join(faces))
    print(f"{target}: {target.stat().st_size} bytes")


if __name__ == "__main__":
    main()
