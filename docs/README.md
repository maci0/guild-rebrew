# Documentation

<a id="reading-order"></a>

## Build and contribute

| Task | Guide |
| --- | --- |
| Build and verify either server DLL | [English server and gate](build.md#build-the-server) · [German v2.06 server](build.md#build-the-german-server) |
| Link and compare the clients | [Client builds and resources](../stubs/README.md) |
| Build and test the launcher | [Launcher](../launcher/README.md), [its rendered town](../launcher/art/README.md) |
| German v2.06 targets and decisions | [German targets](de/README.md), [decisions](de/decisions.md) |
| Choose work and see current measurements | [Current work](TODO.md), [status figures](status.md) |
| Read project rules and completion criteria | [AGENTS.md](../AGENTS.md), [objective](../goal.md) |
| Exchange native analysis | [Git and BinSync](collaboration.md) |
| Choose a CLI command or report a tooling gap | [Rebrew tooling](tooling-upstream.md) |
| Measure changes and handle caches | [Workflow](workflow-traps.md), [comparison results](measure-traps.md), [verification performance](verify-performance.md) |
| Prepare SDKs or regenerate vendor sources | [DirectX](directx-inputs.md), [Platform SDK import libraries](platform-sdk-inputs.md), [Miles 6.0](../references/mss-6.0/README.md), [Miles 6.1c](../references/mss-6.1c/README.md), [vendoring](vendoring.md) |

<a id="reference-map"></a>

## Technical reference

| Topic | Reference |
| --- | --- |
| Source locations and shared definitions | [Source layout](source-layout.md) |
| Names and original spellings | [Naming conventions](naming_conventions.md) |
| Global storage and placement | [Data ownership](data-ownership.md) |
| Original toolchains, options, SDKs; compiler and runtime evidence | [Build facts](general-knowledge.md#original-toolchains-and-sdks) |
| MSVC6 code generation | [C shapes](msvc6-c-shapes.md), [register allocation](msvc6-allocator.md), [search results](codegen-walls.md), [hand-written inline asm](handwritten-asm.md) |
| Linked image layout | [Link layout](msvc6-link-layout.md) |
| Original and reconstructed assembly | [Assembly audit](assembly-audit.md) |
| Game systems and formats | [Game reference](game-compendium.md), [community research](community-research.md) |
| Game state machines, with a simulator | [State machine atlas](statemachines/README.md), [coverage](statemachines/coverage.md), [open questions](statemachines/open-questions.md) |
| Multiplayer wire format | [Network protocol](network-protocol.md) |
| Rebrew design | [Design principles](../PRINCIPLES.md) |

<a id="evidence-lookup"></a><a id="keep-it-short"></a>

## Evidence and history

- Search by the virtual address under review, e.g. `uv run --frozen rebrew source findings 0x00499950 --json`, and check that the evidence applies to your target.
- Recorded decisions: [provenance ledger](provenance.md).

Add new results to the page that covers their topic. Keep attachments in
`docs/assets/` and local Obsidian settings in `.obsidian/` outside Git.

`rebrew init --refresh-agents` refreshes the generated part of
[AGENTS.md](../AGENTS.md), [PRINCIPLES.md](../PRINCIPLES.md) and the installed
skills in `.agents/skills/`. Put local rules below the AGENTS marker and follow
the [skill override instructions](../AGENTS.md#agent-skills).
