# MSVC6 register allocation

Assignments depend on live ranges, calls, and TU context ([msvc6-c-shapes.md](msvc6-c-shapes.md), [codegen-walls.md](codegen-walls.md)).

x86 ABI: `EAX`/`ECX`/`EDX` caller-saved; `EBX`/`ESI`/`EDI`/`EBP` callee-saved (check unusual helpers). Trace values across reaching paths, partial writes, calls, spills, reloads, and consumer widths; register names prove no source var. Multi-use constants may enregister; keeping an index live preserves induction (returning a pointer can reshape loops); exits, shared returns, address-taking, aliasing, decls, and def order shift spills; equal access counts fix no stack slot. Decl order, renames, `register`, and `volatile` are unreliable controls (`volatile` only with observable-access evidence).

## Stack slots

Track entry `ESP` across every push, pop, stack adjustment, and callee cleanup to resolve displacements per instruction. Compilers reuse dead arg/saved slots; frame size proves no local array/struct. Keep diagnostic sentinels probe-only; re-check affected functions after type/context edits.
