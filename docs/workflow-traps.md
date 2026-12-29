# Workflow checks

Recurring pitfalls ([AGENTS.md](../AGENTS.md) owns rules):

- **Before editing**: read source, binding, and VA findings for the exact target/VA (never borrow similar names). Coordinate file/caller/type/storage ownership & build dirs ([collaboration.md](collaboration.md)). Check library provider & full native extent before assuming missing game code (signature misses are inconclusive). Check [tooling-upstream.md](tooling-upstream.md) before writing helpers.
- **During probes**: keep baseline/candidate receipts separate; log failed runs; check exit codes and full diagnostics. Inspect live process handles while waiting — never spawn duplicate jobs on unverified waits.
- **Before accepting**: check all affected targets, callers, generated build inputs, and linker anchors (renames leave stale build state/retention symbols). Edit metadata only through locked writers (read-only mode is intentional). Rebuild and verify deciding artifacts; shared source/decl/name/provider edits must relink every compiling target with zero new `LNK2001`/`LNK2019`/`LNK2005` ([measure-traps.md](measure-traps.md)).
