"""Checks of launcher/fixes/fixes.toml against the four Gold clients.

The static tests compare bytes and decode them with capstone. The behaviour tests
run the original and the patched function in unicorn with stubbed callees and
show the bug before and the fix after:

    uv run --with unicorn --with capstone --with pytest pytest launcher/tests/test_fixes.py

The clients are read from $GUILD_ORIGINALS or original/ in the repository. Tests
that need a missing client or package are skipped.
"""

import os
import struct
import sys
from collections.abc import Callable, Iterator
from functools import cache
from pathlib import Path

import pytest

LAUNCHER = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(LAUNCHER / "tools"))

import make_fixes  # noqa: E402

MODULES = make_fixes.MODULES
FILES = {
    "GOLD": "Europa1400Gold.exe",
    "GOLDTL": "Europa1400Gold_TL.exe",
    "GOLDDE": "de/GildeGold.exe",
    "GOLDDETL": "de/GildeGold_TL.exe",
}
FIXES = {fix.id: fix for fix in make_fixes.load_fixes()}
TL_ONLY = {"power-of-two-textures", "season-fade"}

# Addresses in GOLD, GOLDTL, GOLDDE, GOLDDETL. 0: not in that client.
SYMBOLS = {
    "TextureCaps": (0, 0x14CE77C, 0, 0x147367C),
    "_ftol": (0x5DE668, 0x64D228, 0x5DE518, 0x605618),
    "ai_RunStudium": (0x4A1640, 0x4A1080, 0x4A1640, 0x48FAB0),
    "amt_AdjustOfficeHoldersFavor": (0x4EA550, 0x4EC2D0, 0x4EA550, 0x4D8720),
    "ch_ContextCharacters": (0x7603A0, 0x7E4260, 0x7603A0, 0x78C560),
    "cm_AppendPacketFieldDelta": (0x4C3C00, 0x4C4570, 0x4C3C00, 0x4B1F80),
    "cm_RequestChangeBits": (0x4C4A60, 0x4C5420, 0x4C4A60, 0x4B2DE0),
    "cm_RequestTransferCurrencyNoKill": (0x4C4830, 0x4C51A0, 0x4C4830, 0x4B2BB0),
    "cm_SendCopyEntityData": (0x4C4B70, 0x4C5530, 0x4C4B70, 0x4B2EF0),
    "cm_SendSellObjekt": (0x4C4880, 0x4C51F0, 0x4C4880, 0x4B2C00),
    "cm_SendSetHE": (0x4C4C60, 0x4C5620, 0x4C4C60, 0x4B2FE0),
    "cut_FindCombatTarget": (0x4D1F10, 0x4D2F70, 0x4D1F10, 0x4C0260),
    "d2_CreateSurfFlagBit1": (0, 0x67D91C, 0, 0x6280D0),
    "d2_DialogButtonAction": (0xF8A668, 0x100F1DC, 0xF8A668, 0xFB66D4),
    "d2_DialogCloseRequested": (0x6F22A0, 0x774654, 0x6F22A0, 0x71D770),
    "d2_IconTable": (0, 0x1015EC0, 0, 0xFBB320),
    "d2_LoadForm": (0x4741E0, 0x470820, 0x4741F0, 0x463D60),
    "d2_LobbyLocalPlayerEntry": (0x6F5E78, 0x779CB8, 0x6F5E78, 0x722038),
    "d2_Open": (0x473C00, 0x4700A0, 0x473C10, 0x4635E0),
    "d2_ProgressOverlayGaugeId": (0, 0x6A2BDC, 0, 0x64D114),
    "d2_QuickChatFormId": (0x623ED0, 0x6A2C20, 0x623EC8, 0x64D158),
    "d2_QuickChatLastTick": (0x623ECC, 0x6A2C1C, 0x623EC4, 0x64D154),
    "d2_RefreshNetLobbyChatLog": (0x58BB50, 0x5941E0, 0x58BA70, 0x579CA0),
    "d2_RunAlchemistryWorkshopDialog": (0x57D250, 0x585910, 0x57CF90, 0x56B5D0),
    "d2_RunBlutracheDialog": (0x5D8DE0, 0x5E5A50, 0x5D8C90, 0x5C6D10),
    "d2_RunDivorceAction": (0x5C9040, 0x5D52D0, 0x5C8EF0, 0x5B6B30),
    "d2_RunGebaeudeOptionenDialog": (0x5B8640, 0x5C3F10, 0x5B84F0, 0x5A6350),
    "d2_RunPauseOptionsMenu": (0x5D78C0, 0x5E43F0, 0x5D7770, 0x5C5800),
    "d2_RunPlayerStammtischDialog": (0x598EA0, 0x5A2080, 0x598DC0, 0x586F00),
    "d2_RunSeance": (0x585C80, 0x58E220, 0x5859C0, 0x573EE0),
    "d2_ShowCombatEndCutscene": (0x4D4D70, 0x4D6170, 0x4D4D70, 0x4C30C0),
    "d2_ShowLoanDialog": (0x59B2B0, 0x5A4490, 0x59B160, 0x5891A0),
    "d2_StartScreenFade": (0x4767C0, 0x4730C0, 0x4767D0, 0x4660D0),
    "d2_SweepFadeOverlays": (0, 0x473320, 0, 0x466330),
    "d2_UpdateProgressOverlay": (0x521C50, 0x526BF0, 0x521C10, 0x50FEA0),
    "d2_UpdateQuickChatOverlay": (0x530130, 0x536B10, 0x530100, 0x51E4D0),
    "d3snd_QueueSound": (0x4C27D0, 0x4C30A0, 0x4C27D0, 0x4B0B50),
    "d3snd_SoundEnabled": (0x6F257C, 0x774934, 0x6F257C, 0x71DA54),
    "gm_ActiveTownIndex": (0x6F1BC5, 0x773D75, 0x6F1BC5, 0x71D095),
    "gm_AdjustGebaeudeCondition": (0x50CAD0, 0x50FF70, 0x50CAD0, 0x4FAC40),
    "gm_ApplyRandomAffliction": (0x5056A0, 0x5086F0, 0x5056A0, 0x4F3870),
    "gm_CalcEntityFlatDistance": (0x4CE1B0, 0x4CEFB0, 0x4CE1B0, 0x4BC510),
    "gm_CheckEntityStock": (0x521070, 0x526010, 0x521040, 0x50F2D0),
    "gm_ClockTimestampNow": (0x770AE0, 0x7F4C00, 0x770AE0, 0x79CCA0),
    "gm_DamageRandomBuilding": (0x4BA620, 0x4BA9F0, 0x4BA630, 0x4A8A90),
    "gm_EntitiesDifferByOwnerPtr": (0x4CE270, 0x4CF0F0, 0x4CE270, 0x4BC5D0),
    "gm_EntityKinds": (0x770B82, 0x7F4CA2, 0x770B82, 0x79CD42),
    "gm_GameTicks": (0x6333CC, 0x6B7FAC, 0x6333CC, 0x6612CC),
    "gm_GetBuildingTypeCategory": (0x501D80, 0x504BD0, 0x501D80, 0x4EFF50),
    "gm_GetEntityHealthRatio": (0x4FC8E0, 0x4FF040, 0x4FC8E0, 0x4EAAC0),
    "gm_GetEquippedCombatGear": (0x4CDA50, 0x4CE610, 0x4CDA50, 0x4BBDB0),
    "gm_GetJusticeRating": (0x4F9EC0, 0x4FC520, 0x4F9EC0, 0x4E8090),
    "gm_GetKindRecord": (0x5051D0, 0x508220, 0x5051D0, 0x4F33A0),
    "gm_GetLawEntry": (0x4F2720, 0x4F4830, 0x4F2720, 0x4E08F0),
    "gm_GetMsgField": (0x50AAF0, 0x50DF70, 0x50AAF0, 0x4F8CC0),
    "gm_GetSeason": (0x4FE350, 0x500E20, 0x4FE350, 0x4EC530),
    "gm_GetStorageSlotCapacity": (0x50AB50, 0x50DFD0, 0x50AB50, 0x4F8D20),
    "gm_InWorldHud": (0x6F25AC, 0x774964, 0x6F25AC, 0x71DA84),
    "gm_LocalPlayerSlot": (0x6F25B8, 0x774970, 0x6F25B8, 0x71DA90),
    "gm_LookupEntityRecordById": (0x505DF0, 0x508E40, 0x505DF0, 0x4F3FC0),
    "gm_QueryEntities": (0x4FFE90, 0x502CD0, 0x4FFE90, 0x4EE060),
    "gm_RandomMod": (0x42EC00, 0x42E410, 0x42EC00, 0x427EF0),
    "gm_StartFilteredEntitySearch": (0x501190, 0x503FE0, 0x501190, 0x4EF360),
    "he_ApplyZigeunerFavorPenalty": (0x573AE0, 0x57C020, 0x573820, 0x561E50),
    "he_FreeAction": (0x53E450, 0x546190, 0x53E1F0, 0x52C810),
    "he_RunHandelsrouteTrade": (0x56AC00, 0x572FF0, 0x56A960, 0x558F70),
    "he_RunSchutzgeldDialog": (0x54B0B0, 0x553110, 0x54AE60, 0x5394C0),
    "he_StartAction0x2e": (0x543260, 0x54B150, 0x543020, 0x531610),
    "he_TransportStadtStadt": (0x555DB0, 0x55DF80, 0x555B60, 0x544190),
    "io_AppendText": (0x515990, 0x519190, 0x515960, 0x503C00),
    "io_FormatTextBuffer": (0x517700, 0x51AF00, 0x5176D0, 0x505970),
    "lb_GetFirstChatRecord": (0x4CD480, 0x4CE000, 0x4CD480, 0x4BB7E0),
    "lb_GetNextChatRecord": (0x4CD4C0, 0x4CE040, 0x4CD4C0, 0x4BB820),
    "m_alloc": (0x4223C0, 0x41DB70, 0x4223C0, 0x41B660),
    "main_RunFrameLoop": (0x5309D0, 0x5373E0, 0x5309A0, 0x51ED60),
    "msx_ApplyAudioSettings": (0x5D6060, 0x5E2590, 0x5D5F10, 0x5C3AF0),
    "msx_AudioVolumeSettings": (0x6F3600, 0x7766A0, 0x6F3600, 0x71F7C0),
    "msx_FindGroupByKey": (0x4C1FC0, 0x4C2820, 0x4C1FC0, 0x4B0340),
    "msx_LastMusicSeason": (0x6F0CB4, 0x772E64, 0x6F0CB4, 0x71C184),
    "msx_MusicFrequency": (0x602D48, 0x6819B0, 0x602D68, 0x62C000),
    "msx_SetAmbientVolume": (0x423A50, 0x41FD30, 0x423A50, 0x41CD40),
    "msx_StopOutdoorTrackOnSeason": (0x4C2000, 0x4C2860, 0x4C2000, 0x4B0380),
    "sb_CheckVoicePlaying": (0x426F20, 0x423460, 0x426F20, 0x420210),
    "sbs_IsReady": (0x4273C0, 0x425970, 0x4273C0, 0x4206B0),
    "sprintf": (0x5DE7A2, 0x64D41A, 0x5DE652, 0x60580A),
}
NAMES = [{row[k]: name for name, row in SYMBOLS.items() if row[k]} for k in range(4)]


def originals() -> Path:
    """Return the folder that holds the clients."""
    return Path(os.environ.get("GUILD_ORIGINALS") or LAUNCHER.parent / "original")


class Image:
    """Sections of one client at their load addresses."""

    def __init__(self, path: Path) -> None:
        """Read the PE headers without a PE library."""
        self.raw = path.read_bytes()
        pe = struct.unpack_from("<I", self.raw, 0x3C)[0]
        assert self.raw[pe : pe + 4] == b"PE\0\0"
        count, optional = struct.unpack_from("<H12xH", self.raw, pe + 6)
        self.characteristics = struct.unpack_from("<H", self.raw, pe + 22)[0]
        self.base, self.size = struct.unpack_from("<I24xI", self.raw, pe + 24 + 28)
        self.memory = bytearray(self.size)
        self.sections: list[tuple[int, int]] = []
        for n in range(count):
            header = pe + 24 + optional + 40 * n
            size, rva, raw_size, raw = struct.unpack_from("<4I", self.raw, header + 8)
            self.memory[rva : rva + raw_size] = self.raw[raw : raw + raw_size]
            self.sections.append((self.base + rva, size))

    def read(self, address: int, length: int) -> bytes:
        """Return the bytes the loader puts at an address."""
        start = address - self.base
        return bytes(self.memory[start : start + length])


@cache
def image(module: str) -> Image:
    """Load a client once, or skip the test."""
    path = originals() / FILES[module]
    if not path.is_file():
        pytest.skip(f"{path} is missing")
    return Image(path)


def spans() -> Iterator[tuple[str, int, make_fixes.Patch]]:
    """List every span with its fix and position."""
    for fix in FIXES.values():
        for module in MODULES:
            for n, patch in enumerate(fix.spans(module)):
                yield fix.id, n, patch


SPANS = [pytest.param(p, id=f"{f}-{p.module}-{n}") for f, n, p in spans()]


def decode(code: bytes, address: int) -> list[tuple[int, int, str, str]]:
    """Return address, size, mnemonic and operands of each instruction."""
    capstone = pytest.importorskip("capstone")
    engine = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    return list(engine.disasm_lite(code, address))


@cache
def function_code(module: str, address: int) -> list[tuple[int, int, str, str]]:
    """Decode from a function start past its last patched span."""
    end = max(p.va + len(p.old) for _, _, p in spans() if p.module == module)
    return decode(image(module).read(address, min(0x1800, end - address + 0x400)), address)


# --- fixes.toml and the generated table ---


def test_table_is_current() -> None:
    assert make_fixes.stale(list(FIXES.values())) == []


def test_bits_are_dense() -> None:
    assert sorted(f.bit for f in FIXES.values()) == list(range(len(FIXES)))


@pytest.mark.parametrize("fix", FIXES.values(), ids=FIXES)
def test_modules(fix: make_fixes.Fix) -> None:
    """Every client has the fix unless the bug is not there."""
    want = {"GOLDTL", "GOLDDETL"} if fix.id in TL_ONLY else set(MODULES)
    assert {p.module for p in fix.patches} == want
    assert len({len(fix.spans(m)) for m in want}) == 1


@pytest.mark.parametrize("fix", FIXES.values(), ids=FIXES)
def test_texts(fix: make_fixes.Fix) -> None:
    for text in (*fix.title, *fix.text):
        assert not set(text) & set("\u2013\u2014!")
        text.encode("cp1252")
    assert all(text.endswith(".") for text in fix.text)


def test_c_string_escapes() -> None:
    assert make_fixes.c_string('\u00fc1"\\?') == '"\\303\\2741\\042\\134\\077"'


@pytest.mark.parametrize(
    ("old", "new", "problem"),
    [
        ('old = "7657"', 'old = "76"', "same length"),
        ('new = "7e57"', 'new = "7657"', "are equal"),
        ("bit = 1\n", "bit = 0\n", "duplicate bit"),
        ('kind = "comfort"', 'kind = "cheat"', "kind must be"),
        ("va = 0x4F9F50", "va = 0x4F9F48", "overlap"),
        ("default = true", "default = 1", "default must be"),
    ],
)
def test_bad_input_is_refused(tmp_path: Path, old: str, new: str, problem: str) -> None:
    text = make_fixes.SOURCE.read_text(encoding="utf-8")
    assert old in text
    path = tmp_path / "fixes.toml"
    path.write_text(text.replace(old, new, 1), encoding="utf-8")
    with pytest.raises(make_fixes.FixError, match=problem):
        make_fixes.load_fixes(path)


# --- bytes in the clients ---


@pytest.mark.parametrize("module", MODULES)
def test_fixed_load_address(module: str) -> None:
    """Without relocations the EXE always loads at its preferred base."""
    assert image(module).base == 0x400000
    assert image(module).characteristics & 1


@pytest.mark.parametrize("patch", SPANS)
def test_expected_bytes(patch: make_fixes.Patch) -> None:
    client = image(patch.module)
    assert client.read(patch.va, len(patch.old)) == patch.old
    start, size = client.sections[0]
    assert start <= patch.va < start + size


@pytest.mark.parametrize("patch", SPANS)
def test_whole_instructions(patch: make_fixes.Patch) -> None:
    """Both sides decode completely, and no jump lands inside the span."""
    for code in (patch.old, patch.new):
        assert sum(size for _, size, _, _ in decode(code, patch.va)) == len(code)
    row = SYMBOLS[patch.function][MODULES.index(patch.module)]
    code = function_code(patch.module, row)
    starts = {address for address, _, _, _ in code}
    assert {patch.va, patch.va + len(patch.old)} <= starts
    inside = range(patch.va + 1, patch.va + len(patch.old))
    for address, _, mnemonic, operands in code:
        if mnemonic[0] == "j" and operands.startswith("0x") and address not in inside:
            assert address == patch.va or int(operands, 16) not in inside


@pytest.mark.parametrize("patch", SPANS)
def test_branches_stay_in_code(patch: make_fixes.Patch) -> None:
    """New jumps reach an instruction, new calls reach a function the client calls."""
    row = SYMBOLS[patch.function][MODULES.index(patch.module)]
    starts = {address for address, _, _, _ in function_code(patch.module, row)}
    starts -= set(range(patch.va, patch.va + len(patch.old)))
    new = decode(patch.new, patch.va)
    starts |= {address for address, _, _, _ in new}
    known = {int(o, 16) for _, _, m, o in decode(patch.old, patch.va) if m == "call"}
    known.add(SYMBOLS["msx_ApplyAudioSettings"][MODULES.index(patch.module)])
    for _, _, mnemonic, operands in new:
        if operands.startswith("0x") and mnemonic[0] == "j":
            assert int(operands, 16) in starts
        elif mnemonic == "call":
            assert int(operands, 16) in known


# --- behaviour ---

STACK = 0x0F000000
HEAP = 0x0E000000
AREA = 0x100000
STOP = HEAP + AREA - 0x100
FLOAT = STOP + 0x20
REGISTERS = ("eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi")

Stub = int | float | Callable[..., int | float | None] | None


class CrashError(Exception):
    """The emulated code faulted."""


class HangError(Exception):
    """The emulated code ran into its instruction limit."""


class Machine:
    """One client in unicorn. Calls that leave the tested functions hit stubs."""

    def __init__(self, module: str, fix_id: str, *, patched: bool) -> None:
        """Map the client and apply the fix when asked."""
        self.uc = pytest.importorskip("unicorn")
        self.x86 = pytest.importorskip("unicorn.x86_const")
        self.index = MODULES.index(module)
        self.fix = FIXES[fix_id].spans(module)
        client = image(module)
        self.cpu = self.uc.Uc(self.uc.UC_ARCH_X86, self.uc.UC_MODE_32)
        self.cpu.mem_map(client.base, (client.size + 0xFFF) & ~0xFFF)
        self.cpu.mem_write(client.base, bytes(client.memory))
        self.cpu.mem_map(STACK, AREA)
        self.cpu.mem_map(HEAP, AREA)
        if patched:
            for patch in self.fix:
                self.cpu.mem_write(patch.va, patch.new)
        self.stubs: dict[str, Stub] = {}
        self.log: list[tuple[str, tuple[int, ...]]] = []
        self.own: list[tuple[int, int]] = []
        self.until: tuple[int, ...] = ()
        self.next_block = HEAP
        self.esp = STACK + AREA - 0x4000
        self.error: Exception | None = None
        self.cpu.hook_add(self.uc.UC_HOOK_CODE, self._step)
        self.cpu.hook_add(self.uc.UC_HOOK_INTR, self._trap)

    def symbol(self, name: str) -> int:
        """Return the address of a named function or global."""
        return SYMBOLS[name][self.index]

    def put(self, where: int | str, *values: int) -> None:
        """Write 32-bit values."""
        address = self.symbol(where) if isinstance(where, str) else where
        data = b"".join(struct.pack("<I", v & 0xFFFFFFFF) for v in values)
        self.cpu.mem_write(address, data)

    def poke(self, where: int | str, data: bytes) -> None:
        """Write raw bytes."""
        address = self.symbol(where) if isinstance(where, str) else where
        self.cpu.mem_write(address, data)

    def get(self, where: int | str) -> int:
        """Read a signed 32-bit value."""
        address = self.symbol(where) if isinstance(where, str) else where
        return struct.unpack("<i", self.cpu.mem_read(address, 4))[0]

    def text(self, address: int) -> str:
        """Read a zero-terminated string."""
        return bytes(self.cpu.mem_read(address, 0x100)).split(b"\0")[0].decode("latin-1")

    def block(self, size: int = 0x400) -> int:
        """Reserve zeroed memory."""
        self.next_block += size
        return self.next_block - size

    def reg(self, name: str) -> int:
        """Read a register."""
        return self.cpu.reg_read(getattr(self.x86, f"UC_X86_REG_{name.upper()}"))

    def set(self, **registers: int) -> None:
        """Write registers."""
        for name, value in registers.items():
            constant = getattr(self.x86, f"UC_X86_REG_{name.upper()}")
            self.cpu.reg_write(constant, value & 0xFFFFFFFF)

    def calls(self, name: str) -> list[tuple[int, ...]]:
        """Return the arguments of every stubbed call to a function."""
        return [arguments for called, arguments in self.log if called == name]

    def _trap(self, _cpu: object, number: int, _data: object) -> None:
        self.error = CrashError(f"interrupt {number}")
        self.cpu.emu_stop()

    def _step(self, _cpu: object, address: int, _size: int, _data: object) -> None:
        if address in self.until or address == STOP:
            self.cpu.emu_stop()
            return
        if any(start <= address < end for start, end in self.own) or address >= HEAP:
            return
        name = NAMES[self.index].get(address, hex(address))
        esp = self.reg("esp")
        back, *stack = struct.unpack("<9I", self.cpu.mem_read(esp, 36))
        signed = tuple(v - (1 << 32) if v >> 31 else v for v in stack)
        self.log.append((name, signed))
        if name in self.until_calls:
            self.cpu.emu_stop()
            return
        stub = self.stubs.get(name, 0)
        try:
            value = stub if stub is None or isinstance(stub, int | float) else stub(*signed)
        except HangError as error:
            self.error = error
            self.cpu.emu_stop()
            return
        if isinstance(value, float):
            self.cpu.mem_write(FLOAT, struct.pack("<d", value))
            self.set(eip=FLOAT + 0x10)
            return
        self.set(eax=value or 0, ecx=0xCCCCCCCC, edx=0xCCCCCCCC)
        self.set(esp=esp + 4, eip=back)

    until_calls: tuple[str, ...] = ()

    def _raise(self) -> None:
        if self.error:
            raise self.error

    def run(
        self,
        start: int,
        own: list[tuple[int, int]],
        until: tuple[int, ...] = (),
        until_calls: tuple[str, ...] = (),
    ) -> None:
        """Run until an address, a stubbed call, or STOP."""
        self.own, self.until, self.until_calls = own, until, until_calls
        self.error = None
        # fld qword [FLOAT]; ret
        self.cpu.mem_write(FLOAT + 0x10, b"\xdd\x05" + struct.pack("<I", FLOAT) + b"\xc3")
        limit = 400_000
        try:
            self.cpu.emu_start(start, STOP + 4, count=limit)
        except self.uc.UcError as error:
            raise CrashError(str(error)) from error
        self._raise()
        end = self.reg("eip")
        if end != STOP and end not in until and not until_calls:
            message = f"stopped at {end:#x}"
            raise HangError(message)

    def call(self, name: str, *arguments: int, real: tuple[str, ...] = ()) -> int:
        """Call a function of the client and return eax."""
        self.set(esp=self.esp, ebp=0, ebx=0, esi=0, edi=0)
        self.put(self.esp, STOP, *arguments)
        own = [self.extent(n) for n in (name, *real)]
        self.run(self.symbol(name), own)
        assert self.reg("esp") == self.esp + 4
        return self.reg("eax")

    def extent(self, name: str) -> tuple[int, int]:
        """Return the address range of a tested function."""
        start = self.symbol(name)
        return start, start + SIZES[name][self.index]

    def st0(self) -> float:
        """Pop the x87 result of the last call."""
        code = b"\xdd\x1d" + struct.pack("<I", FLOAT + 8)
        self.cpu.mem_write(STOP + 0x10, code)
        self.own, self.until = [], ()
        self.cpu.emu_start(STOP + 0x10, STOP + 0x10 + len(code))
        return struct.unpack("<d", self.cpu.mem_read(FLOAT + 8, 8))[0]


SIZES = {
    "_ftol": (39, 39, 39, 39),
    "ai_RunStudium": (176, 176, 176, 176),
    "cut_FindCombatTarget": (241, 241, 241, 241),
    "d2_Open": (1414, 1828, 1414, 1828),
    "d2_RefreshNetLobbyChatLog": (348, 340, 348, 340),
    "d2_RunAlchemistryWorkshopDialog": (3264, 3288, 3264, 3288),
    "d2_RunBlutracheDialog": (1103, 1103, 1103, 1103),
    "d2_RunDivorceAction": (927, 928, 927, 928),
    "d2_RunGebaeudeOptionenDialog": (2768, 2768, 2768, 2768),
    "d2_RunPauseOptionsMenu": (1061, 1061, 1061, 1061),
    "d2_RunPlayerStammtischDialog": (1152, 1152, 1152, 1152),
    "d2_RunSeance": (638, 638, 638, 638),
    "d2_ShowCombatEndCutscene": (4915, 4923, 4915, 4923),
    "d2_ShowLoanDialog": (1224, 1225, 1224, 1225),
    "d2_StartScreenFade": (137, 137, 137, 137),
    "d2_SweepFadeOverlays": (0, 52, 0, 52),
    "d2_UpdateProgressOverlay": (607, 435, 607, 435),
    "d2_UpdateQuickChatOverlay": (156, 156, 156, 156),
    "gm_ApplyRandomAffliction": (413, 413, 413, 413),
    "gm_DamageRandomBuilding": (524, 524, 524, 524),
    "gm_GetJusticeRating": (154, 154, 154, 154),
    "he_ApplyZigeunerFavorPenalty": (333, 333, 333, 333),
    "he_RunHandelsrouteTrade": (2583, 2583, 2583, 2583),
    "he_RunSchutzgeldDialog": (773, 774, 773, 774),
    "he_StartAction0x2e": (339, 339, 339, 339),
    "he_TransportStadtStadt": (1304, 1304, 1304, 1304),
    "msx_ApplyAudioSettings": (184, 184, 184, 184),
    "msx_StopOutdoorTrackOnSeason": (1008, 1008, 1008, 1008),
}

Make = Callable[..., Machine]


def on(fix_id: str) -> Callable[[Callable[..., None]], Callable[..., None]]:
    """Run a behaviour test for every client that has the fix."""
    modules = [m for m in MODULES if FIXES[fix_id].spans(m)]
    TESTED.add(fix_id)

    def wrap(test: Callable[..., None]) -> Callable[..., None]:
        def make(module: str) -> Make:
            return lambda patched: Machine(module, fix_id, patched=patched)

        return pytest.mark.parametrize("make", [make(m) for m in modules], ids=modules)(test)

    return wrap


TESTED: set[str] = set()


def test_every_fix_has_a_behaviour_test() -> None:
    assert set(FIXES) == TESTED


def pieces(m: Machine) -> tuple[make_fixes.Patch, list[tuple[int, int]]]:
    """Return the first span and the range of its function, for tests of a fragment."""
    return m.fix[0], [m.extent(m.fix[0].function)]


@on("quick-chat-start")
def test_quick_chat_start(make: Make) -> None:
    def shown(patched: bool, now: int, last: int) -> bool:
        m = make(patched)
        m.put("gm_GameTicks", now)
        m.put("d2_QuickChatLastTick", last)
        m.put("d2_QuickChatFormId", -1)
        m.stubs["d2_LoadForm"] = 5
        m.call("d2_UpdateQuickChatOverlay")
        return bool(m.calls("io_AppendText"))

    assert not shown(False, 100, 90)
    assert shown(True, 100, 90)
    for patched in (False, True):
        assert shown(patched, 5000, 4900)
        assert not shown(patched, 5000, 100)
        assert not shown(patched, 100, -1)


@on("justice-last-law")
def test_justice_last_law(make: Make) -> None:
    weights = (0.3, 0.25, 0.12, 0.1, 0.05, 0.08, 0.1)
    parts = [(1 - (n + 1) / 10) * w for n, w in enumerate(weights)]

    def rating(patched: bool) -> float:
        m = make(patched)

        def law(number: int, out: int, *_: int) -> None:
            m.put(out + 4, 0, 10)
            m.put(out + 0x18, number - 8)

        m.stubs["gm_GetLawEntry"] = law
        m.call("gm_GetJusticeRating")
        return m.st0()

    assert rating(False) == pytest.approx(sum(parts) + parts[-1], abs=1e-6)
    assert rating(True) == pytest.approx(sum(parts), abs=1e-6)


@on("combat-target-score")
@pytest.mark.parametrize("gear", [0, 2])
def test_combat_target_score(make: Make, gear: int) -> None:
    def pick(patched: bool, *enemies: tuple[float, float]) -> int:
        m = make(patched)
        weapon = m.block()
        m.put(weapon + 0x58, gear)
        fighters = [m.block() for _ in enemies]
        for n, fighter in enumerate(fighters):
            holder = m.block()
            m.put(fighter + 8, 1)
            m.put(fighter + 0x184, holder)
            m.put(holder + 0x34, n)
        m.put("ch_ContextCharacters", *fighters)
        m.stubs["gm_GetEquippedCombatGear"] = weapon
        m.stubs["gm_EntitiesDifferByOwnerPtr"] = 1
        m.stubs["gm_CalcEntityFlatDistance"] = lambda _actor, n, *_: enemies[n][0]
        m.stubs["gm_GetEntityHealthRatio"] = lambda f, *_: enemies[fighters.index(f)][1]
        return fighters.index(m.call("cut_FindCombatTarget", m.block()))

    # Scores 50 and 80. The original compares 80 with the first distance, 100.
    assert pick(False, (100.0, 0.5), (80.0, 1.0)) == 1
    assert pick(True, (100.0, 0.5), (80.0, 1.0)) == 0
    assert pick(True, (80.0, 1.0), (100.0, 0.5), (300.0, 0.5)) == 1


@on("stench-curse")
def test_stench_curse(make: Make) -> None:
    def favour(patched: bool) -> int:
        m = make(patched)
        victim = m.block()
        m.poke(victim + 2, b"\1")
        m.stubs["gm_RandomMod"] = lambda n, *_: 0x70003 if n == 16 else 0x70001
        m.call("he_ApplyZigeunerFavorPenalty", m.block(), victim)
        ((target, tier, change, *_),) = m.calls("amt_AdjustOfficeHoldersFavor")
        assert (target, tier) == (victim, 2)
        return change

    assert favour(False) == 23
    assert favour(True) == -23


@on("hair-loss")
@pytest.mark.parametrize(
    ("slot", "before", "after"), [(0, 23, 14), (1, 17, 17), (2, 20, 20), (3, 23, 23)]
)
def test_hair_loss(make: Make, slot: int, before: int, after: int) -> None:
    for patched, shift in ((False, before), (True, after)):
        m = make(patched)
        person = m.block()
        m.put(person + 0x2C, 1)
        rolls = iter((slot, 3))
        stored: list[int] = []

        def kind(_id: int, out: int, *_: int, m: Machine = m) -> int:
            m.put(out + 4, 0x3F800000, 14)
            return 1

        m.stubs["gm_RandomMod"] = lambda *_, rolls=rolls: next(rolls)
        m.stubs["gm_GetKindRecord"] = kind
        m.stubs["cm_AppendPacketFieldDelta"] = lambda *a, m=m, stored=stored: stored.append(
            m.get(a[3])
        )
        assert m.call("gm_ApplyRandomAffliction", person, real=("_ftol",)) == slot + 5
        assert stored == [1 | 3 << shift]


@on("won-carts")
@pytest.mark.parametrize(
    ("half", "down", "before", "after"),
    [(1, 0, 5, 5), (0, 0, 0x200, 0x200), (1, 1, None, 5), (0, 1, None, 5)],
)
def test_won_carts(make: Make, half: int, down: int, before: int | None, after: int | None) -> None:
    for patched, person in ((False, before), (True, after)):
        m = make(patched)
        kinds = m.symbol("gm_EntityKinds")
        for n in range(768):
            m.poke(kinds - 2 + n * 0x21C, struct.pack("<HB", n, 1 if n in (5, 0x200) else 6))
        rolls = iter((0, half, down, 0, 0))
        m.stubs["gm_LookupEntityRecordById"] = m.block()
        m.stubs["gm_StartFilteredEntitySearch"] = m.block()
        m.stubs["gm_GetBuildingTypeCategory"] = 1
        m.stubs["gm_RandomMod"] = lambda *_, rolls=rolls: next(rolls)
        named: list[int] = []
        m.stubs["io_FormatTextBuffer"] = lambda *a, named=named: named.append(a[2])
        result = m.call("gm_DamageRandomBuilding", m.block())
        assert result == (0x400 if person is None else 0)
        assert len(m.calls("cm_SendSellObjekt")) == (person is not None)
        assert named == ([] if person is None else [person])


@on("threat-missing-person")
def test_threat_missing_person(make: Make) -> None:
    clock = bytes(range(1, 15))

    def start(patched: bool, *found: int) -> tuple[Machine, int]:
        m = make(patched)
        action = m.block()
        people = (m.block(), m.block())
        m.put(action + 0x78, 2)
        m.put(action + 0xAC, 0, 1)
        m.poke("gm_ClockTimestampNow", clock)
        m.stubs["gm_LookupEntityRecordById"] = lambda n, *_: people[n] if n in found else 0
        m.call("he_StartAction0x2e", action)
        return m, action

    for found in ((), (0,), (1,)):
        with pytest.raises(CrashError):
            start(False, *found)
        m, action = start(True, *found)
        assert [a[:2] for a in m.calls("cm_SendSetHE")] == [(-1, action)]
        assert bytes(m.cpu.mem_read(action + 0x52, 14)) == clock
    assert start(False, 0, 1)[0].log == start(True, 0, 1)[0].log


@on("conquest-damage")
def test_conquest_damage(make: Make) -> None:
    for roll in (0, 7, 19):
        for patched, change in ((False, 20 - roll), (True, roll - 20)):
            m = make(patched)
            span, own = pieces(m)
            m.set(eax=roll, ebp=0x1234, esp=m.esp)
            m.run(span.va, own, until_calls=("gm_AdjustGebaeudeCondition",))
            assert m.log[-1][1][:2] == (0x1234, change)


@on("spring-music")
def test_spring_music(make: Make) -> None:
    def stops(patched: bool, last: int, now: int) -> bool:
        m = make(patched)
        m.poke("gm_InWorldHud", b"\1")
        m.poke("msx_MusicFrequency", struct.pack("<f", 1.0))
        m.put("msx_LastMusicSeason", last)
        m.stubs["gm_GetSeason"] = now
        m.stubs["msx_FindGroupByKey"] = -1
        m.call("msx_StopOutdoorTrackOnSeason")
        assert m.get("msx_LastMusicSeason") == now
        return bool(m.calls("msx_FindGroupByKey"))

    assert not stops(False, 0, 1)
    assert stops(True, 0, 1)
    assert stops(False, 1, 2)
    assert stops(True, 1, 2)


@on("protection-money-once")
def test_protection_money_once(make: Make) -> None:
    ends = []
    for patched, transfers in ((False, 1), (True, 0)):
        m = make(patched)
        span, own = pieces(m)
        action = m.block()
        m.put(action + 0xB4, 500, 1, -1)
        m.set(esi=action, ebx=m.block(), edi=0x1234, esp=m.esp)
        m.run(span.va, own, until_calls=("he_FreeAction",))
        assert len(m.calls("cm_RequestTransferCurrencyNoKill")) == transfers
        ends.append(([a[0] for a in m.calls("he_FreeAction")], m.reg("esp")))
    assert ends[0] == ends[1]
    assert ends[0][0] == [0x1234]


@on("ai-study-student")
def test_ai_study_student(make: Make) -> None:
    for patched, student in ((False, 0), (True, 77)):
        m = make(patched)
        request, details, person = m.block(), m.block(), m.block()
        m.put(request, 7, 77)
        m.put(details, 14)
        m.put(person + 4, 77)
        m.stubs["gm_LookupEntityRecordById"] = person
        m.call("ai_RunStudium", m.block(), request, details)
        assert [a[0] for a in m.calls("gm_LookupEntityRecordById")] == [student]
        assert len(m.calls("cm_SendCopyEntityData")) == 1


@on("exact-cash")
def test_exact_cash(make: Make) -> None:
    def buys(patched: bool, cash: int) -> bool:
        m = make(patched)
        span, own = pieces(m)
        refused = span.va + 2 + span.old[1]
        m.set(eax=cash, edi=1000, esp=m.esp)
        m.run(span.va - 2, own, until=(span.va + 2, refused))
        return m.reg("eip") == span.va + 2

    assert [buys(False, cash) for cash in (999, 1000, 1001)] == [False, False, True]
    assert [buys(True, cash) for cash in (999, 1000, 1001)] == [False, True, True]


@on("missing-cart")
def test_missing_cart(make: Make) -> None:
    for patched in (False, True):
        m = make(patched)
        span, own = pieces(m)
        action = m.block()
        m.put(action + 0xAC, 55)
        m.set(esi=action, esp=m.esp)
        if patched:
            m.run(span.va, own, until_calls=("gm_QueryEntities",))
            assert m.log[-1][1][:5] == (0, 2, 7, 1, 55)
        else:
            with pytest.raises(CrashError, match="interrupt 3"):
                m.run(span.va, own, until_calls=("gm_QueryEntities",))


@on("power-of-two-textures")
def test_power_of_two_textures(make: Make) -> None:
    def flags(patched: bool, caps: int) -> tuple[bool, bool]:
        m = make(patched)
        span, own = pieces(m)
        m.put("TextureCaps", caps)
        m.set(esp=m.esp)
        m.run(span.va - 0x13, own, until=(span.va + 16,))
        both = m.cpu.mem_read(m.symbol("d2_CreateSurfFlagBit1"), 2)
        return both[0] != 0, both[1] != 0

    assert flags(False, 0) == (False, False)
    assert flags(True, 0) == (True, False)
    assert flags(True, 0x22) == flags(False, 0x22) == (True, True)


@on("seance-without-sound")
def test_seance_without_sound(make: Make) -> None:
    def seance(patched: bool, *, sound: bool, voices: bool) -> list[tuple[str, tuple[int, ...]]]:
        m = make(patched)
        polls: dict[int, int] = {}
        frames = 0

        def frame(*_: int) -> int:
            nonlocal frames
            frames += 1
            if frames > 4000:
                raise HangError
            m.put("gm_GameTicks", frames)
            return int(m.get("d2_DialogCloseRequested") == 0)

        def playing(voice: int, *_: int) -> int:
            polls[voice] = polls.get(voice, 0) + 1
            return -1 if voice and 3 <= polls[voice] <= 6 else 0

        queued = iter(range(1, 9))
        m.put("d3snd_SoundEnabled", int(sound))
        m.stubs["sbs_IsReady"] = 1
        m.stubs["d3snd_QueueSound"] = lambda *_: next(queued) if voices else 0
        m.stubs["sb_CheckVoicePlaying"] = playing
        m.stubs["main_RunFrameLoop"] = frame
        m.call("d2_RunSeance", 0, m.block())
        assert len(m.calls("io_AppendText")) == 8
        return [(n, a[:1]) for n, a in m.log if n != "sbs_IsReady"]

    for sound in (False, True):
        with pytest.raises(HangError):
            seance(False, sound=sound, voices=False)
        assert seance(True, sound=sound, voices=False)
    spoken = seance(False, sound=True, voices=True)
    assert seance(True, sound=True, voices=True) == spoken


@on("lobby-whisper")
def test_lobby_whisper(make: Make) -> None:
    def lines(patched: bool, receiver: int) -> list[str]:
        m = make(patched)
        me, public, private = m.block(), m.block(), m.block()
        m.put(me, 1)
        m.poke(public, b"one")
        m.put(public + 0x68, 2)
        m.poke(private, b"two")
        m.put(private + 0x64, receiver, 2)
        m.put("d2_LobbyLocalPlayerEntry", me)
        following = iter((private, 0))
        out: list[str] = []

        def fmt(buffer: int, _format: int, _colour: int, text: int, *_: int) -> None:
            m.poke(buffer, m.text(text - 0x40).encode() + b"\0")

        m.stubs["lb_GetFirstChatRecord"] = public
        m.stubs["lb_GetNextChatRecord"] = lambda *_: next(following)
        m.stubs["sprintf"] = fmt
        m.stubs["io_AppendText"] = lambda text, *_: out.append(m.text(text))
        m.call("d2_RefreshNetLobbyChatLog")
        return out

    assert lines(False, 3) == ["$C", "one", "one"]
    assert lines(True, 3) == ["$C", "one"]
    assert lines(False, 1) == lines(True, 1) == ["$C", "one", "two"]


@on("blood-feud-price")
def test_blood_feud_price(make: Make) -> None:
    def check(patched: bool, level: int, *, own_house: bool, enough: bool = True) -> int:
        m = make(patched)
        span, own = pieces(m)
        refused = span.va + 49 + struct.unpack_from("<i", span.old, 45)[0]
        player = m.symbol("gm_EntityKinds") - 2 + 2 * 0x21C
        house = m.block()
        m.put(player + 4, 4711)
        m.poke("gm_LocalPlayerSlot", b"\2\0")
        m.poke("gm_ActiveTownIndex", b"\3")
        m.poke(house + 0x27, b"\2\0" if own_house else b"\5\0")
        m.stubs["gm_CheckEntityStock"] = int(enough)
        m.set(ebx=house, esi=level, edi=1, esp=m.esp)
        m.run(span.va, own, until=(refused,), until_calls=("cm_RequestChangeBits",))
        ((who, price, town, *_),) = m.calls("gm_CheckEntityStock")
        assert (who, town & 0xFF) == (player, 3)
        assert (m.reg("esi"), m.reg("edi")) == (level, 1)
        if enough:
            assert m.log[-1][1][:5] == (4711, 0x1CC, 4, 0x10, 0)
            assert m.reg("esp") == m.esp - 24
        else:
            assert (m.reg("eip"), m.reg("esp")) == (refused, m.esp)
        return price

    for level in range(6):
        assert check(False, level, own_house=False) == level
        assert check(True, level, own_house=False) == max(level, 1) * 32000
        assert check(True, level, own_house=True) == 0
    assert check(True, 5, own_house=False, enough=False) == 160000


@on("alchemy-redraw")
def test_alchemy_redraw(make: Make) -> None:
    def redraws(patched: bool, change: int) -> list[int]:
        m = make(patched)
        span, own = pieces(m)
        skip = span.va + 33 + struct.unpack_from("<i", span.old, 29)[0]
        m.put(m.esp + span.old[7], 1)
        m.put(m.esp + span.old[15], 1000)
        m.put(m.esp + 0x254, 0x1234)
        ticks = []
        for tick in range(1, 201):
            m.log.clear()
            m.put("gm_GameTicks", 1000 + tick)
            m.put(m.esp + 0x10, 1 if tick < change else 2)
            m.set(esp=m.esp)
            m.run(span.va, own, until=(skip, span.va + len(span.old)))
            assert m.reg("esp") == m.esp
            if m.reg("eip") != skip:
                assert m.log[-1][1][0] == 0x1234
                ticks.append(tick)
        return ticks

    assert redraws(False, 999) == list(range(51, 201))
    assert redraws(True, 999) == [51, 102, 153]
    assert redraws(False, 20) == list(range(20, 201))
    assert redraws(True, 20) == [20, 71, 122, 173]


@on("divorce-price")
def test_divorce_price(make: Make) -> None:
    for patched, price in ((False, 1200), (True, 800)):
        m = make(patched)
        span, own = pieces(m)
        m.set(esi=m.block(), ebx=m.block(), esp=m.esp)
        m.poke(m.esp + 0x48, struct.pack("<f", 10000.0))
        m.put(m.esp + 0x40, 800)
        m.run(span.va - 0x2C, [*own, m.extent("_ftol")], until_calls=("io_AppendText",))
        assert m.log[-1][1][0] == 0x1D8F
        assert m.log[-1][1][2:4] == (8, price)


@on("loan-limit")
def test_loan_limit(make: Make) -> None:
    def text(patched: bool, total: int, here: int) -> int:
        m = make(patched)
        span, own = pieces(m)
        # The classic clients keep the two counts in the other registers.
        if m.index in (1, 3):
            m.set(ebx=total, edi=here)
        else:
            m.set(ebx=here, edi=total)
        m.set(esp=m.esp)
        third = span.va + 0x32
        m.run(span.va, own, until=(third,), until_calls=("io_AppendText",))
        return m.log[-1][1][0] if m.log else 0

    assert text(False, 9, 1) == 0
    assert text(True, 9, 1) == 0x18CB
    for patched in (False, True):
        assert text(patched, 8, 1) == 0
        assert text(patched, 8, 3) == 0x18CC


@on("empty-regulars-table")
def test_empty_regulars_table(make: Make) -> None:
    def texts(patched: bool, seats: int) -> list[int]:
        m = make(patched)
        m.cpu.mem_map(0, 0x40000)  # window tables the dialog reads through null pointers
        table = m.block()
        people = [m.block() for _ in range(seats)]
        m.put(table + 0x1C, *range(1, seats + 1))
        for n, person in enumerate(people):
            m.put(person + 4, n + 1)
        m.put(m.symbol("gm_EntityKinds") + 2, 99)
        m.put("d2_DialogButtonAction", -1)
        frames = iter((1, 1, 0))
        m.stubs["d2_LoadForm"] = 5
        m.stubs["gm_LookupEntityRecordById"] = lambda n, *_: people[n - 1] if n else 0
        m.stubs["main_RunFrameLoop"] = lambda *_: next(frames)
        m.call("d2_RunPlayerStammtischDialog", m.block(), table)
        return [a[0] for a in m.calls("io_AppendText") if a[0] < 0x10000]

    assert texts(False, 0) == []
    assert texts(True, 0) == [0x188C, 0x188E, 0x188F]
    for seats, line in ((1, 0x188F), (3, 0x188F), (4, 0x1892)):
        assert texts(False, seats) == texts(True, seats) == [0x188C, line]


@on("pause-volume")
def test_pause_volume(make: Make) -> None:
    for patched, volume in ((False, 100), (True, 50)):
        m = make(patched)
        span, own = pieces(m)
        m.poke("msx_AudioVolumeSettings", bytes((64, 100, 90, 80)))
        m.set(esp=m.esp)
        real = [m.extent("msx_ApplyAudioSettings"), m.extent("_ftol")]
        m.run(span.va, own + real, until=(span.va + len(span.old),))
        assert [a[0] for a in m.calls("msx_SetAmbientVolume")] == [volume]
        assert m.reg("esp") == m.esp + 8


@on("season-fade")
def test_season_fade(make: Make) -> None:
    for patched, lost in ((False, 32), (True, 0)):
        m = make(patched)
        m.stubs["m_alloc"] = lambda *_, m=m: m.block(0x80)
        for _ in range(40):
            m.put("d2_ProgressOverlayGaugeId", 3)
            m.call("d2_UpdateProgressOverlay", 1, 9, 10, real=("d2_StartScreenFade",))
            m.call("d2_SweepFadeOverlays")
        table = m.symbol("d2_IconTable")
        assert sum(m.get(table + 4 * n) != 0 for n in range(32)) == lost


@on("trade-reserve")
def test_trade_reserve(make: Make) -> None:
    def bought(patched: bool, stock: int, reserve: int, want: int) -> int:
        m = make(patched)
        span, own = pieces(m)
        goods = m.block()
        m.put(goods + 0x1C, 2)
        frame = m.esp + 0x10
        m.put(frame, *[m.block()] * 32)
        m.put(frame + 0x14, 1000, 10)
        m.stubs["gm_GetStorageSlotCapacity"] = reserve * 2
        m.stubs["gm_GetMsgField"] = stock
        m.set(eax=stock, ebp=reserve, ecx=want, esi=goods, edi=m.block(), ebx=m.block())
        m.set(esp=m.esp)
        m.run(span.va - 7, own, until=(span.va + 0x73,), until_calls=("cm_SendSellObjekt",))
        return m.log[-1][1][3] if m.calls("cm_SendSellObjekt") else 0

    assert bought(False, 10, 50, 5) == 5
    assert bought(True, 10, 50, 5) == 0
    for patched in (False, True):
        assert bought(patched, 100, 50, 80) == 50
        assert bought(patched, 100, 50, 5) == 5
        assert bought(patched, 50, 50, 5) == 0
