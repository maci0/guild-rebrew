"""Checks of the portable parts of the launcher, built with the host's C compiler.

    uv run --no-project --with pytest --with pillow pytest launcher/tests/test_portable.py

They need gcc or clang with the address sanitizer and GNU ld.
"""

import io
import itertools
import math
import random
import shutil
import subprocess
from dataclasses import dataclass
from pathlib import Path

import pytest
from PIL import Image, ImageDraw

LAUNCHER = Path(__file__).resolve().parent.parent
WINDOWS = {"launcher.c", "games.c", "config.c", "patch.c", "speaker.c", "ftol.c"}
WRAPPED = ("text_draw", "text_draw_fit", "text_block", "image_hides_back")
SEAL = (604.0, 602.0, 84.0)
SHEET = (112.0, 606.0)  # where text may stand on the charter
LANGUAGES = ("English", "German")
PAGES = ("play", "fixes", "settings", "games")


@pytest.fixture(scope="session")
def probe(tmp_path_factory: pytest.TempPathFactory) -> Path:
    compiler = shutil.which("gcc") or shutil.which("clang")
    if compiler is None:
        pytest.skip("no C compiler")
    out = tmp_path_factory.mktemp("probe") / "probe"
    sources = [p for p in sorted((LAUNCHER / "src").glob("*.c")) if p.name not in WINDOWS]
    wrap = ",".join(f"--wrap={name}" for name in WRAPPED)
    subprocess.run(
        [
            compiler,
            *("-std=gnu89", "-Wall", "-Wextra", "-Werror", "-O1", "-g"),
            *("-fsanitize=address,undefined", "-fno-sanitize-recover=all", f"-Wl,{wrap}"),
            LAUNCHER / "tests" / "probe.c",
            *sources,
            *("-lm", "-o", out),
        ],
        check=True,
        timeout=120,
    )
    return out


def run(probe: Path, *args: str | Path) -> bytes:
    return subprocess.run(
        [probe, *args],
        cwd=LAUNCHER,
        env={"ASAN_OPTIONS": "detect_leaks=0"},
        check=True,
        capture_output=True,
        timeout=120,
    ).stdout


def test_town_clicks_change_each_target_without_starting_the_game(probe: Path) -> None:
    idle = run(probe, "town", "0").splitlines()
    clicked = run(probe, "town", "1").splitlines()
    assert len(idle) == len(clicked) == 14
    assert all(a != b for a, b in zip(idle, clicked, strict=True))


def test_comet_crown_and_dragon_breath(probe: Path) -> None:
    idle = run(probe, "sky", "0").splitlines()
    clicked = run(probe, "sky", "1").splitlines()
    assert len(idle) == len(clicked) == 2
    assert all(a != b for a, b in zip(idle, clicked, strict=True))


def test_neighboring_candles_and_golden_fish(probe: Path) -> None:
    idle = run(probe, "secrets", "0").splitlines()
    clicked = run(probe, "secrets", "1").splitlines()
    assert len(idle) == len(clicked) == 2
    assert all(a != b for a, b in zip(idle, clicked, strict=True))


def test_subframe_steps_advance_the_town_clock(probe: Path) -> None:
    run(probe, "clock")


@pytest.mark.parametrize("rain", ["0", "1"])
def test_wakes_follow_elapsed_time_and_splashes_are_immediate(probe: Path, rain: str) -> None:
    reference = run(probe, "wakes", "60", rain)
    first, paused, splash = reference.splitlines()
    assert first == paused != splash
    for rate in ("10", "30", "120", "500", "100000"):
        assert run(probe, "wakes", rate, rain) == reference


def test_previous_frame_survives_the_first_land_pass(probe: Path) -> None:
    run(probe, "present")


def test_candle_matches_lighting_after_composition(probe: Path) -> None:
    run(probe, "candle")


def test_finished_bands_match_the_scene_with_and_without_the_lens(probe: Path) -> None:
    run(probe, "bands")


def test_winter_night_aurora_stays_in_bounds(probe: Path) -> None:
    run(probe, "frames", "2", "23", "3")


def test_weather_tracks_season_parallax_time_and_rain(probe: Path) -> None:
    frames = run(probe, "weather").splitlines()
    clear, snow, shifted, later, storm, dry, summer = frames[:7]
    petals, leaves, drizzle, storm_again, snow_again = frames[7:12]
    assert len({clear, snow, shifted, later, storm, petals, leaves, drizzle}) == 8
    assert dry == later
    assert summer == clear
    assert storm_again == storm
    assert snow_again == snow
    # The nearest float to 67/520 lies just below the next drop.
    below, boundary, above = frames[12:]
    assert below == boundary != above


def test_moving_cloud_shadows_match_full_relighting(probe: Path) -> None:
    run(probe, "shadows")


def test_sail_tracks_the_seal_and_furls_reversibly(probe: Path) -> None:
    original, changed, restored, rising, raised, falling, down = run(probe, "sail").splitlines()
    assert len({original, rising, raised}) == 3
    assert rising == falling
    assert down == original
    assert changed != original
    assert restored == original


# ---- Layout ----


@dataclass(frozen=True)
class Text:
    kind: str
    x0: float
    y0: float
    x1: float
    y1: float
    text: str


@dataclass
class Shown:
    name: str
    texts: list[Text]


@pytest.fixture(scope="session")
def pages(probe: Path) -> list[Shown]:
    out: list[Shown] = []
    for line in run(probe, "layout").decode().splitlines():
        kind, *rest = line.split("\t")
        if kind == "page":
            language, page, games, scroll = (int(v) for v in rest)
            name = f"{LANGUAGES[language]} {PAGES[page]}, {games} games, scrolled {scroll}"
            out.append(Shown(name, []))
            continue
        x0, y0, x1, y1, cx0, cy0, cx1, cy1 = (float(v) for v in rest[:8])
        x0, y0, x1, y1 = max(x0, cx0), max(y0, cy0), min(x1, cx1), min(y1, cy1)
        text = Text(kind, x0, y0, x1, y1, rest[8])
        if x1 - x0 > 1 and y1 - y0 > 1 and text.text and text not in out[-1].texts:
            out[-1].texts.append(text)
    return out


def test_every_page_was_drawn(pages: list[Shown]) -> None:
    assert len(pages) == 2 * (4 + 4 * 8 + 2 + 4)
    assert all(len(page.texts) > 8 for page in pages)


def test_texts_do_not_collide(pages: list[Shown]) -> None:
    wrong = [
        f"{page.name}: {a.text!r} and {b.text!r}"
        for page in pages
        for a, b in itertools.combinations(page.texts, 2)
        if a.text != b.text
        and min(a.x1, b.x1) - max(a.x0, b.x0) > 1
        and min(a.y1, b.y1) - max(a.y0, b.y0) > 1
    ]
    assert not wrong, "\n".join(wrong)


def test_texts_stay_on_the_charter(pages: list[Shown]) -> None:
    wrong = [
        f"{page.name}: {t.text!r} at {t.x0:.0f} to {t.x1:.0f}"
        for page in pages
        for t in page.texts
        if t.x0 < 640 and not SHEET[0] <= t.x0 < t.x1 <= SHEET[1]
    ]
    assert not wrong, "\n".join(wrong)


def test_the_seal_covers_no_text(pages: list[Shown]) -> None:
    x, y, r = SEAL
    wrong = [
        f"{page.name}: {t.text!r}"
        for page in pages
        for t in page.texts
        if t.kind != "b"  # a block is as wide as its longest line may be
        and math.hypot(max(t.x0 - x, 0, x - t.x1), max(t.y0 - y, 0, y - t.y1)) < r * 0.96
    ]
    assert not wrong, "\n".join(wrong)


def test_only_folders_are_cut(pages: list[Shown]) -> None:
    wrong = {t.text for page in pages for t in page.texts if t.kind == "c" and ":\\" not in t.text}
    assert not wrong, "\n".join(sorted(wrong))


# ---- Drawing ----


def test_fast_blending_equals_its_formula(probe: Path) -> None:
    assert int(run(probe, "blend")) == 0


def picture(mode: str, size: tuple[int, int]) -> Image.Image:
    rng = random.Random(1400)
    im = Image.linear_gradient("L").resize(size).convert(mode)
    draw = ImageDraw.Draw(im)
    for _ in range(12):
        x, y = rng.randrange(size[0]), rng.randrange(size[1])
        ink = rng.randrange(256) if mode == "L" else tuple(rng.randrange(256) for _ in range(3))
        draw.ellipse((x - 15, y - 9, x + 15, y + 9), fill=ink)
    return im


@pytest.mark.parametrize("mode", ["L", "RGB"])
@pytest.mark.parametrize("size", [(8, 8), (97, 61), (160, 128)])
@pytest.mark.parametrize("quality", [60, 92])
def test_jpeg_reader(
    probe: Path, tmp_path: Path, mode: str, size: tuple[int, int], quality: int
) -> None:
    file = tmp_path / "a.jpg"
    picture(mode, size).save(file, quality=quality, subsampling=0)
    head, _, data = run(probe, "jpeg", file, "0").partition(b"\n")
    assert head.split() == [str(v).encode() for v in (*size, len(mode))]
    expected = Image.open(file)
    planes = b"".join(band.tobytes() for band in expected.split())
    assert len(planes) == len(data)
    apart = [abs(a - b) for a, b in zip(planes, data, strict=True)]
    assert max(apart) <= 4
    assert sum(apart) / len(apart) < 0.7


def test_jpeg_reader_at_half_size(probe: Path, tmp_path: Path) -> None:
    file = tmp_path / "a.jpg"
    picture("L", (160, 128)).save(file, quality=92)
    head, _, data = run(probe, "jpeg", file, "1").partition(b"\n")
    assert head == b"80 64 1"
    expected = Image.open(file).resize((80, 64), Image.Resampling.BOX).tobytes()
    assert sum(abs(a - b) for a, b in zip(expected, data, strict=True)) / len(data) < 2


def test_jpeg_reader_survives_damage(probe: Path, tmp_path: Path) -> None:
    rng = random.Random(1402)
    good = io.BytesIO()
    picture("RGB", (97, 61)).save(good, "JPEG", quality=80, subsampling=0)
    whole = good.getvalue()
    for i in range(60):
        data = bytearray(whole if i % 3 else whole[: rng.randrange(len(whole))])
        for _ in range(rng.randrange(1, 9) if data else 0):
            data[rng.randrange(len(data))] = rng.randrange(256)
        file = tmp_path / f"{i}.jpg"
        file.write_bytes(data)
        result = subprocess.run(
            [probe, "jpeg", file, "0"],
            env={"ASAN_OPTIONS": "detect_leaks=0"},
            capture_output=True,
            check=False,
            timeout=20,
        )
        assert result.returncode == 0, f"{i}: {result.stderr.decode(errors='replace')[:600]}"


# ---- Sound ----


def test_sounds_are_heard_and_do_not_clip(probe: Path) -> None:
    lines = [line.split("\t") for line in run(probe, "sound").decode().splitlines()]
    level = {name: float(value) for name, value in lines}
    assert level.pop("silence") == 0
    assert level.pop("after") == 0
    assert level.pop("all") < 0.99
    assert len(level) > 20
    assert min(level.values()) > 0.03
    assert max(level.values()) < 0.7
