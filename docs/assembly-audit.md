# Assembly audit

Policy: [AGENTS.md](../AGENTS.md#assembly-and-linker-gaps). Record reviewed asm via `rebrew source document-assembly`; `test`/`verify` earn verdicts separately; whole-fn asm stays outside C recovery.

**Qualifies**: positive native evidence (asm) or actual alignment bytes (padding) only — not failed C probes, byte matches, blockers, or `REBREW_ALLOW_NAKED`. Earlier `.asm` names prove that build only: confirm each site in later editions and keep the historical label ([Gold blitters](handwritten-asm.md#gold-directdraw-rle-blitters)). Review each target independently (unchanged source hash validates no receipt reasoning).

```sh
uv run --frozen rebrew todo --category naked-reconstruction --all-targets --json   # default limit 20/target
uv run --frozen rebrew lint --all-targets --json                                   # E023: unreviewed whole-fn dumps
```

Clean lint proves no native asm evidence; use both commands (no separate counts). Separate compilation, inputs, extraction, and retention (gaps prove none; `/OPT:NOREF` != original flags; [msvc6-link-layout.md](msvc6-link-layout.md)). Acceptance requires full bodies, operands, literals, and raw-image checks.
