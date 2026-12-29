# What a measurement proves

Match evidence to claim; keep compile inputs, native extent, operand bindings, and receipt together (status lives in metadata).

- **Native CFG/data-flow**: proves semantics/contracts, not C spelling/bytes.
- **Object `EXACT`**: proves `.obj` bytes, not placement/whole-object/whole-file.
- **Object `RELOC`**: proves masked match, not unresolved operands/providers.
- **Bounded proof/fixtures**: proves modeled inputs/bounds, not unmodeled behavior/bytes.
- **Linked `EXACT`**: proves raw-linked bytes at native VA, not other rows.
- **Whole-file match**: proves file bytes, not source ownership/C recovery.
- **Layout/data metadata**: records extents/roles/evidence, not new allocations/verified bytes.

**Scope/stack/x87/freshness**: verify full function (all blocks & switch tables; split trailing alignment only on boundary evidence) and exact operands/literals (`MODULE.0xVA`). Size diffs count; never add filler/copied blobs for same-offset scores; residue count != bug count. Resolve ESP-relative slots per instruction ([stack slots](msvc6-allocator.md#stack-slots)). `FCOM`/`FCOMP` `AH & 0x45` (`0x00` >, `0x01` <, `0x40` ==, `0x45` unordered; PF = even parity): `TEST AH,0x05; JP` (>=/unord), `TEST AH,0x44; JP` (>/< /unord), `AND AX,0x4100; JNE` (<=/unord); trace ST0/ST1, pops, `-0.0`, NaN, and rounding separately. Timeouts, stale context, failed builds, or missing receipts yield no verdict; caches need current inputs ([verify-performance.md](verify-performance.md)); append corrections to provenance, never overwrite failed receipts.
