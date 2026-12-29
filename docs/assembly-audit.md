# Assembly audit

Policy: [AGENTS.md](../AGENTS.md#assembly-and-linker-gaps). Record reviewed asm via `rebrew source document-assembly`; `test`/`verify` earn verdicts separately; whole-fn asm stays outside C recovery.

**Qualifies**: positive native evidence at that site (asm) or actual alignment bytes (padding) only, not failed C probes, byte matches, blockers, or `REBREW_ALLOW_NAKED`. Earlier `.asm` names prove that build only: confirm each site in later editions and keep the historical label ([Gold blitters](handwritten-asm.md#gold-directdraw-rle-blitters)). Review each target independently (Gold evidence never exempts GoldTL; an unchanged source hash validates neither receipt reasoning nor other inputs).

```sh
uv run --frozen rebrew todo --category naked-reconstruction --all-targets --json   # byte-matched but still `source = "naked"`; 20/target unless --limit
uv run --frozen rebrew lint --all-targets --json                                   # E023 heuristic: whole-fn dumps (reviewed asm, minor padding exempt)
```

Clean lint proves no native asm evidence; use both commands (no separate counts). Separate compilation, inputs, extraction, and retention (gaps prove none; comparison `/OPT:NOREF` proves no original linker behavior; [msvc6-link-layout.md](msvc6-link-layout.md)). Acceptance requires full bodies, operands, literals, and raw-image checks.
