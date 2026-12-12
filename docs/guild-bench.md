# guild-bench

A head-to-head of coding models on this project's real work: raising reconstructed client
functions to `RELOC` or `EXACT` through the same gate every change passes. It answers one
question: which model gives the most matched functions per dollar of API-equivalent tokens.

This page names models and agent tools by the user's decision (2026-11-25), as an exception to
the project's attribution rule. Status: **round 1 finished** on
2026-11-25 with batch r5b91.

## Round 1 method

- **Sample.** One pool: every `SIZE_MISMATCH` and `NEAR_MATCHING` row from
  `rebrew todo --json` for both clients with a source file, one row per file (832 rows on
  2026-11-25). The pool is sorted, shuffled with seed `20261125`, and dealt round-robin, 15 rows
  per lane and two lanes per model, so each model gets 30 functions of the same random mix.
  Overall the first 300 rows hold 222 `SIZE_MISMATCH` and 78 `NEAR_MATCHING`. Opus joined
  later and got rows 300 to 329 of the same shuffle (26 and 4).
- **Work.** Each lane follows the project's matching rules: read the native code and the row's
  history, edit only its own file, measure each trial with `rebrew test --source-targets
  --no-promote`, keep a change only when aligned instruction pairs rise without lowering any
  target, and queue the kept file.
- **Gate.** Queued files are recorded in batches. A batch is committed only when both clients
  link, the server raw link stays byte-identical and lint reports 0 findings on all targets.
  A keep that lowers a stored status is held back and counts against the model.
- **Fixed conditions.** Bake-off lanes are never given more rows and never switch model; a lane
  that hits a usage limit parks, and its model is scored on the rows it finished.

| Lanes | Model | Route | API price, USD per 1M tokens (input / output / cached input) |
| --- | --- | --- | --- |
| 78, 79 | Claude Opus 5.5 | Claude Code | 4 / 20 / 0.2 |
| 80, 81 | Gemini 4 hydrogen | Antigravity | 1.5 / 7.5 / 0.075 |
| 82, 83 | Gemini 4 neon | Antigravity | 3 / 15 / 0.15 |
| 84, 85 | Gemini 4 argon | Antigravity | 2 / 10 / 0.1 |
| 86, 87 | DeepSeek v4.1 flash | OpenCode Go | 0.14 / 0.42 / 0.0042 |
| 88, 89 | MiniMax M3.1 flash | OpenCode Go | 0.075 / 0.3 / 0.0075 |
| 90, 91 | GPT 6.2 Sol | Codex | 2 / 10 / 0.1 |
| 92, 93 | Claude Sonnet 5.5 | Claude Code | 2 / 10 / 0.1 |
| 94, 95 | Claude Haiku 5.5 | Claude Code | 0.1 / 0.5 / 0.01 |
| 96, 97 | GPT 6.1 Terra | Codex | 1 / 5 / 0.05 |
| 98, 99 | GPT 6 Luna | Codex | 0.1 / 0.5 / 0.01 |

Prices are the models.dev API catalog on 2026-11-25. They price the tokens each run used, not
what the subscriptions billed.

## Scoring

- **Success:** functions that reach `RELOC` or `EXACT` in a committed batch, over the 30 rows.
  Rises to `NEAR_MATCHING` and held-back keeps are reported beside it.
- **Cost:** uncached input, output and cached input tokens of the lane's whole session, priced as
  above. Sources: Codex rollouts, Claude Code transcripts, OpenCode's session totals, and
  Antigravity's conversation databases (`gen_metadata`, protobuf field 1.4, decoded without a
  published schema; 7 of 9 turns the agent host recorded for lanes 80 and 81 equal runs of
  generations exactly). The agent host's own per-turn log is not used: it drops interrupted turns.
  Claude cache writes are priced as uncached input.
- **Value:** API-equivalent dollars per `RELOC`/`EXACT`. Lower is better.

## Known limits

- 30 functions per model separates large differences only; a gap of one or two matches is noise.
- Samples differ in mix: `NEAR_MATCHING` rows per model range from 3 (Haiku, Terra) and 4 (Opus) to
  14 (neon), the rest `SIZE_MISMATCH`.
- Argon's cost includes work from about 09:10 to 09:17 UTC on 2026-11-25, when a lead-side metadata
  fault made some comparisons fail. Its share of the cost was not measured.
- `RELOC` from `rebrew test` may leave operands unresolved; those are compared masked.
- Every row was tried before by earlier matching rounds, so all models work leftovers. Absolute
  rates are lower than on fresh rows; the comparison between models is what the round measures.
- Usage limits can park a model before it finishes; its rate then covers fewer rows.

## Ladder (provisional)

Which model to try first on a function, and when to hand it on. Trying rungs in order of successes
per dollar costs least per match when failures at one rung say little about the next; that
independence is assumed, not measured. Final round 1 figures; the order rests on few matches.

| Model | Rows tried | `RELOC`/`EXACT` | Dollars per row | Matches per dollar |
| --- | ---: | ---: | ---: | ---: |
| Claude Opus 5.5 | 30 | 11 | 1.00 | 0.37 |
| Claude Sonnet 5.5 | 30 | 1 | 0.25 | 0.13 |
| Gemini 4 argon | 30 | 4 | 1.27 | 0.11 |
| Gemini 4 neon | 30 | 3 | 1.17 | 0.09 |
| GPT 6.2 Sol | 30 | 1 | 0.40 | 0.08 |
| Gemini 4 hydrogen | 30 | 1 | 0.89 | 0.04 |
| GPT 6.1 Terra | 30 | 0 | 0.21 | 0 |
| MiniMax M3.1 flash | 30 | 0 | 0.04 | 0 |
| GPT 6 Luna, Claude Haiku 5.5, DeepSeek v4.1 flash | 90 | 0 | 0.02 | 0 |

Rungs to test:

1. **No model:** `rebrew source import-related` from a matched twin, flag sweeps (`rebrew match flags`) and
   genetic search (`rebrew match run`).
2. **A model at about 2 cents per row.** None of the four cheapest matched one of 120 hard rows. At
   that price a 1% success rate would already beat every row of the table, and 0 of 120 does not
   rule out 2%.
3. **Opus**, if its quota allows: the most matches per dollar.
4. **Sonnet, argon or neon**, when Opus quota is scarce. Their order is not settled.

Handover rules:

- After two or three trials without a rise in aligned pairs, hand the row on with its trials and
  notes. The next model reads them and repeats none.
- A model does not retry a row it already failed.
- A held-back keep (one that lowers a stored status) counts as a failure, and the row moves on.
- Prices here are API-equivalent. Subscription limits also decide the rung: a model whose quota is
  scarce is kept for rows that need it.

Not settled: below Opus the order rests on one to four matches per model, all on rows earlier rounds
had tried. Round 2 measures first attempts, drawn from the Gold functions that have no source yet
(2,110 of 4,768 inventory entries on 2026-11-25). In earlier work Gemini 4 hydrogen's committed
`RELOC`/`EXACT` results came mostly from first bodies: 18 of 27 started from `STUB` or no verdict.

## Results

Every model finished its 30 rows. All matches reached `RELOC`; none reached `EXACT`. The range is
the 95% Wilson interval of the success rate.

| Model | `RELOC` | Success | 95% range | Rises to `NEAR_MATCHING` | Held back | API-equivalent cost | Cost per match |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Claude Opus 5.5 | 11 | 36.7% | 22 to 55% | 3 | 0 | $29.93 | $2.72 |
| Claude Sonnet 5.5 | 1 | 3.3% | 1 to 17% | 0 | 0 | $7.55 | $7.55 |
| Gemini 4 argon | 4 | 13.3% | 5 to 30% | 4 | 0 | $38.01 | $9.50 |
| Gemini 4 neon | 3 | 10.0% | 3 to 26% | 1 | 1 | $35.01 | $11.67 |
| GPT 6.2 Sol | 1 | 3.3% | 1 to 17% | 0 | 0 | $12.14 | $12.14 |
| Gemini 4 hydrogen | 1 | 3.3% | 1 to 17% | 0 | 2 | $26.83 | $26.83 |
| GPT 6.1 Terra | 0 | 0% | 0 to 11% | 0 | 0 | $6.17 | n/a |
| MiniMax M3.1 flash | 0 | 0% | 0 to 11% | 0 | 0 | $1.25 | n/a |
| GPT 6 Luna | 0 | 0% | 0 to 11% | 0 | 0 | $0.76 | n/a |
| Claude Haiku 5.5 | 0 | 0% | 0 to 11% | 0 | 0 | $0.52 | n/a |
| DeepSeek v4.1 flash | 0 | 0% | 0 to 11% | 0 | 0 | $0.50 | n/a |

Opus had the most matches and the lowest cost per match. Its range overlaps argon's and neon's, so
the size of its lead is uncertain; it does not overlap the ranges of the models with one match or
none. Places two to six are not separated by this sample. The cheapest four cost $3.03 together for
120 rows and matched none.

## Rewrite-loop settings sweeps

The automated rewrite loop asks a model to rewrite one function toward the target code, compiles
each answer and keeps it only when no row in the file loses status or similarity. These sweeps
measured which loop settings win most per call and per token. They ran as dry runs: every
candidate was judged against the unchanged tree and none was kept, so they changed no source.

**Metric.** For a function with n candidates of which w improved, the expected wins at k
candidates is 1 - C(n-w, k) / C(n, k). Wins per 100 calls at k=4 is the ranking metric; every
config drew at least 4 candidates per function.

### Sortie sweep, 2026-12-12

- **Model.** `meta/muse-ember-1.1:free` on OpenRouter, driven by microagent 0.42.0 with the
  user's configuration.
- **Sample.** 120 of the 764 files with unmatched client functions at `1a96d65c9`, seed
  `20261212`; 91 functions reached the model in every config.
- **Runs.** One config per Grok cloud VM (4 vCPU), 30 at once, each with its own checkout,
  compiler image and judge.
- **Clients.** The text client has no tools and one turn, and answers with SEARCH/REPLACE edits
  (8 candidates). The agent client keeps every tool and edits the function in place in a private
  copy of the repository for up to 16 turns (4 candidates); the function it leaves is its answer,
  also when it runs out of turns.
- **Defaults.** Temperature 1.0, reasoning effort `minimal`, the target listing beside the
  current compile's listing (diff evidence), 16384-token reasoning budget. Each config changes
  one of these. `none` effort is not offered: this model always reasons and the provider rejects it.

![Wins per call for all 30 configs](assets/loop-sweep-rank.svg)

![Each setting against the baseline spread](assets/loop-sweep-experiments.svg)

![Wins per call against wins per token](assets/loop-sweep-cost.svg)

![Outcome of every call per config](assets/loop-sweep-outcomes.svg)

![Seconds per call per config](assets/loop-sweep-time.svg)

| Config | Client | Change from the defaults | Wins/100 calls k=1 | k=4 | Wins per 1M tokens k=4 | Median call |
| --- | --- | --- | ---: | ---: | ---: | ---: |
| ag-turns64 | agent | 64 turns | 25.3 | 13.2 | 0.08 | 355 s |
| ag-turns32 | agent | 32 turns | 18.7 | 11.5 | 0.11 | 278 s |
| txt-low | text | effort `low` | 23.5 | 11.0 | 5.4 | 41 s |
| base-r3 | agent | none | 17.3 | 11.0 | 0.21 | 151 s |
| ag-low | agent | effort `low` | 17.6 | 10.7 | 0.17 | 186 s |
| ag-tdef | agent | provider default temperature | 18.1 | 10.4 | 0.20 | 158 s |
| txt-medium | text | effort `medium` | 22.7 | 10.3 | 3.9 | 68 s |
| txt-tdef | text | provider default temperature | 19.4 | 9.9 | 7.2 | 12 s |
| txt-min | text | none | 16.6 | 9.2 | 6.6 | 12 s |
| base-r2 | agent | none | 14.6 | 9.1 | 0.17 | 157 s |
| base-r4 | agent | none | 14.3 | 9.1 | 0.17 | 150 s |
| txt-fn | text | whole-function answers | 17.0 | 8.9 | 6.0 | 15 s |
| txt-t06 | text | temperature 0.6 | 17.6 | 8.8 | 6.4 | 12 s |
| ag-t06 | agent | temperature 0.6 | 19.5 | 8.8 | 0.16 | 166 s |
| ag-t32-high | agent | 32 turns, effort `high` | 17.3 | 8.8 | 0.05 | 390 s |
| ag-tgt | agent | target listing only | 15.9 | 8.8 | 0.17 | 174 s |
| base | agent | none | 17.0 | 8.8 | 0.17 | 161 s |
| ag-turns8 | agent | 8 turns | 13.7 | 8.5 | 0.36 | 79 s |
| ag-tdef-high | agent | effort `high`, provider default temperature | 11.3 | 8.0 | 0.11 | 210 s |
| ag-medium | agent | effort `medium` | 13.7 | 7.7 | 0.11 | 209 s |
| ag-high | agent | effort `high` | 11.0 | 6.9 | 0.10 | 221 s |
| txt-fn-tgt | text | whole function, target listing only | 11.9 | 6.6 | 5.6 | 15 s |
| txt-high | text | effort `high` | 10.4 | 6.5 | 1.9 | 110 s |
| ag-xhigh | agent | effort `xhigh` | 8.0 | 6.3 | 0.09 | 223 s |
| txt-tgt | text | target listing only | 9.1 | 5.6 | 5.4 | 12 s |
| ag-tgt-high | agent | target listing only, effort `high` | 8.0 | 4.4 | 0.07 | 201 s |
| txt-fn-high | text | whole function, effort `high` | 4.3 | 3.2 | 1.0 | 103 s |
| ag-t13 | agent | temperature 1.3 | 2.2 | 1.6 | 0.05 | 277 s |
| txt-t13 | text | temperature 1.3 | 1.6 | 1.5 | 0.81 | 17 s |
| txt-xhigh | text | effort `xhigh` | 1.4 | 1.0 | 0.26 | 123 s |

No call was rate limited and none fell back to dropping request fields. Findings:

- **Noise.** The four identical agent baselines span 8.8 to 11.0 wins per 100 calls at k=4. A
  smaller gap between two configs is not a result.
- **Most wins per call:** the agent at 64 turns (13.2), the only config clearly above that spread;
  32 turns (11.5) sits at its edge. Each costs about twice the 16-turn baseline's call time.
- **Most wins per token:** the text client. At effort `low`, or `minimal` at the provider's
  default temperature, it wins as often per call as the agent baselines with 25 to 40 times
  fewer tokens per win and 12 to 41 s per call against 150 to 160 s.
- **Effort.** `low` scores highest on both clients but within noise of `minimal`; `medium`
  adds call time and no wins. `high` and `xhigh` lose: the text client spends the
  whole output budget reasoning and returns nothing in 380 and 613 calls, and the agent leaves
  the function untouched more often (149 to 171 calls against 46 to 59 at `minimal`).
- **Temperature.** Provider default, 0.6 and 1.0 are within noise; 1.3 collapses both clients.
- **Evidence.** The current compile's listing beside the target beats the target listing alone
  on the text client (8.9 to 9.2 against 5.6 to 6.6) and at agent effort `high`.
- **Answer format.** Edit blocks and whole functions are within noise at `minimal` effort.

### Settings chosen for production runs

The `txt-low` config: the most wins per call of the text configs, at 5.4 wins per 1M tokens.

| Setting | Value |
| --- | --- |
| Model | `meta/muse-ember-1.1:free` through OpenRouter (`https://openrouter.ai/api/v1`), context 1,048,576 tokens, no charge |
| Driver | microagent 0.42.0 with every built-in tool disabled, no agent files or skills, one turn (`--max-turns 1`) |
| Reasoning effort | `low` (`--reasoning-effort low`); `none` is rejected by the provider for this model |
| Temperature | 1.0 |
| Candidates | 8 sampled answers per function per pass, each compiled and judged; the best improving one is kept |
| Output budget | 16384 reasoning tokens plus 8 answer tokens per function byte (1024 to 65536) |
| Answer | SEARCH/REPLACE edit blocks against the current function |
| Evidence | the whole current source file, the target listing and the current compile's listing, with the differences rebrew diagnosed |
| Skipped | functions already at similarity 0.95 or more |
| Kept when | no row of any target bound to the file loses status or similarity, one row gains a status or at least 1 point of similarity, and the body passes the C89 hygiene check |
| Compiler | MSVC 6.0 SP5 with the processor pack image, run by wibo in the `unshare` backend (`REBREW_RUNNER=wibo`) |

### DeepSeek sweep, 2026-12-11

DeepSeek-V4.1-Flash through the DeepSeek API, text client, thinking off unless named: 80 sampled
files (seed `20261211`), 55 functions reached the model. Config names give the answer format,
temperature (`t1` is 1.0, `t12` is 1.2) and evidence. `b2` is `b` with whitespace-tolerant edit
matching; `i` asks for short SEARCH blocks; `h` thinks at `low`; `e` and `h` were stopped early.
Wins per USD price the prompt once at the cache-miss rate and k-1 times at the cache-hit rate,
off-peak.

![DeepSeek sweep: wins per call and per USD](assets/loop-sweep-deepseek.svg)

SEARCH/REPLACE edits won about twice as often per call as whole functions at the same output
length (in the sortie sweep the two formats are within noise). Temperature 1.0 beat 0.6, 1.2
and 1.5, and thinking at `low` spent its whole allowance in 98 of 108 calls. Both sweeps agree
that the diff evidence beats the target listing alone, that temperature above 1.0 hurts, and that
longer reasoning loses.
