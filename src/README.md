<a id="reconstructed-sources"></a>

# Reconstruction sources

`Develop/` (143 `.c` files) follows attested original paths where known and
grouped subsystem directories otherwise. `bss_layout/` holds the server's 3
committed BSS layout files, `crt_region/` holds 4 historical CRT experiments
excluded from current builds, and `src/*.h` holds shared declaration headers
(150 `.c`, 273 `.h`, 0 `.s` files total). Target-specific address bindings can
share one C definition.

See [source layout](../docs/source-layout.md), [naming](../docs/naming_conventions.md)
and [project rules](../AGENTS.md) before moving or renaming a definition.
