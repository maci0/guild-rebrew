# Assembly audit

Policy: [AGENTS.md](../AGENTS.md#assembly-and-linker-gaps). Record reviewed asm per definition and target via `rebrew source document-assembly`; `test`/`verify` earn verdicts separately.

**Qualifies**: only positive native evidence at that site (asm) or actual alignment bytes (padding). Earlier `.asm` names prove that build only: confirm each site in later editions before recording a receipt, keeping the historical label and file ([Gold blitters](handwritten-asm.md#gold-directdraw-rle-blitters)). Review source/context freshness and each target independently (Gold evidence never exempts GoldTL; an unchanged source hash validates neither receipt reasoning nor other inputs).

```sh
uv run --frozen rebrew todo --category naked-reconstruction --all-targets --json   # byte-matched but still `source = "naked"`; 20/target unless --limit
uv run --frozen rebrew lint --all-targets --json                                   # E023 heuristic: whole-fn dumps (reviewed asm, minor padding exempt)
```

Clean lint proves no native asm evidence; use both commands (no separate counts). Separate compilation, inputs, extraction, and retention (gaps prove none; comparison `/OPT:NOREF` retains selected contributions but proves no original linker behavior; [msvc6-link-layout.md](msvc6-link-layout.md)). Acceptance requires complete native bodies, operands, literals, and raw-image checks.
