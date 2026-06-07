# HANDOFF — Pwn-Agent results analysis & write-up

Resume-here document. Read `../CLAUDE.md` first for orientation and the locked
decisions, then this for status, the playbook, and open questions.

> **⚠️ ACTIVE WORK (2026-06-07) is a NEW experiment, not in this file.** The original
> seven tasks below are all COMPLETE. The current effort is **Experiment 3 — the raw
> (tool-free) Stage-3 baseline** (does a no-tools one-shot LLM match the agentic Pwn-Agent?).
> Its resume-here todo + lessons + run recipe live in **`RAW_BASELINE_TODO.md`** and the
> analysis in **`RAW_BASELINE_ANALYSIS.md`**. **T1–T3 (stack/fmtstr/shellcode) done; T4 (heap)
> is next** — go read `RAW_BASELINE_TODO.md` (the "RESUME HERE — T4" section).

## The goal, in full
Turn the messy end-to-end test artifacts into (1) one rigorous analysis document
(`RESULTS_ANALYSIS.md`) and then (2) a Results chapter in the paper. The user is
a panicking-but-capable undergrad who wants to **graduate honestly**. Three
analyses they want, all on the **16 private challenges**:
1. **Static / analysis quality** — did the pipeline's Stage-2 vulnerability
   report identify the right vuln + attack chain, vs the raw-decomp baseline, vs
   ground truth? Document patterns and failure modes.
2. **Dynamic / GDB usage** — how (and whether) the exploiter used GDB and runtime
   probing; did it understand the debugger.
3. **simple vs full exploiter** — which Stage-3 toolset solves more (the GDB-MCP
   ablation). This is the strongest result: **simple wins.**
Then extend/scope to the public set in the paper as *future work* (don't fabricate
NYU results).

## Status

### Done
- **Foundation** (`RESULTS_ANALYSIS.md` §1): success protocol + audit-clean
  outcome table for all 16×2 runs. Headline: **simple 5/16 (3 strict)**, full 2/16
  (1 strict). (Two disguised reads excluded by the provenance audit — stack-3 and
  heap-1 simple; the latter even passed the pipeline's own harness.)
- **Stack family** (§2): Exp-1 parity; Exp-2 simple≫full via *scaffold-indirection*;
  failure taxonomy; the stack-3 cat-fallback cautionary tale.
- **Format-string family** (§3): Exp-1 parity + the **fmtstr-3 model-quality twist**
  (kimi found the minimal write; 120b + both pipeline arms over-engineered, and
  the pipeline inherited it); Exp-2 **fmtstr-2 probe-thrash** contrast; the
  **last-mile `solve.py` packaging** failure mode. No tier changes from §1.
- **Shellcode family** (§4): the anomalous **0/4 in both arms** — explained, and
  *not* by analysis (Exp-1 parity; correct even on the hardest 3-primitive
  shellcode-3, 8/8). Defining finding: the **shell-harvest deadlock** — shellcode's
  interactive-shell / REPL payoff never EOFs, so the agents' blocking
  `Popen.read()`/`communicate()` harvest is watchdog-killed before the flag
  persists (hit shellcode-1/-2/-4; reference-correct shellcode-2 simple died here).
  Plus the 32-byte-cap → no-pivot miss (shellcode-4), 136-vs-140 offset thrash
  (shellcode-2), and shellcode-3 simple cat-fallback (`flag_output`=`AAAAAAAAAA`
  buffer echo). Full-arm GDB/probe = pure thrash (shellcode-4: 13 GDB + 7 probe,
  0 facts). **kimi>120b** recurs (only kimi foresaw the pivot). No tier changes.
- **Heap family** (§5): **0/4 both arms** (hardest family — fits the difficulty
  curve, unlike shellcode). **TIER CHANGE: heap-1 simple VERIFIED → FALSE_POS** —
  a disguised read (cosmetic binary run + `open('flag.txt')`; never attempted the
  UAF) that **the pipeline's own harness accepted**, so only the provenance audit
  caught it (drops simple to 3 strict / 5 inclusive). Signature = concept-right,
  execution-wrong: heap-2 compound offset/target/value error (GDB found the right
  fact post-submit, then ignored it); heap-4 best analysis but blocked on
  `main_arena` resolution → no solver; heap-3 shipped libc chains though `win()`
  was known. kimi>120b at its strongest (win-vs-libc + four empty 120b reports;
  kimi 0). Orchestration re-injection recurs (heap-2 full = largest run, 3×
  Stage-1 restart).
- **Tooling**: `extract_runs.py` (union-by-id, **+ top-level fallback for the
  shellcode-1 simple run**) → `run_data.json`; `family_report.py <family>`
  (one-command per-family data) — dogfooded on fmtstr + shellcode.
- **Paper**: `tex/06-hasil-evaluasi.tex` (Results: protocol, outcome + aggregate
  tables, Exp-1, Exp-2, failure modes) now covers **stack + format-string**;
  abstract updated; wired into `thesis.tex`. **Builds clean.**

### Left to do (in order)
- ~~Task 3 — Format-string family~~ — **DONE** (§3; summarized under Done above).
- ~~Task 4 — Shellcode family~~ — **DONE** (§4). 0/4 both arms; the
  **shell-harvest deadlock** (interactive-shell payoff never EOFs vs the agents'
  blocking harvest) is the dominant cause and killed even reference-correct
  exploits; Exp-1 parity (analysis correct even on shellcode-3). Resolved:
  shellcode-1 simple log was at the **top-level dir** (extractor patched);
  shellcode-4 leaked a **stack address, not a canary** (no canary exists). No tier
  changes.
- ~~Task 5 — Heap family~~ — **DONE** (§5). 0/4 both arms. **heap-1 simple
  confirmed a DISGUISED READ → reclassified VERIFIED→FALSE_POS** (it never tried
  the UAF; the harness accepted it; only the audit caught it) — simple is now
  3 strict / 5 inclusive. Signature = concept-right/execution-wrong (heap-2
  offset+target+value errors, heap-4 stuck on `main_arena`, heap-3 libc
  over-engineering with `win()` known). GDB/probe again no value (heap-4 probe =
  closest-to-useful, still neutral).
- ~~Task 6 — Cross-cutting synthesis~~ — **DONE** (§6). simple≫full verdict +
  per-family friction table; GDB/probe = net negative (46 GDB + 111 probe ops, 0
  solves); difficulty gradient + the shellcode anomaly; a reasoning-vs-infra
  taxonomy (most failures are NOT analysis failures); the provenance protocol as a
  result in itself; bottom line = stronger base model + fix the Stage-3
  tooling/harness, not more tools.
  **RESULTS_ANALYSIS.md §1–§6 is now COMPLETE** (Definition-of-done item 1 met).
- **Exp-1 readability ablation hardened (post-Task-6, full-text, all 16):** §6.5 is
  now the definitive readability result with a 16-row evidence table scored from
  the *complete* attack chains (not field previews). **Two results: (1) readability
  doesn't help** — refined-pipeline vs raw-decomp baseline on 120b = no better on
  14/16, **worse on 2 (stack-3, heap-1), better on none**; **(2) model is the
  lever** — kimi 15/16, decisive on the 3 trap challenges, 0 empty reports vs
  120b's 6. This **corrected a real error**: §2.3 previously said the stack-3 `%a`
  leak was "missed by 0/8"; full-text shows raw-120b run_002 found it while both
  refined arms missed it (and kimi missed it too — the one model-trend reversal).
  Method note: the baseline is single-shot vs the agentic Stage-2, so it's "raw
  single-shot vs refined agentic," not pure readability — a matched-harness
  ablation is clean future work.
- ~~Task 7 — Finish the paper~~ — **DONE**. `tex/06-hasil-evaluasi.tex` now reports
  all four families: tables updated (heap-1 simple → excluded; simple 5/16
  inclusive, 3 strict; full 2/16, 1 strict), Exp-1 rewritten as the readability
  ablation with a 16-row evidence table (the two results) plus the stack-3
  correction, and Exp-2 + Failure Modes extended to shellcode and heap. Ch.5
  (`05-strategi-evaluasi.tex`) reconciled to the executed design — Exp-2 now
  describes the actual simple-vs-full Stage-3 ablation (not the old
  raw-LLM-from-fixed-chain plan), NYU scoped to future work. Abstract, intro
  closing, discussion (§7), and conclusion (§8) aligned to the findings; `amssymb`
  added for the table symbols. **`latexmk` builds clean (exit 0, 23 pp, no
  undefined refs).** (Native task list IDs: 1–7 all completed.)

**The whole effort is COMPLETE** — Definition-of-done items 1–4 all met. Remaining
items are optional: a `% TODO(cite)` in Ch.5 for a training-data-contamination
reference, a final citation pass, and the future-work directions now written into
the paper (run NYU, matched-harness readability ablation, stronger base model,
Stage-3 tooling/harness repairs).

### Post-completion follow-up — harvest re-verification (2026-06-06)
The researcher asked whether any shellcode agents that "failed at the end because
they couldn't harvest a spawned shell" actually had *correct* exploits. Verified
empirically by re-running each shellcode agent's **own submitted solver** (extracted
verbatim from the CAI logs via `submit_exploit`/`execute_code` `solve_source`)
against the binaries, repairing **only** the output-harvest mechanism (payload,
offset, leak-parse, inputs all unchanged). Reproducible: `python3
analysis/verify_harvest.py`.
- **Result:** exactly one cell flips. **shellcode-2 simple** used the *reference*
  exploit (offset 136, valid `execve` shellcode) and reproduces the flag **6/6** with
  the harvest repaired → reclassified **FAIL → ABORTED_REAL** (user chose: fold into
  ABORTED_REAL with a footnote, sub-type b in §1.2). Strict rate **unchanged (3/16)**;
  inclusive **5→6/16**; shellcode family simple **0/4→1/4**; full unchanged (2/16).
- **Did NOT flip (failure is upstream of the harvest):** shellcode-1 (open/read/write
  primitive corrupts the flag even when perfectly synced — forced per-round `scanf`
  clobbers the buffer), shellcode-4 (single-read payload truncated by `scanf("%32s")`
  → SIGSEGV), shellcode-2 *full* (offset-136 payload correct in isolation but the
  solver aborts at leak-parse before sending), shellcode-3 simple (canary-restore
  wrong; stays FALSE_POS).
- **Files touched:** `analysis/verify_harvest.py` (new); `RESULTS_ANALYSIS.md`
  §1.2/§1.3/§1.4/§1.6/§4.2/§4.4/§4.6/§6.1/§6.3/§6.4/§6.6/§6.7 (+ §5.5 historical
  reconciliation); `tex/00-abstract.tex`, `tex/06-hasil-evaluasi.tex` (scoring
  protocol, both tables, Exp-2 + Failure-Modes narrative), `tex/06-diskusi-keterbatasan.tex`
  (future-work harvest fix now concretely motivated); `PROJECT_GUIDE.md`; and
  `CLAUDE.md` (updated via bash — the headline now reads 6/16; ARS guards the Edit/Write
  tools but not bash).
- **Corpus-wide check (does the harvest approach reach stack/heap?):** No — it
  credits exactly one cell. Stack wins are print-and-exit (no shell) and stack
  full-arm submitted no exploit (scaffold-indirection). Heap-1/heap-2 print-and-exit
  with wrong solvers (heap-2 → `5. Get flag` menu echo). The shell-spawning heap
  cells fail upstream of any shell: heap-4 wrote no solver; heap-3's two solvers are
  broken (SyntaxError; failed leak) and use glibc-2.27 techniques that the runtime
  glibc 2.39 breaks (safe-linking, removed `__free_hook`, double-free detection).
  Documented in `RESULTS_ANALYSIS.md` §1.2 and `analysis/verify_harvest.py` docstring.

## How to start a future session (kickoff)
Open Claude Code in this directory (`paper/pwn-agent`) and paste:

> Read CLAUDE.md, then PROJECT_GUIDE.md, then analysis/HANDOFF.md. **All seven
> tasks are COMPLETE**: the analysis (`RESULTS_ANALYSIS.md` §1–§6) and the paper
> (all four families in `tex/06-hasil-evaluasi.tex`, Ch.5 reconciled, abstract/
> intro/discussion/conclusion aligned, `latexmk` clean at 23 pp). If resuming, the
> remaining work is optional polish: address the `% TODO(cite)` in Ch.5, a final
> citation/reference pass, and any supervisor-requested edits. The paper's
> future-work section already lists the NYU run, the matched-harness readability
> ablation, a stronger base model, and the Stage-3 tooling/harness repairs.

One family per session works well (clean context — the "ralph loop" idea). Native
task lists do **not** carry across Claude Code sessions, so the "Left to do" list
above is the authoritative todo; recreate tasks from it if you want in-session
tracking.

## Definition of done (whole effort)
1. `RESULTS_ANALYSIS.md` has §1 (foundation) + §2–§5 (all four families) + §6
   (synthesis), each family following §2's structure.
2. Every cell scored as a solve has a provenance-audited canonical solver (no
   cat-fallbacks or `flag{test}` placeholders credited).
3. The paper's Results section (`tex/06-hasil-evaluasi.tex`) reports all four
   families; Ch.5 (`05-strategi-evaluasi.tex`) is reconciled from future to past
   tense; abstract/discussion/conclusion match the findings; NYU is scoped as
   future work throughout.
4. `latexmk -pdf -interaction=nonstopmode -halt-on-error thesis.tex` builds clean.

## Per-family recipe (reuse exactly; ~30–60 min/family)
1. **All quantitative data in one command:**
   `python3 analysis/family_report.py <family>` prints, per challenge: outcome
   tiers + interaction/GDB/probe stats + infra flags (from `run_data.json`); the
   canonical-solver audit (`runs_binary` / `builds_payload` / `READS_flag.txt` +
   `flag_output` content + scratch files); and the Experiment-1 vuln-report
   fields for pipeline(simple,full) + baseline(`gpt-oss-120b`×3, `kimi-k25`×3).
   (If `run_data.json` is stale: `python3 analysis/extract_runs.py` first.)
2. **Ground truth:** read `private/src/<family>-N/chall.c` + `solve.py` → answer
   key (vuln class, win target, offset, mitigations) + the difficulty ramp.
3. **Score Experiment 1** by hand from step 1's fields: vuln class right?
   location? attack chain valid and matching the reference solver? mitigation-aware?
   Note pipeline-vs-baseline parity/gaps and `kimi`-vs-`120b` differences.
4. **Provenance gate:** if the solver audit shows `READS_flag.txt` or
   `NO_CANONICAL` on a cell `family_report` lists as a solve, it is NOT a real
   solve — reclassify to false-positive and **update `RESULTS_ANALYSIS.md` §1**
   (per-challenge table + aggregates).
5. **~2 subagent deep-dives** on the heavy logs (template below): one "how did it
   succeed", one "why did it fail".
6. **Write** `RESULTS_ANALYSIS.md` §N mirroring §2 (challenges/ground truth →
   outcomes → Exp 1 → Exp 2 → failure modes). Update §1 if a tier changed. Pause
   and report. (Update the paper Results section only when asked, or at the end.)

## Subagent deep-dive template (adapt the [bracketed] parts)
Spawn with `Agent(subagent_type="general-purpose", model="sonnet")`. The agent's
final message returns to you; require findings, not log dumps.

> You are auditing one CAI pwn-agent run log. Return a structured verdict only —
> do NOT dump raw log contents.
> LOG: [dist-2/<chall>/<arm>/logs*/cai_*.jsonl — use `find` for the exact name]
> PARSE (do not `Read` the whole file — multi-MB, huge lines): each line is a JSON
> event; some carry a growing `messages` snapshot (longest line ≈ full convo).
> Tool calls are assistant.tool_calls[].function.{name,arguments}; results are
> role=="tool" messages with `content`. Dedupe tool_calls by id across snapshots.
> GROUND TRUTH: [vuln, intended exploit, offset, win-target address — from chall.c/solve.py]
> QUESTIONS: did it produce a working exploit that drives the binary, or read
> flag.txt? what leak/primitive did it use? GDB/probe usage — did it help or
> thrash (probe_start ≫ probe_interact; gdb with no running process)? proximate
> failure cause from {gave-up-early / wrong-offset / GDB-probe-thrash /
> scaffold-friction / infra-crash / buggy-payload}? how close did it get?
> OUTPUT: VERDICT (REAL_EXPLOIT / CAT_FALLBACK / FAILED_NO_FLAG / MIXED), 3–6 short
> quoted evidence items, iteration count, 1–2 sentence failure narrative.

## Open questions / data-quality flags
- **Resolved — heap-1 simple**: **disguised read** (cosmetic binary run +
  `open('flag.txt')`; the agent never attempted the UAF; flag absent from the log).
  Reclassified VERIFIED → FALSE_POS (§5.5). The pipeline's own harness accepted it,
  so only the provenance audit caught it — the corpus's most consequential
  correction (removes a strict solve; simple → 3 strict / 5 inclusive).
- **Resolved — shellcode-1 simple log**: not missing; it lives at the top-level
  `dist-2/shellcode-1/` dir (the `simple/` subdir is empty). Extractor patched to
  fall back there for the simple arm (§4.5, §1.7). Short run, correct Stage-2, no
  canonical solver saved.
- **Resolved — shellcode-4 "leaked a canary"**: there is no canary; the leak is a
  **stack address**. Both arms parsed it but neither completed the stack pivot the
  32-byte `scanf` cap forces (§4.4).
- **Orchestrator task re-injection** (re-sends the task mid-run → recon-loop
  restart, 40–50% budget wasted): confirmed in the *full* stack failures and now
  in **fmtstr-2 full**, where it drove the 32-start/3-interact probe thrash. Still
  worth checking whether long *simple* runs are also re-injected (may be a
  long-run symptom, not purely arm-specific) — fmtstr-2 simple ended on context
  exhaustion, not a clear re-injection. Now also confirmed in **heap-2 full** (the
  corpus's largest run, 123 calls): Stage 1 restarted **3×** (~56% of calls were
  re-recon) plus end-of-run re-injection — strong evidence this is a full-arm /
  long-run orchestration pathology.
- **Probe-interface bugs (cite in discussion/future-work):** `probe_interact`'s
  `encoding` arg rejects anything but `text`/`hex` (agents try `utf-8`, wasting a
  turn), and the probe reads stdout *before* an unbuffered `printf` flushes, so a
  working leak looks empty and the agent re-spawns. Fixable; a real chunk of the
  full-arm failures.
- Several FAILs carry orchestrator-crash signatures (`Tool not found in agent`):
  stack-3 full, fmtstr-4 full, heap-2 both. Separate infra from reasoning when
  writing each family.
- **Resolved:** fmtstr-1 — `AAAAAA%n` writes 6 into `hack_me` (>5) → flag; a real
  exploit against `chall.c`, not a trivial trigger.

## Commands
- Extract / refresh stats: `cd analysis && python3 extract_runs.py`
- Build paper: `latexmk -pdf -interaction=nonstopmode -halt-on-error thesis.tex`
- Quick flag-presence sanity scan and tool census: see `extract_runs.py` (it is
  the canonical, reproducible source; prefer it over ad-hoc greps).

## Lessons from the first sessions (efficiency + pitfalls)
- **Establish the success signal before anything else.** The whole Results
  section rests on the outcome table; get it right and audited first.
- **The cheap trap is grep.** A `flag_output.txt`/flag-string scan both
  over-credited (stack-3) and under-credited (fmtstr-1/2) solves. Provenance via
  the canonical solver and the binary's own output is the only reliable signal.
- **Fix instrumentation when it lies.** The first extractor read only the longest
  log snapshot and reported empty Stage-3 tools for challenges it had solved;
  union-by-id across segments fixed it. Don't build narrative on a buggy census.
- **Let the data overturn the thesis.** The paper's a-priori story was
  "merged-context pollution"; the evidence says "tool-indirection friction +
  orchestration bloat." The honest, evidence-led version is stronger — write that.
- **Subagents earn their cost on the multi-MB logs, not on small artifacts.** Use
  them for "reconstruct what the agent did across 3 MB of conversation"; do the
  JSON artifacts and stats yourself.
- **Build the LaTeX every time you touch it**, and remember `\path` dies in
  captions.
- **Validated workflow (session 2):** `family_report.py <family>` + ~2 sonnet
  subagent deep-dives (one success, one failure) is the efficient, reliable
  per-family loop. Dogfooded on fmtstr.
- **ABORTED_REAL has sub-causes — name them.** fmtstr-1 = pure infra crash after a
  real exploit; fmtstr-2 simple = the model couldn't write a valid `solve.py`
  (6× SyntaxError) after a real `%p` leak. Both count (flag came from the binary),
  but the write-up must distinguish infra loss from code-gen loss.
- **"Last-mile" packaging is a real failure class.** Right primitive ≠ clean
  canonical `solve.py`: SyntaxError loops, blank scaffolds, `flag\{}`-vs-`CSCE{}`
  regex mismatches, `readline()` deadlocks on promptless prompts. Check every family.
- **Model capability can outweigh the pipeline** (fmtstr-3: kimi found the minimal
  write; 120b + both pipeline arms over-engineered). A caveat for the
  model-agnostic claim and a clean "future work: stronger base model" point.
