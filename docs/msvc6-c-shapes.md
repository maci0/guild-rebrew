# MSVC6 C shapes

Pick hypotheses from native asm, then test full functions under canonical whole-TU flags ([measure-traps.md](measure-traps.md), [msvc6-allocator.md](msvc6-allocator.md), [codegen-walls.md](codegen-walls.md)).

- **Scale**: element type, byte offset vs index, stride · **Load vs addr**: ptr vs array/object · **Extension**: access width & signedness
- **Extra/missing call/store**: CFG & reaching defs (incl. error paths) · **Jump**: signedness, flags, unordered FP · **Frame/args**: saves, pending pushes, reused slots
- **x87**: operand order, stack depth, store/reload rounding, helper ABI · **Switch**: index/jump tables, bias, default · **Epilogue**: return sites, loop exits, cleanup · **Reg-only**: live ranges & TU context first

Decl edits change addressing/aliasing/induction/liveness globally; algebraic identities break under signed overflow, FP rounding, or reloads.

**Traps**: trace producers before initializing uninit locals; `float` memory ops prove no float-rounded intermediates; `__ftol` (`EDX:EAX` + qword) proves no return type; unused decls & def order affect codegen; in-loop `return` can merge epilogues; keep native log strings, arg order, and format bugs intact.
