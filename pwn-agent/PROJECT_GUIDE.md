# PROJECT_GUIDE — Pwn-Agent thesis

> Orientation for Claude Code sessions. A concise `CLAUDE.md` bootstrap already
> exists and auto-loads; it points here. This is the fuller, **agent-editable**
> orientation (the ARS plugin blocks agents from writing `CLAUDE.md` itself, so
> keep evolving notes here and in `analysis/HANDOFF.md`). Read this, then
> `analysis/HANDOFF.md`, to resume the active work.

## What this is
An undergraduate thesis (Universitas Indonesia; author **bimantorow**) written
as a SAGE-template LaTeX journal paper. Content is **English**; the `tex/`
filenames are legacy Indonesian (e.g. `05-strategi-evaluasi.tex`). The subject
is **Pwn-Agent**: a three-stage LLM pipeline — (1) decompilation **readability
refinement**, (2) **vulnerability/attack-chain analysis**, (3) **runtime
exploitation** — built on the CAI framework with IDA Pro MCP and GDB MCP, for
automating Linux x86-64 ELF *pwn* CTF challenges. This is a **deadline-driven
undergrad thesis**: the bar is a defensible, honest pass, not a perfect system.
Honesty over inflation is what survives a defense.

## The goal right now
The system is built. We are **(a) analyzing the test results** into one
reference document and **(b) writing the Results chapter** from it. Do **not**
re-run the pipeline or challenges. Work from the existing run artifacts.

> **ACTIVE (2026-06-07): Experiment 3 — the raw (tool-free) Stage-3 baseline.** A new
> experiment compares the agentic Pwn-Agent against a no-tools one-shot LLM that emits a
> `solve.py` from raw decomp + Stage-2 report alone (`raw_stage3_baseline.py`;
> `results/gpt-oss-120b/<chall>/run_00{1,2,3}/solve.py`). Resume-here todo, locked scoring
> decisions, lessons, and the run recipe: **`analysis/RAW_BASELINE_TODO.md`**; incremental
> analysis: **`analysis/RAW_BASELINE_ANALYSIS.md`**. Status: T1–T3 (stack/fmtstr/shellcode)
> done, **T4 (heap) next**. Headline so far: a tool-free LLM matches the agent's solve ceiling
> and beats it on the harvest-sensitive families; tooling buys reliability, not reach.

## Where everything lives
- **Paper**: `tex/*.tex`, included in order by `thesis.tex`.
  Build: `latexmk -pdf -interaction=nonstopmode -halt-on-error thesis.tex`
  (builds clean to `thesis.pdf`, ~21 pp). Results section: `tex/06-hasil-evaluasi.tex`.
- **Results analysis (source of truth for the chapter)**: `analysis/RESULTS_ANALYSIS.md`.
- **Reproducible extractor**: `analysis/extract_runs.py` → `analysis/run_data.json`.
- **Resume-here status, todo, and playbook**: `analysis/HANDOFF.md`.
- **DATA — a *separate* repo, outside this dir**: `/home/nouxia/src/thesis/test-challs-final/`
  - `private/dist-2/<chall>/{simple,full}/` — end-to-end pipeline runs (the main results). `simple` vs `full` is the Stage-3 GDB ablation.
  - `private/src/<chall>/` — ground truth: `chall.c`, reference `solve.py`, `flag.txt`.
  - `results/<model>/<chall>/run_00N/` — single-shot raw-decomp baseline for Experiment 1; models `gpt-oss-120b` and `kimi-k25`.
  - Challenges: `{stack,shellcode,fmtstr,heap}-{1..4}` = 16 total.

## Locked decisions (do not relitigate without asking the user)
- **Scope: the 16 purpose-built private challenges only.** The 12 NYU/public
  challenges were **not run** = future work. Keep the corpus *description* in the
  paper; scope *executed results* to 16.
- **Main model `gpt-oss-120b`.** `kimi-k25` is only an Experiment-1 analysis
  cross-check.
- **Three-tier success accounting**: `verified` (flag_output.txt content ==
  ground truth) / `aborted-real` (binary produced the flag via the exploit but a
  crash lost it — counts as a solve) / `false-positive` (flag only from
  `cat flag.txt` — excluded). Report **both** strict and inclusive rates.

## Headline findings so far (audit-clean)
- **Exploitation (Exp 2):** simple exploiter (no debugger) **6/16 (3 strict)** ≫
  full exploiter (GDB MCP + probe + scaffold) **2/16**; full's solves are a strict
  subset of simple's. (Inclusive lifted 5→6 by the shellcode-2 simple **harvest
  re-verification** — see below; strict unchanged.) The gap is **tooling-friction**, consistent across families
  via different mechanisms: **scaffold-indirection** (stack — gathers everything,
  never writes the exploit), **probe timing/lifecycle** (fmtstr-2 — reads stdout
  before `printf` flushes, invalid `encoding`, 32-start/3-interact thrash),
  **GDB-no-run misuse** (also heap-2: the one useful fact found post-submit, then
  ignored), the **shell-harvest deadlock** (shellcode — the interactive-shell/REPL
  payoff never EOFs, so the blocking `Popen.read()`/`communicate()` harvest is
  watchdog-killed before the flag persists; killed even reference-correct
  exploits), and **orchestration re-injection bloat** (heap-2 full — 3× Stage-1
  restart, the corpus's largest run). *Not* context pollution. Full fired 46 GDB +
  111 probe ops for zero extra solves.
- **Harvest re-verification (2026-06-06):** the shell-harvest-deadlock claim was
  tested by re-running the agents' own submitted solvers against the binaries with
  **only the output-harvest repaired** (payload/offset/inputs unchanged;
  reproducible via `analysis/verify_harvest.py`). Exactly one cell flips:
  **shellcode-2 simple** used the *reference* exploit (offset 136) and yields the
  flag 6/6 → reclassified **FAIL → ABORTED_REAL** (folded in with a footnote; user
  decision). shellcode-1 (primitive corrupts the flag even when synced),
  shellcode-4 (32-byte cap truncates the single-read payload), and shellcode-2
  *full* (leak-parse aborts before sending) fail *upstream* of the harvest and stay
  FAIL. Net: simple inclusive 5→6, shellcode family simple 0/4→1/4; strict rates
  unchanged.
- **Analysis (Exp 1) — the readability ablation (full-text, all 16; table in
  §6.5).** Two headline results. **(1) Readability does not help:** with the model
  fixed (120b), refined-pipeline chains were **no better than the raw-decomp
  baseline on 14/16, worse on 2 (stack-3, heap-1), better on none** — stack-3's
  refined arms missed the `%a` leak the raw baseline found; heap-1 refined muddled
  the clean UAF. **(2) Model is the lever:** kimi **15/16**, decisively better on
  the 3 "trap" challenges (fmtstr-3 minimal write, shellcode-4 pivot, heap-3
  `win()`), more precise, **0 empty reports vs 120b's 6**. (Lone reversal: stack-3,
  120b's best > kimi.) Caveats: single-shot baseline vs agentic Stage-2 — the
  refined arm had *more* resources and still didn't win, so the null is
  conservative; small-binary ceiling effect. Readability's value is human
  auditability, not LLM correctness.
- **Recurring across families:** infra fragility (ABORTED_REAL = real flag, crash
  before persist); **last-mile `solve.py` packaging** failures; and **disguised
  file reads** (stack-3 and heap-1 simple — the latter even passed the pipeline's
  own harness, so only the provenance audit caught it). Provenance > presence.
- By family (simple, inclusive): stack 3/4, fmtstr 2/4, shellcode 1/4, heap 0/4.

## Working rules (learned the hard way — follow these)
1. **Provenance > presence. Never score a solve from a flag string alone.** A
   solve counts only if the canonical `solve.py` **drives the binary**. The
   agent has local `flag.txt` and frequently `cat`s it (false positive — caught
   stack-3 simple, shellcode-3). `flag_output.txt` must *content-match* ground
   truth (heap-1 full wrote `flag{test}`). Audit every claimed solve's `solve.py`.
2. **Neither the user's from-memory table nor a naive `flag_output.txt` scan is
   trustworthy** — both were wrong in *both* directions. The logs + artifacts are
   the truth.
3. **Parsing CAI `*.jsonl` logs:** each line is an event; some carry a *growing*
   `messages` snapshot; tool calls are `assistant.tool_calls[].function.name`,
   results are `role:"tool"` messages. Each stage is a *separate* sub-agent
   conversation, so **union tool calls by `id` across all snapshots/segments** —
   the "longest snapshot" alone undercounts. See `extract_runs.py`.
4. **Hybrid log strategy (user-authorized):** main agent handles structured
   artifacts (vuln reports, solve.py) + programmatic stats; spawn **sonnet
   general-purpose subagents** for heavy (3–10 MB) log deep-dives, asking for
   structured returns, not log dumps.
5. **LaTeX gotchas:** escape `%` as `\%`; wrap underscore-bearing identifiers in
   `\path{...}` in *body text* but **use `\texttt{...}` with escaped `\_` inside
   captions/section titles** (`\path` is fragile in moving arguments); don't
   print literal flag strings (underscores). Always rebuild to verify.
6. **Write guards:** the auto-memory dir (`~/.claude/.../memory`) and `CLAUDE.md`
   are write-blocked for agents by the ARS plugin. Put durable notes in
   `analysis/` and this file.

## Writing style
Match the existing `tex/` prose: academic, no colon-led lists, `\textit{pwn}`.
Let the data lead the claims; surface negative results plainly (the simple≫full
result and the Exp-1 parity are *features*, not problems to hide).
