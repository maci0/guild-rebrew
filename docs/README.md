# Documentation

<a id="reading-order"></a>

## Build and contribute

| Task | Guide |
| --- | --- |
| Build and verify either server DLL | [English server and gate](build.md#build-the-server) · [German v2.06 server](build.md#build-the-german-server) |
| Link and compare the clients | [Client comparison builds](../stubs/README.md) |
| Choose work and see current measurements | [Current work](TODO.md) |
| Read project rules and completion criteria | [AGENTS.md](../AGENTS.md), [objective](../goal.md), [remaining work](remaining-work.md) |
| Exchange native analysis | [Git and BinSync](collaboration.md) |
| Choose a CLI command or report a tooling gap | [Rebrew tooling](tooling-upstream.md) |
| Measure changes and handle caches | [Workflow](workflow-traps.md), [comparison results](measure-traps.md), [verification performance](verify-performance.md), [behavioral review limits](behavioral-verdicts.md) |
| Prepare SDKs or regenerate vendor sources | [DirectX](directx-inputs.md), [Platform SDK import libraries](platform-sdk-inputs.md), [Miles 6.1c](../references/mss-6.1c/README.md), [vendoring](vendoring.md) |

<a id="reference-map"></a>

## Technical reference

| Topic | Reference |
| --- | --- |
| Source locations and shared definitions | [Source layout](source-layout.md), [client/server sharing](client-only-sweep.md) |
| Names and original spellings | [Naming conventions](naming_conventions.md), [name ledger](name-ledger.tsv), [suspected mismatches](name-mismatches.tsv) |
| Global storage and placement | [Data ownership](data-ownership.md) |
| Original toolchains, options, SDKs; compiler and runtime evidence | [Build facts](general-knowledge.md#original-toolchains-and-sdks) |
| MSVC6 code generation | [C shapes](msvc6-c-shapes.md), [register allocation](msvc6-allocator.md), [search results](codegen-walls.md), [hand-written inline asm](handwritten-asm.md) |
| Linked image layout | [Link layout](msvc6-link-layout.md) |
| Original and reconstructed assembly | [Assembly audit](assembly-audit.md) |
| Game systems and formats | [Game reference](game-compendium.md), [community research](community-research.md) |
| Game state machines, with a simulator | [State machine atlas](statemachines/README.md), [coverage](statemachines/coverage.md), [open questions](statemachines/open-questions.md) |
| Multiplayer wire format | [Network protocol](network-protocol.md) |
| Rebrew design | [Design principles](../PRINCIPLES.md), [project principles](project-principles.md) |

<a id="evidence-lookup"></a><a id="keep-it-short"></a>

## Evidence and history

- Search by the virtual address under review, e.g. `uv run --frozen rebrew source findings 0x00499950 --json`, and check that the evidence applies to your target.
- Source questions: [unfinished reviews](HANDOFF.md). Recorded decisions: [provenance ledger](provenance.md).
- Archived notebooks and local receipts: [research history](goal-history.md). Historical claims describe the inputs at the time.
- Model benchmark and rewrite-loop settings sweeps: [guild-bench](guild-bench.md).
- Source checkpoints: [1.49.0](releases/1.49.0.md), [1.48.0](releases/1.48.0.md), [1.47.0](releases/1.47.0.md), [1.46.0](releases/1.46.0.md), [1.45.0](releases/1.45.0.md), [1.44.0](releases/1.44.0.md), [1.43.0](releases/1.43.0.md), [1.42.0](releases/1.42.0.md), [1.41.0](releases/1.41.0.md), [1.40.0](releases/1.40.0.md), [1.39.0](releases/1.39.0.md), [1.38.0](releases/1.38.0.md), [1.37.0](releases/1.37.0.md), [1.36.0](releases/1.36.0.md), [1.35.0](releases/1.35.0.md), [1.34.0](releases/1.34.0.md), [1.33.0](releases/1.33.0.md), [1.32.0](releases/1.32.0.md), [1.31.0](releases/1.31.0.md), [1.30.0](releases/1.30.0.md), [1.29.0](releases/1.29.0.md), [1.28.0](releases/1.28.0.md), [1.27.0](releases/1.27.0.md), [1.26.0](releases/1.26.0.md), [1.25.0](releases/1.25.0.md), [1.24.0](releases/1.24.0.md), [1.23.0](releases/1.23.0.md), [1.22.0](releases/1.22.0.md), [1.21.0](releases/1.21.0.md), [1.20.0](releases/1.20.0.md), [1.19.0](releases/1.19.0.md), [1.18.0](releases/1.18.0.md), [1.17.0](releases/1.17.0.md), [1.16.0](releases/1.16.0.md), [1.15.0](releases/1.15.0.md), [1.14.0](releases/1.14.0.md), [1.13.0](releases/1.13.0.md), [1.12.0](releases/1.12.0.md), [1.11.0](releases/1.11.0.md), [1.10.0](releases/1.10.0.md).

Add new results to the page that covers their topic. Keep attachments in
`docs/assets/` and local Obsidian settings in `.obsidian/` outside Git.

`rebrew init --refresh-agents` refreshes the generated part of
[AGENTS.md](../AGENTS.md), [PRINCIPLES.md](../PRINCIPLES.md) and the installed
skills in `.agents/skills/`. Put local rules below the AGENTS marker and follow
the [skill override instructions](../AGENTS.md#agent-skills).
