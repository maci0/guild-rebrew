"""Scoped command shared definitions carry stacked edition anchors.

Each function binds GOLD, GOLDTL and GOLDDETL rows in rebrew-functions.toml
to one shared definition. The source must stack all three ADDRESS anchors
directly above that definition (GOLD, GOLDTL, GOLDDETL order as in
cm_ExSetMarktSlot.c); a GOLDDETL-only anchor leaves the English twins
unanchored in source and the merge invisible to TU tooling.
"""

from __future__ import annotations

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
COMMAND = ROOT / "src/Develop/DieGildeAddOn/command"

# function -> (GOLD VA, GOLDTL VA, GOLDDETL VA) from rebrew-functions.toml rows.
EXPECTED = {
    "cm_RequestCopyEntityData": ("0x004c4b00", "0x004c54c0", "0x004b2e80"),
    "cm_RequestLinkEvidence": ("0x004c4ed0", "0x004c58b0", "0x004b3250"),
    "cm_RequestRemoveCutscene": ("0x004c5ef0", "0x004c6a70", "0x004b4270"),
    "cm_RequestSetWohnsitz": ("0x004c5540", "0x004c6000", "0x004b38c0"),
    "cm_RequestUpdateBuildingSmoke": ("0x004c5840", "0x004c6300", "0x004b3bc0"),
    "cm_RequestUpdateStraftatState": ("0x004c5580", "0x004c6040", "0x004b3900"),
    "cm_SendAddStraftat": ("0x004c4e40", "0x004c5820", "0x004b31c0"),
    "cm_SendAllocClientSpieler": ("0x004c46d0", "0x004c5040", "0x004b2a50"),
    "cm_SendAssignOffice": ("0x004c58a0", "0x004c6360", "0x004b3c20"),
    "cm_SendChainRecordLookup": ("0x004c5050", "0x004c5aa0", "0x004b33d0"),
    "cm_SendChatMessage": ("0x004cd6e0", "0x004ce2a0", "0x004bba40"),
    "cm_SendCopyEntityData": ("0x004c4b70", "0x004c5530", "0x004b2ef0"),
    "cm_SendDecreaseGameSpeed": ("0x004c3f50", "0x004c48c0", "0x004b22d0"),
    "cm_SendKillTransporter": ("0x004c5a70", "0x004c6530", "0x004b3df0"),
    "cm_SendQuitGameCommand": ("0x004c3f90", "0x004c4900", "0x004b2310"),
    "cm_SendRandomMarktSlotDelta": ("0x004ff450", "0x00501fe0", "0x004ed620"),
    "cm_SendRemoveStraftat": ("0x004c4e90", "0x004c5870", "0x004b3210"),
}


def test_scoped_commands_stack_gold_goldtl_golddetl_anchors() -> None:
    sources = [path.read_text(encoding="latin-1").splitlines() for path in COMMAND.glob("*.c")]
    for name, (gold, goldtl, golddetl) in EXPECTED.items():
        stack = [
            f"/* ADDRESS: GOLD {gold} */",
            f"/* ADDRESS: GOLDTL {goldtl} */",
            f"/* ADDRESS: GOLDDETL {golddetl} */",
        ]
        below = [
            lines[i + 3 :]
            for lines in sources
            for i, line in enumerate(lines)
            if line == stack[0] and lines[i : i + 3] == stack
        ]
        assert len(below) == 1, name
        definition = next(line for line in below[0] if not line.startswith("/* ADDRESS: "))
        assert f"{name}(" in definition, name
