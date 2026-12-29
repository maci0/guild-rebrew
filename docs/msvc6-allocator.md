# MSVC6 register allocation

Assignments depend on live ranges, uses, calls, and the full TU; record that context with experiments (expressions: [msvc6-c-shapes.md](msvc6-c-shapes.md)).

x86 ABI: `EAX`/`ECX`/`EDX` caller-saved; `EBX`/`ESI`/`EDI`/`EBP` callee-saved (check unusual helpers). Trace values across reaching paths, partial writes, calls, spills, reloads, and consumer widths; register names prove no source var. Multi-use constants may enregister, single-use ones may stay immediate; keeping an index live preserves induction (returning the equivalent pointer can kill the index and reshape the loop); loop exits and shared returns move save/restore placement; address-taking, aliasing, decls, and def order shift spills; equal access counts fix no stack slot. Decl order, renames, `register`, and `volatile` are unreliable controls (`volatile` changes observable accesses: use only with evidence for them, never for score).

## Stack slots

Track entry `ESP` across every push, pop, stack adjustment, and callee cleanup to resolve displacements per instruction. Compilers reuse dead arg/saved slots; frame size proves no local array/struct. A diagnostic sentinel can identify a slot; keep it probe-only. Compare all affected functions after type/context edits; check [negative results](codegen-walls.md) before repeating variants.
