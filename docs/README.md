# Documentation

<a id="reading-order"></a>

## Build and contribute

- **Servers & clients**: [EN server](build.md#build-the-server) · [DE v2.06 server](build.md#build-the-german-server) · [Clients](../stubs/README.md) · [DE targets](de/README.md) ([decisions](de/decisions.md))
- **Launcher**: [Launcher](../launcher/README.md) · [town renders](../launcher/art/README.md)
- **Work & rules**: [TODO](TODO.md) · [status](status.md) · [AGENTS.md](../AGENTS.md) · [goal.md](../goal.md) · [Git/BinSync](collaboration.md) · [Tooling](tooling-upstream.md)
- **Checks & SDKs**: [workflow](workflow-traps.md) · [measurements](measure-traps.md) · [verify perf](verify-performance.md) · [DirectX](directx-inputs.md) · [PSDK](platform-sdk-inputs.md) · [Miles 6.0](../references/mss-6.0/README.md) · [Miles 6.1c](../references/mss-6.1c/README.md) · [vendoring](vendoring.md)

<a id="reference-map"></a>

## Technical reference

- **Structure**: [source layout](source-layout.md) · [naming](naming_conventions.md) · [data ownership](data-ownership.md) · [build facts](general-knowledge.md#original-toolchains-and-sdks) · [PRINCIPLES.md](../PRINCIPLES.md)
- **MSVC6**: [C shapes](msvc6-c-shapes.md) · [allocator](msvc6-allocator.md) · [negative results](codegen-walls.md) · [inline asm](handwritten-asm.md) · [link layout](msvc6-link-layout.md) · [asm audit](assembly-audit.md)
- **Game & atlas**: [game ref](game-compendium.md) · [community](community-research.md) · [protocol](network-protocol.md) · [atlas](statemachines/README.md) ([coverage](statemachines/coverage.md), [open questions](statemachines/open-questions.md))

<a id="evidence-lookup"></a><a id="keep-it-short"></a>

## Evidence & maintenance

VA lookup (verify target): `uv run --frozen rebrew source findings 0x00499950 --json`; ledger: [provenance.md](provenance.md). Keep attachments in `docs/assets/`, `.obsidian/` untracked. `rebrew init --refresh-agents` refreshes generated [AGENTS.md](../AGENTS.md), [PRINCIPLES.md](../PRINCIPLES.md), `.agents/skills/`; put local rules below the marker ([skills](../AGENTS.md#agent-skills)).
