# Workflow checks

Recurring pitfalls ([AGENTS.md](../AGENTS.md) owns rules):

- **Before editing**: read source, binding, and VA findings for the exact target/VA (never borrow similar names). Agree file/definition/caller/type/storage/build-context ownership for parallel work ([collaboration.md](collaboration.md)). Check library provider, full native extent before assuming missing game code. Check [tooling-upstream.md](tooling-upstream.md) before writing helpers.
- **During probes**: keep baseline/candidate receipts separate; log failed runs (a later success does not make them pass); check exit codes and full diagnostics, not familiar error strings. Inspect live process handles while waiting: a missing notification, old lock, or opaque error does not prove work stopped, so never spawn duplicate jobs.
- **Before accepting**: check all affected targets, callers, generated build inputs, and linker anchors (renames can leave stale build state/retention symbols). Read-only metadata mode is intentional. Rebuild the deciding artifact and check its freshness and full length, then [relink](../AGENTS.md#commits) ([proof limits](measure-traps.md)).
