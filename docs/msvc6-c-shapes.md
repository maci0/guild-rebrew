# MSVC6 C shapes

Pick hypotheses from native asm, then test full functions under canonical whole-TU flags ([measure-traps.md](measure-traps.md), [msvc6-allocator.md](msvc6-allocator.md), [codegen-walls.md](codegen-walls.md)).

Check first, by difference:

- **Scale**: element type, byte offset vs index, stride; **Load vs addr**: ptr vs array/object; **Extension**: access width & each consumer's signedness
- **Extra/missing call/store**: CFG & reaching defs (incl. error paths); **Jump**: signedness, flags, unordered FP; **Frame/args**: saves, pending pushes, reused slots
- **x87**: operand order, stack depth, store/reload rounding, helper ABI; **Switch**: index/jump tables, bias, default; **Epilogue**: return sites, loop exits, cleanup; **Reg-only**: live ranges & TU context first

Decl edits can change addressing/aliasing/induction/liveness, including at other call sites; algebraic identities can break under signed overflow, FP rounding, or reloads.

**Traps**: an uninitialized local may be missing recovery or native indeterminate data, so trace every producer before initializing; `float` memory ops prove no float-rounded intermediates (a store/reload is separate evidence); `__ftol` (`EDX:EAX` + qword) proves no return type; unused decls & def order affect codegen; in-loop `return` can merge epilogues (check before blaming the compiler); keep native log strings, arg order, and format mismatches (fixing the game is a separate task).
