# What a measurement proves

Match evidence to claim; keep compile inputs, native extent, operand bindings, and receipt together (status lives in metadata).

- **Native CFG/data-flow**: proves semantics/contracts, not C spelling/bytes.
- **Object `EXACT`**: proves `.obj` bytes, not placement/whole-object/whole-file.
- **Object `RELOC`**: proves masked match, not unresolved operands/providers.
- **Bounded proof/fixtures**: proves modeled inputs/bounds, not unmodeled behavior/bytes.
- **Linked `EXACT`**: proves raw-linked bytes at native VA, not other rows.
- **Whole-file match**: proves file bytes, not source ownership/C recovery.
- **Layout/data metadata**: records extents/roles/evidence, not new allocations/verified bytes.

**Scope/stack/x87/freshness**: verify full function (all blocks & switch tables; split trailing alignment only on boundary evidence; prefix or first-return scans can omit cases/callbacks/cleanup) and exact operands/literals (`MODULE.0xVA`): relocation masking, structural scores, and matching names can hide a wrong target. Size diffs count; never add filler/copied blobs for same-offset scores; residue count != bug count. Resolve ESP-relative slots per instruction ([stack slots](msvc6-allocator.md#stack-slots)). `FCOM`/`FCOMP` `AH & 0x45` (`0x00` >, `0x01` <, `0x40` ==, `0x45` unordered; PF = even parity of masked byte). Branch taken: `TEST AH,0x05; JP` (>=/unord), `TEST AH,0x44; JP` (>/< /unord), `AND AX,0x4100; JNE` (<=/unord); trace ST0/ST1, pops, and branch targets separately. Memory operand width proves neither rounding nor source type; `-0.0` and NaN can separate expressions that agree on ordinary inputs. Timeouts, stale context, failed builds, or missing receipts yield no verdict; cached results need current source/header/compiler/binary/binding inputs ([verify-performance.md](verify-performance.md)); append corrections to provenance, never overwrite failed receipts or restore a verdict to recover a count. Unchanged bytes do not validate a changed identity or provider.
