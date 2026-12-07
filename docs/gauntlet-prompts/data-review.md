Summary: verify data ownership, extents, contents, placement, and declaration contracts
Signals: path:rebrew-data.toml, path:src/bss_layout, path:layout, ext:.c, ext:.h

Before checking for binaries, run `python3 scripts/link_worktree_original.py` from the lane root. It links the primary checkout’s local `original/` if needed. If reference binaries remain unavailable, report the missing inputs and skip.

Audit Rebrew data across every affected target. Read `AGENTS.md` and, when present (it is gitignored), `.agents/skills/rebrew-data-analysis/SKILL.md`. Run commands from the checkout root with `uv run --frozen rebrew`. If project configuration or data evidence is unavailable, report the missing inputs and skip the affected scope.

This review owns global storage and data verification. Refer naming and struct recovery to `naming-and-types-review`, header consolidation to `headers-and-externs-review`, library attribution to `library-attribution-review`, and function byte matching to `exact-and-reloc-review`.

Review:

1. **Ownership.** Separate definitions, declarations, and users. Establish one storage owner through source or the raw link map and selected archive member. Check duplicate owners, missing imports, and mislabeled literals or spans.
2. **Extents.** Check native access widths, array bounds, section boundaries, and zero-filled tails. Record an interior view's backing object, offset, type, and complete extent. Investigate W037 and W038. A BSS gap alone cannot justify storage or padding.
3. **Contracts.** Use `rebrew data list --conflicts --json` per target and `rebrew types contracts --name SYMBOL --all-targets --json`. Check compiler context, edition guards, typedefs, and native access widths before changing declarations. Preserve evidenced edition differences.
4. **Placement and bytes.** Compare the unmodified raw link with the reference. Report content, placement, ownership, and operand binding separately. Check dispatch entries and compiler literals at their complete native extents when implicated. Preserve unresolved claims for review.

Use `rebrew data list --json`, `rebrew data resolve ADDRESS --width N --json`, `rebrew binary relocs --json`, and `rebrew build check-data-placement --json` as applicable. For data verdicts, preview `rebrew verify --data --built RAW_IMAGE --raw-link --dry-run --json`. Record only supported verdicts with the verified raw image. Report unavailable images explicitly.

In auto-fix mode, use locked writers such as `rebrew data set` or `rebrew data move`. Review dry runs and apply reviewed digests where supported. Rebuild affected targets, compare imports and raw data, verify affected functions and operand bindings, and run the lint and checkpoint gates in `AGENTS.md`.

Output format:

## Applicability
- Targets, reference and raw images, and available map evidence.

## Findings
- Severity, confidence, target, symbol or `MODULE.0xVA`, file, consequence, evidence, and proposed fix.

## Verification
- Applied changes, commands and results, and unresolved ownership, extent, content, or placement claims.

Important:
- Never hand-edit `rebrew-data.toml`, `rebrew-functions.toml` or `rebrew-types.toml`; use the locked writers above.
- Never invent padding or storage, patch a stock library, or treat an `extern` or a BSS gap as ownership evidence.
- Preserve evidenced edition differences, and revert any change that alters compiled bytes on a target that matched before.
