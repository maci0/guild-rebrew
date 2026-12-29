# Bounded negative results

Failed C variants prove only that those variants failed under those inputs, never that C cannot match, that a residue is a floor, or that native used asm (separate rule: [assembly-audit.md](assembly-audit.md)).

Before reopening a probe, check current source, native body, provenance, and original TU context. Reopen only with a new fact (corrected call/field/stack evidence, different compilation context, missing definition, or controlled compiler result; never local renames or repeated permutations).

Log target/VA, inputs, tried variants, observed effect, limits, and replay receipt (1 record/family; append corrections, never overwrite; status lives in metadata; byte delta = effect, not cause). Use [C shapes](msvc6-c-shapes.md) and [allocator](msvc6-allocator.md), under the [flag policy](../AGENTS.md#compiler-assembly-no-postlink-upstream-naming).
