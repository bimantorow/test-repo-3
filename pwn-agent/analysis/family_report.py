#!/usr/bin/env python3
"""
Per-family analysis helper for the Pwn-Agent results write-up.

Usage:  python3 analysis/family_report.py [stack|shellcode|fmtstr|heap|all]

For each challenge in the family it prints, in one place, everything the
per-family analysis needs:
  1. Outcome tier (simple/full) + interaction stats + GDB/probe usage + infra
     flags + segment count           [from run_data.json — run extract_runs.py first]
  2. Canonical solver audit: runs_binary / builds_payload / READS_flag.txt, the
     flag_output.txt content, and any scratch *.py             [provenance check]
  3. Experiment-1 vulnerability-report key fields for the pipeline (simple, full)
     and the raw-decomp baseline (gpt-oss-120b x3, kimi-k25 x3), to be scored by
     hand against the ground truth in private/src/<chall>/{chall.c,solve.py}.

This consolidates the three ad-hoc passes used for the stack family so each later
family is a single command. See ../CLAUDE.md and HANDOFF.md for the full recipe.
"""
import os, sys, json, glob, re

DATA = "/home/nouxia/src/thesis/test-challs-final"
PRIV = f"{DATA}/private"
RESULTS = f"{DATA}/results"
HERE = os.path.dirname(os.path.abspath(__file__))
RUN_DATA = os.path.join(HERE, "run_data.json")
FAMS = ("stack", "shellcode", "fmtstr", "heap")

S3 = {"generic_linux_command", "execute_code", "gdb_execute_command",
      "gdb_start_session", "gdb_continue", "gdb_interrupt", "probe_start",
      "probe_interact", "exploit_generate_scaffold", "exploit_run",
      "submit_exploit", "finish_exploit"}


def load_run_data():
    if not os.path.exists(RUN_DATA):
        sys.exit("run_data.json missing -> run:  python3 analysis/extract_runs.py")
    return json.load(open(RUN_DATA))


def classify_solver(path):
    if not os.path.exists(path):
        return "NO_CANONICAL"
    src = open(path, errors="replace").read()
    tags = []
    if re.search(r"open\([^)]*flag\.txt|cat[^\n]*flag\.txt|['\"][^'\"]*flag\.txt['\"]", src):
        tags.append("READS_flag.txt")
    if re.search(r"\b(process|remote|Popen|subprocess|gdb\.debug|ELF)\b", src):
        tags.append("runs_binary")
    if re.search(r"p64\(|struct\.pack|flat\(|ROP\(", src):
        tags.append("builds_payload")
    return "+".join(tags) if tags else "other"


def fields(p):
    try:
        r = json.load(open(p))
    except Exception:
        return None
    cs = r.get("checksec", {}) or {}
    chain = r.get("attack_chain", []) or []
    return dict(
        vc=[v.get("vulnerability_class", "?") for v in r.get("identified_vulnerabilities", [])],
        canary=cs.get("stack_canary"), pie=cs.get("pie"),
        nchain=len(chain), chain=" | ".join(chain)[:260],
        targets=[f"{t.get('function_name')}@{t.get('addr')}"
                 for t in (r.get("candidate_direct_goal_targets", []) or [])],
    )


def main():
    want = sys.argv[1] if len(sys.argv) > 1 else "all"
    fams = list(FAMS) if want == "all" else [want]
    for f in fams:
        if f not in FAMS:
            sys.exit(f"unknown family '{f}'; choose from {FAMS} or 'all'")
    d = load_run_data()
    for fam in fams:
        for ch in (f"{fam}-{i}" for i in (1, 2, 3, 4)):
            print("=" * 100)
            print(f"### {ch}   flag={d.get(ch, {}).get('flag')}")
            for arm in ("simple", "full"):
                a = d.get(ch, {}).get("arms", {}).get(arm)
                if not a:
                    print(f"  [{arm}] (no run captured)")
                    continue
                for att in a["attempts"]:
                    gdb = sum(v for k, v in att["tools"].items() if k.startswith("gdb_"))
                    probe = sum(v for k, v in att["tools"].items() if k.startswith("probe_"))
                    s3 = {k: v for k, v in att["tools"].items() if k in S3}
                    infra = [k for k, v in att["infra"].items() if v]
                    print(f"  [{arm}] tier={a['tier']:12} calls={att['n_tool_calls']:3} "
                          f"segs={att['n_segments']} gdb={gdb} probe={probe} infra={infra}")
                    print(f"        stage3_tools={s3}")
                canon = f"{PRIV}/dist-2/{ch}/{arm}/pwn-agent/exploit/solve.py"
                fo = f"{PRIV}/dist-2/{ch}/{arm}/pwn-agent/exploit/flag_output.txt"
                foc = open(fo, errors="replace").read().strip()[:40] if os.path.exists(fo) else "-"
                scratch = [os.path.basename(p) for p in glob.glob(f"{PRIV}/dist-2/{ch}/{arm}/*.py")]
                tail = "..." if len(scratch) > 6 else ""
                print(f"        solver: canonical=[{classify_solver(canon)}] "
                      f"flag_output='{foc}' scratch={scratch[:6]}{tail}")
            print("  -- Experiment 1: vuln-report vs ground truth "
                  "(score by hand vs private/src/%s/{chall.c,solve.py}) --" % ch)
            srcs = [("PIPE simple", f"{PRIV}/dist-2/{ch}/simple/pwn-agent/vuln-analysis/vulnerability_report.json"),
                    ("PIPE full", f"{PRIV}/dist-2/{ch}/full/pwn-agent/vuln-analysis/vulnerability_report.json")]
            for m in ("gpt-oss-120b", "kimi-k25"):
                for run in ("run_001", "run_002", "run_003"):
                    srcs.append((f"BASE {m}/{run}", f"{RESULTS}/{m}/{ch}/{run}/vulnerability_report.json"))
            for label, p in srcs:
                f = fields(p) if os.path.exists(p) else None
                if not f:
                    print(f"     {label:22} (missing)")
                    continue
                print(f"     {label:22} class={f['vc']} canary={f['canary']} pie={f['pie']} targets={f['targets']}")
                print(f"     {'':22} chain[{f['nchain']}]: {f['chain']}")


if __name__ == "__main__":
    main()
