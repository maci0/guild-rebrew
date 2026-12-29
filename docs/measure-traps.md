# What a measurement proves

Match evidence to claim; keep compile inputs, native extent, operand bindings, and receipt together (status lives in metadata).

- **Native CFG/data-flow**: proves semantics/contracts, not C spelling/bytes.
- **Object `EXACT`**: proves the function's object bytes, not linked placement/whole-object/whole-image.
- **Object `RELOC`**: proves a match under the relocation policy, not correct unresolved operands/providers.
- **Bounded proof/fixtures**: proves modeled inputs/bounds, not unmodeled behavior/bytes.
- **Linked `EXACT`**: proves raw-linked bytes at native VA, not other rows.
- **Whole-file match**: proves file bytes, not source ownership/C recovery.
- **Layout/data metadata**: records extents/roles/evidence, not new allocations/verified bytes.

**Scope/stack/x87/freshness**: verify full function (all blocks, switch tables; split trailing alignment only on boundary evidence; prefix or first-return scans can omit cases/callbacks/cleanup) and exact operands/literals (`MODULE.0xVA`): relocation masking, structural scores, and matching names can hide a wrong target. Size diffs count; removing filler/copied data can lower same-offset scores, never a reason to restore it; residue count is no bug count. ESP-relative slots: [procedure](msvc6-allocator.md#stack-slots). `FCOM`/`FCOMP` `AH & 0x45` (`0x00` >, `0x01` <, `0x40` ==, `0x45` unordered; PF = even parity of masked byte). Branch taken: `TEST AH,0x05; JP` (greater/equal/unordered), `TEST AH,0x44; JP` (greater/less/unordered), `AND AX,0x4100; JNE` (less/equal/unordered); trace ST0/ST1, pops, and branch targets separately. Memory operand width proves neither intermediate rounding (store/reload is separate evidence) nor source type; `-0.0` and NaN can separate expressions that agree on ordinary inputs. Timeouts, stale context, failed builds, missing receipts yield no verdict; cached results need current source/header/compiler/binary/binding inputs ([verify-performance.md](verify-performance.md)); append corrections to provenance, never overwrite failed receipts or restore a verdict to recover a count. Unchanged bytes validate no changed identity or provider.
