"""Pair unbound German rows with look-alike English definitions inside link-order gaps.

usage: uv run --frozen python scripts/de_lookalike_pairs.py [client|server] > pairs.csv

A German row (unbound, game code) and English definitions without a German twin are compared by
their instruction sequence with address-sized operands masked. Inside the German row's link-order
gap (between its paired neighbours), the German look-alikes and the English candidates with the
same sequence form a cluster; it is paired in link order when both sides have the same number of
members (a single candidate is the common case). Output rows use method "review"; append them to
docs/de/map-(server-)en-de-review.csv after checking, then bind and measure.
"""
import bisect, collections, csv, glob, json, re, sys
import capstone, lief
from rebrew.cli import require_config
from rebrew.metadata.functions import load_metadata

MODES = {"client": ("GildeGold_TL.exe", "GOLDTL", "GOLDDE", "original/Europa1400Gold_TL.exe", "original/de/GildeGold_TL.exe", "db/inventory-GildeGold_TL.exe.json", "docs/de/map-en-de*.csv", 0x5cb000),
         "server": ("server_de.dll", "SERVER", "SERVERDE", "original/Server/server.dll", "original/de/server.dll", "db/inventory-server_de.dll.json", "docs/de/map-server-en-de*.csv", 1 << 32)}
TARGET, EN_MOD, DE_MOD, EN_BIN, DE_BIN, INV, MAPS, EXT = MODES[sys.argv[1] if len(sys.argv) > 1 else "client"]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def img(p):
    pe = lief.parse(p); b = pe.optional_header.imagebase
    t = next(s for s in pe.sections if s.name == ".text"); lo = b + t.virtual_address; c = bytes(t.content)
    def seq(va, n):
        s = [f"{i.mnemonic} {re.sub(r'0x[0-9a-f]{5,8}', 'A', i.op_str)}" for i in md.disasm(c[va - lo:va - lo + n], va)]
        while s and s[-1].strip() in ("nop", "int3"): s.pop()
        return tuple(s)
    return seq
DE, EN = img(DE_BIN), img(EN_BIN)
meta = load_metadata(require_config(target=TARGET, json_mode=True).metadata_dir)
de_bound = {va for (m, va) in meta if m == DE_MOD}
bound_defs = {(r.get("file"), r.get("name")) for (m, va), r in meta.items() if m == DE_MOD}
pairs = {}
for f in glob.glob(MAPS):
    for r in csv.DictReader(open(f)):
        if "reason" not in r: pairs.setdefault(int(r["de_va"], 16), int(r["en_va"], 16))
pd = sorted(pairs)
en_free = collections.defaultdict(list)
for (m, va), r in meta.items():
    if m == EN_MOD and r.get("kind") == "FUNCTION" and r.get("file") and r.get("size") and (r["file"], r["name"]) not in bound_defs \
            and r.get("status") in ("EXACT", "RELOC", "NEAR_MATCHING", "SIZE_MISMATCH"):
        en_free[EN(va, r["size"])].append(va)
groups = collections.defaultdict(list)  # (gap, sequence) -> German rows
for e in json.load(open(INV)):
    if e["va"] in de_bound or e["va"] >= EXT or e["size"] < 8: continue
    i = bisect.bisect(pd, e["va"])
    if i == 0 or i == len(pd): continue
    groups[(pd[i - 1], pd[i], DE(e["va"], e["size"]))].append(e["va"])
w = csv.writer(sys.stdout); w.writerow(["en_va", "de_va", "method", "evidence"])
for (a, b, key), des in sorted(groups.items()):
    lo, hi = pairs[a], pairs[b]
    ens = sorted(c for c in en_free.get(key, []) if lo < c < hi)
    if ens and len(ens) == len(des):
        for d, e in zip(sorted(des), ens):
            w.writerow(["%08x" % e, "%08x" % d, "review", "same instructions (operands masked) as the English definition without a German twin in the same link-order gap; cluster of %d paired in link order" % len(ens)])
