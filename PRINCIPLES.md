# Rebrew design principles

## 1. Idempotency First

Safely repeat commands on unchanged inputs. Preserve content and timestamps on
identical writes, and preserve evidence on retries.

## 2. Config-Driven Execution

Read project inputs from `rebrew-project.toml`. Keep CLI overrides explicit and reproducible.

## 3. Composability and Modularity

Expose focused operations through `rebrew <command>`. CMake and objdiff use
`rebrew build driver` and `rebrew build objdiff-driver`; do not add duplicate
`rebrew-*` executables.

## 4. Verdict Fidelity (No Silent Status Loss)

Record measured improvements and regressions. Respect SKIP and preserve earned
verdicts on tooling failure. PROVEN is semantic evidence, replaced by the next
byte verdict. `MISSING_SIZE` preserves a stored `STUB`; the verdict of
a written body replaces it.

## 5. Byte-Identical Ground Truth

Support each claim with the corresponding complete reference/object/raw-image comparison.
Preserve the raw link and measure reference-derived postlink changes separately.
A score, rename or comment edit earns no verdict; reverify changed inputs.

## 6. Safe by Default (Shadow Workspaces)

Probe in scratch, preserve known matches, and verify every affected target before
adopting a source, declaration or compiler change.

## 7. Reuse Verified Evidence

Start with tractable work backed by evidence. Record verified names, types, calls
and library identities in the owning source or managed metadata.

## 8. Bi-Directional Synchronization

BinSync carries native names, signatures, comments, locals, globals and types.
Rebrew owns statuses, flags, blockers and verification. Preview/failure must not
advance a shared baseline; remote deletions require explicit resolution.

## 9. Use Native Evidence

Retrieve addresses, offsets, conventions and ownership from native evidence and
canonical inputs. Derived coverage and declarations are not evidence owners.

## 10. AI as a Baseline, Not a Finisher

Use generated code as a hypothesis. Native review, compiler comparisons and
bounded matching tools decide whether it holds.

## 11. Start with Direct Dependencies

Prioritize referenced types, callee contracts and direct native evidence over
distant context. Retrieve more when a concrete question requires it.

## 12. Explicit Typing and Code Clarity

State evidenced calling conventions, widths and precision. Prefer clear control
flow, preserving compiler-sensitive forms where measurements require them.

## 13. Predictable C89 Structural Conformity

Follow the selected compiler's language constraints. For C89, declare locals at
block top; verify emitted code after changing control flow or declarations.

## 14. Continuous Linting and Validation

Lint source and store edits and compare changed compile inputs.

## 15. Full-Binary Scope (Beyond `.text`)

Check code, data, virtual layout, headers, imports, exports, resources and
relocations. Report file agreement, accounted text and stored data verdicts
separately. Count overlapping data once; BSS has no file-backed payload.

## 16. Automated Near-Miss Promotion

Use bounded, delta-ordered matching for eligible near misses. Promote only from
actual comparison results, never the search budget or a proposed source shape.

## 17. Source / Metadata Separation

ADDRESS anchors bind the next declaration. Identity and state belong in managed
metadata, separate from source comments. Locked writers own the function, data,
type, and library stores. Registration preserves existing evidence.
Edit stamps, external origins, verification and caches remain
separate. Never hand-edit managed stores or put STATUS in C.

<a id="atomicity"></a>

## 18. Atomicity

Source rewrites use atomic replacement. Local TOML and SQLite stores use
locked writes and return to mode `0444`. PostgreSQL uses database permissions.
Atomicity is per published file or store. Coordinate multi-file operations separately.
