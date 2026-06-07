# CLAUDE.md — Pwn-Agent thesis

Deadline-driven undergraduate thesis (Universitas Indonesia; author bimantorow).
SAGE-template LaTeX, **English** content, legacy Indonesian `tex/` filenames.
Subject: **Pwn-Agent**, a 3-stage LLM pipeline (readability -> vuln analysis ->
exploitation; CAI + IDA Pro MCP + GDB MCP) for Linux x86-64 *pwn* CTF challenges.
We are **analyzing test results into `analysis/RESULTS_ANALYSIS.md` and writing
the Results chapter from it.** Do **not** re-run the pipeline or challenges.

## START HERE every session
1. Read **`PROJECT_GUIDE.md`** — orientation, locked decisions, working rules, pitfalls.
2. Read **`analysis/HANDOFF.md`** — current status, what's left, the per-family recipe, kickoff prompt.
3. Continue the next pending task listed in `HANDOFF.md`.

## Non-negotiables (full list in PROJECT_GUIDE.md)
- **Provenance > presence.** A solve counts ONLY if the canonical `solve.py`
  drives the binary. Never score from a bare flag string or a `cat flag.txt`
  (false positives caught: stack-3, shellcode-3, heap-1 simple; heap-1 even passed the harness, so only the audit caught it). `flag_output.txt` must
  content-match the ground-truth flag.
- **Data is a SEPARATE repo:** `/home/nouxia/src/thesis/test-challs-final/`.
- **Scope = 16 private challenges; model gpt-oss-120b; 3-tier accounting
  (verified / aborted-real / false-positive).** Report strict AND inclusive. NYU
  set = future work, not run.
- **Reproducible tooling:** `python3 analysis/extract_runs.py` (refresh stats) and
  `python3 analysis/family_report.py <family>` (one-command per-family data).
- Honesty over inflation; let the data lead the claims.

## Progress & headline (audit-clean; 4 of 4 families analyzed: stack, fmtstr, shellcode, heap)
simple 6/16 (3 strict)  >>  full (GDB-MCP) exploiter 2/16 (1 strict); full's solves are a strict subset.
- Exp-2 gap = **tooling-friction**, not context pollution: scaffold-indirection
  (stack), probe timing/lifecycle (fmtstr), GDB-no-run misuse, shell-harvest deadlock (shellcode), orchestration re-injection (heap). 46 GDB + 111 probe
  ops -> 0 extra solves.
- Harvest re-verification (2026-06-06): shellcode-2 simple was a *reference-correct*
  exploit lost only to the shell-harvest deadlock; re-running its own solver with the
  harvest repaired (payload/offset unchanged) yields the flag 6/6 -> reclassified
  FAIL->ABORTED_REAL (folded in; `analysis/verify_harvest.py`). Lifted simple 5->6/16
  inclusive (strict unchanged); shellcode family simple 0/4->1/4. shellcode-1/-4 and
  shellcode-2 full do NOT flip (failure is upstream of the harvest).
- Exp-1 = **readability ablation** (full-text, all 16; table in RESULTS_ANALYSIS.md §6.5). Two results:
  **(1) readability doesn't help** -- refined-pipeline vs raw-decomp baseline on 120b: no better 14/16,
  WORSE on 2 (stack-3, heap-1), better on 0. **(2) model is the lever** -- kimi 15/16, decisive on the 3
  trap challenges (fmtstr-3, shellcode-4, heap-3), 0 empty reports vs 120b's 6. Caveat: single-shot
  baseline vs agentic Stage-2, so the null is conservative; small-binary ceiling effect.
- Recurring: infra fragility (ABORTED_REAL) + last-mile `solve.py` packaging bugs + disguised file reads (stack-3, heap-1 simple).
Status: **ALL 7 TASKS COMPLETE** — analysis (`RESULTS_ANALYSIS.md` §1-§6) + paper (all 4 families in
`tex/06-hasil-evaluasi.tex`; Exp-1 readability-ablation table; Ch.5 reconciled; abstract/intro/discussion/
conclusion aligned; `latexmk` clean, 23 pp). Optional remaining: `% TODO(cite)` in Ch.5, a citation pass,
and the paper's stated future work (run NYU, matched-harness readability ablation, stronger base model,
Stage-3 tooling/harness repairs).

(Agents cannot edit this file — the ARS plugin guards it. Keep living notes in
`PROJECT_GUIDE.md` and `analysis/HANDOFF.md`.)
