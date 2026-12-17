# Text markup alignment mode

Generated from [`data/ui/ui-d2-markup-align-mode.json`](../../data/ui/ui-d2-markup-align-mode.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Text markup commands ($ escapes)](ui-d2-markup-text-escapes.md)

The alignment that the markup renderer applies to the following text. It starts left aligned and is switched by the commands $L, $R, $B and $Z. The value is kept as flag bits 0, 0x40, 0x80 and 0x100.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-markup-align-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 16 | `alignment flags local of d2_RenderMarkupText` |

Reviewed: a second reader compared every transition with the code.

![Text markup alignment mode](../../svg/ui/ui-d2-markup-align-mode.svg)

```mermaid
stateDiagram-v2
    state "Left ($L)" as s0
    state "Right ($R)" as s1
    state "Justified ($B)" as s2
    state "Centered ($Z)" as s3
    [*] --> s0
    s0 --> s0: cmd-l
    s0 --> s1: cmd-r
    s0 --> s2: cmd-b
    s0 --> s3: cmd-z
    s1 --> s0: cmd-l
    s1 --> s1: cmd-r
    s1 --> s2: cmd-b
    s1 --> s3: cmd-z
    s2 --> s0: cmd-l
    s2 --> s1: cmd-r
    s2 --> s2: cmd-b
    s2 --> s3: cmd-z
    s3 --> s0: cmd-l
    s3 --> s1: cmd-r
    s3 --> s2: cmd-b
    s3 --> s3: cmd-z
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Left ($L) | `0` | initial | Following text is left aligned, and the pen returns to the left margin. |  |
| Right ($R) | `64` | normal | Following text is right aligned. |  |
| Justified ($B) | `128` | normal | Following text is justified (Blocksatz), filling the line width. |  |
| Centered ($Z) | `256` | normal | Following text is centered (zentriert). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Left ($L) | cmd-l |  | Left ($L) | The text asks for left text. The following lines are left aligned, and the pen returns to the left margin (no change). |  |  | `0x0046d40d` |
| 1 | Left ($L) | cmd-r |  | Right ($R) | The text asks for right text. The following lines are right aligned. Before the switch, d2_RenderMarkupLine draws the text collected so far with the old alignment (0x0046d3d9); only $R flushes the pending run, $Z, $B and $L do not. |  | `d2_RenderMarkupLine` | `0x0046d3bb` |
| 2 | Left ($L) | cmd-b |  | Justified ($B) | The text asks for justified text. The following lines are justified (Blocksatz), filling the line width. |  |  | `0x0046d3fa` |
| 3 | Left ($L) | cmd-z |  | Centered ($Z) | The text asks for centered text. The following lines are centered (zentriert). |  |  | `0x0046d3a8` |
| 4 | Right ($R) | cmd-l |  | Left ($L) | The text asks for left text. The following lines are left aligned, and the pen returns to the left margin. |  |  | `0x0046d40d` |
| 5 | Right ($R) | cmd-r |  | Right ($R) | The text asks for right text. The following lines are right aligned (no change). Before the switch, d2_RenderMarkupLine draws the text collected so far with the old alignment (0x0046d3d9); only $R flushes the pending run, $Z, $B and $L do not. |  | `d2_RenderMarkupLine` | `0x0046d3bb` |
| 6 | Right ($R) | cmd-b |  | Justified ($B) | The text asks for justified text. The following lines are justified (Blocksatz), filling the line width. |  |  | `0x0046d3fa` |
| 7 | Right ($R) | cmd-z |  | Centered ($Z) | The text asks for centered text. The following lines are centered (zentriert). |  |  | `0x0046d3a8` |
| 8 | Justified ($B) | cmd-l |  | Left ($L) | The text asks for left text. The following lines are left aligned, and the pen returns to the left margin. |  |  | `0x0046d40d` |
| 9 | Justified ($B) | cmd-r |  | Right ($R) | The text asks for right text. The following lines are right aligned. Before the switch, d2_RenderMarkupLine draws the text collected so far with the old alignment (0x0046d3d9); only $R flushes the pending run, $Z, $B and $L do not. |  | `d2_RenderMarkupLine` | `0x0046d3bb` |
| 10 | Justified ($B) | cmd-b |  | Justified ($B) | The text asks for justified text. The following lines are justified (Blocksatz), filling the line width (no change). |  |  | `0x0046d3fa` |
| 11 | Justified ($B) | cmd-z |  | Centered ($Z) | The text asks for centered text. The following lines are centered (zentriert). |  |  | `0x0046d3a8` |
| 12 | Centered ($Z) | cmd-l |  | Left ($L) | The text asks for left text. The following lines are left aligned, and the pen returns to the left margin. |  |  | `0x0046d40d` |
| 13 | Centered ($Z) | cmd-r |  | Right ($R) | The text asks for right text. The following lines are right aligned. Before the switch, d2_RenderMarkupLine draws the text collected so far with the old alignment (0x0046d3d9); only $R flushes the pending run, $Z, $B and $L do not. |  | `d2_RenderMarkupLine` | `0x0046d3bb` |
| 14 | Centered ($Z) | cmd-b |  | Justified ($B) | The text asks for justified text. The following lines are justified (Blocksatz), filling the line width. |  |  | `0x0046d3fa` |
| 15 | Centered ($Z) | cmd-z |  | Centered ($Z) | The text asks for centered text. The following lines are centered (zentriert) (no change). |  |  | `0x0046d3a8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `cmd-l` | $L | Left align command. |
| `cmd-r` | $R | Right align command. |
| `cmd-b` | $B | Justify command (Blocksatz). |
| `cmd-z` | $Z | Center command (zentriert). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RenderMarkupText` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0046c5a0` | [`d2_RenderMarkupText.c`](../../../../src/Develop/Units/d2.v1/d2_RenderMarkupText.c) |

## Notes

- Native: $Z loads 0x100 at 0x0046d3a8, $R 0x40 at 0x0046d3bb, $B 0x80 at 0x0046d3fa, $L 0 at 0x0046d40d. Each command has its own store; 0x0046d3eb is the $R store, reached after the d2_RenderMarkupLine call at 0x0046d3d9.
- The start value left is native: the mode slot [ebp-0x1c] is set to 0 at 0x0046c5c2 in the prologue. The only other stores to it are the four commands ($Z 0x0046d3ab, $R 0x0046d3eb, $B 0x0046d3fd, $L 0x0046d414); all other accesses are reads.
