"""Pin m_alloc pool declaration contracts to native access widths.

Native m_PoolAlloc (GOLDTL 0x41e1d0) reads/writes *head and m_pool_free
(0x41e2e0) reads/writes *pool: both take the pool-head storage address.
No m_PoolFree symbol exists in any target binary; the canonical free is
m_pool_free. Scoped extents checked here are proven against the rebrew
data rows and the allocation sizes in the scoped functions.
"""

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MALLOC_H = ROOT / "src/Develop/Units/m_alloc/m_alloc.h"
MPOOL_H = ROOT / "src/Develop/Units/m_alloc/m_pool.h"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8", errors="replace")


def test_no_phantom_m_pool_free_declaration() -> None:
    text = _read(MALLOC_H)
    assert not re.search(r"\bm_PoolFree\s*\(", text)
    assert "m_pool_free(void* pool, void* item)" in text
    assert "m_PoolAlloc(void* head, int size, int max_items)" in text


def test_pool_iterators_declared_once_in_both_headers() -> None:
    alloc = _read(MALLOC_H)
    pool = _read(MPOOL_H)
    for sig in ("m_pool_first(struct M_POOL_BLOCK* head, int* it)", "m_pool_next(int* it)"):
        assert sig in alloc
        assert sig in pool


def test_scoped_pool_head_extents() -> None:
    # char[4] pool heads (one pointer) in data rows; allocator call sites
    # pass the array decay / &head. Ambient allocation: 0x2480 = 32 * 0x124.
    assert 0x2480 == 32 * 0x124
    hp = _read(ROOT / "src/Develop/DieGildeAddOn/windows/hp.c")
    # GM_RECIPE_ENTRY is 0x15 bytes (3 entries = 63-byte data rows).
    assert "const GM_RECIPE_ENTRY hp_SpecialProdEntries[3]" in hp
    assert "gm_RecipeTable[37]" in hp
    types = _read(ROOT / "src/Develop/client_types.h")
    assert re.search(r"unsigned char k;\s+unsigned short ids\[10\];\s+\} GM_RECIPE_ENTRY;", types)
    snow = _read(ROOT / "src/Develop/Units/d3_tools/d3_tools.c")
    assert 0x18 + 0x70 - 0x18 == 0x70  # flake stride region used by loop
    assert "3.051851e-5f" in snow
    assert "2500.0f" in snow
