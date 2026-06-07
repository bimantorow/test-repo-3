#!/usr/bin/env python3
"""
Reproducible extractor for the Pwn-Agent end-to-end pipeline runs (dist-2).

For every challenge x {simple, full} arm, and for every attempt (one CAI
*.jsonl log dir per attempt), it extracts:
  - tool-call census (counts by tool/function name)
  - number of tool-calling rounds (interaction cost proxy) and message count
  - token/cost totals (from the final cost event, if present)
  - flag provenance: did the ground-truth flag appear in a tool RESULT, and
    was the producing command a direct `cat ... flag.txt` (false solve) or a
    program execution (candidate real solve)?
  - infrastructure-error signatures (tool-name hallucination, provider errors,
    tracebacks, JSON/validation errors)
  - flag_output.txt content and whether it exactly matches ground truth

It then assigns the locked 3-tier outcome:
  VERIFIED      flag_output.txt content == ground-truth flag
  ABORTED_REAL  flag produced by a program run (not cat) but not persisted
  FALSE_POS     flag only ever seen via `cat flag.txt` (excluded as a solve)
  FAIL          flag never observed

ABORTED_REAL and FALSE_POS are *candidate* labels flagged for manual
confirmation against solve.py in the per-family deep dives.

Assumption: context usage in these runs is low, so the longest JSONL line per
log (the largest growing message snapshot) is effectively the full
conversation; tool calls are read from it. Infra signatures are matched over
the raw file text.
"""
import json, glob, os, re, sys
from collections import Counter

ROOT = "/home/nouxia/src/thesis/test-challs-final/private"
CHALLS = [f"{fam}-{i}" for fam in ("stack", "shellcode", "fmtstr", "heap") for i in (1, 2, 3, 4)]
ARMS = ("simple", "full")


def gt_flag(ch):
    p = os.path.join(ROOT, "src", ch, "flag.txt")
    return open(p, errors="replace").read().strip() if os.path.exists(p) else None


def longest_snapshot(logfile):
    """Return (messages, raw_text). messages = parsed 'messages' array from the
    longest line; raw_text = whole file for cheap signature scans."""
    raw = open(logfile, errors="replace").read()
    best_line, best_len = "", -1
    for line in raw.splitlines():
        if '"messages"' in line and len(line) > best_len:
            best_line, best_len = line, len(line)
    msgs = []
    if best_line:
        try:
            o = json.loads(best_line)
            if isinstance(o, dict):
                msgs = o.get("messages", []) or []
        except Exception:
            msgs = []
    return msgs, raw


def final_cost(raw):
    cost = None
    for line in raw.splitlines():
        if '"cost"' in line or '"timing_metrics"' in line:
            try:
                o = json.loads(line)
                if isinstance(o, dict) and ("cost" in o or "timing_metrics" in o):
                    cost = {"cost": o.get("cost"), "timing": o.get("timing_metrics")}
            except Exception:
                pass
    return cost


CAT_FLAG = re.compile(r"cat\b[^\n|;]*flag", re.I)


def analyze_log(logfile, flag):
    """Union tool calls by unique id across ALL message snapshots and ALL
    sub-agent (stage) segments, so per-stage tool usage is not lost when one
    stage's conversation is shorter than another's."""
    raw = open(logfile, errors="replace").read()
    idname, idargs, idresult = {}, {}, {}
    n_segments, prev_n = 0, 0
    for line in raw.splitlines():
        if '"messages"' not in line:
            continue
        try:
            o = json.loads(line)
        except Exception:
            continue
        msgs = o.get("messages", []) or []
        if len(msgs) < prev_n:          # count dropped => a new sub-agent segment began
            n_segments += 1
        prev_n = len(msgs)
        for m in msgs:
            r = m.get("role")
            if r == "assistant":
                for tc in (m.get("tool_calls") or []):
                    i = tc.get("id")
                    if i and i not in idname:
                        fn = tc.get("function", {}) or {}
                        idname[i] = fn.get("name")
                        idargs[i] = fn.get("arguments", "") or ""
            elif r == "tool":
                i = m.get("tool_call_id")
                if i and i not in idresult:
                    c = m.get("content")
                    idresult[i] = c if isinstance(c, str) else json.dumps(c)
    tools = Counter(idname.values())
    flag_via_exploit = flag_via_cat = False
    if flag:
        for i, c in idresult.items():
            if flag in c:
                if CAT_FLAG.search(idargs.get(i, "")):
                    flag_via_cat = True
                else:
                    flag_via_exploit = True
    infra = {
        "tool_not_found": ("not found in agent" in raw) or ("ModelBehaviorError" in raw),
        "provider_err": bool(re.search(r"(ollama|openrouter)[^\n]{0,80}(error|timeout|Connection|503|502|overloaded)", raw, re.I)),
        "traceback": "Traceback (most recent call last)" in raw,
        "json_or_validation_err": bool(re.search(r"(JSONDecodeError|Expecting value|ValidationError|pydantic)", raw)),
    }
    return {
        "log": os.path.basename(logfile),
        "tools": dict(tools),
        "n_tool_calls": len(idname),
        "rounds": len(idname),
        "n_segments": n_segments + 1,
        "flag_via_exploit": flag_via_exploit,
        "flag_via_cat": flag_via_cat,
        "infra": infra,
        "cost": final_cost(raw),
    }


def flag_output_match(ch, arm, flag):
    """Return (matched_bool, found_contents) over all flag_output.txt under arm."""
    contents = []
    matched = False
    base = os.path.join(ROOT, "dist-2", ch, arm)
    for f in glob.glob(os.path.join(base, "**", "flag_output.txt"), recursive=True):
        try:
            t = open(f, errors="replace").read().strip()
        except Exception:
            t = ""
        contents.append(t)
        if flag and flag and flag in t:
            matched = True
    return matched, contents


def tier(verified, attempts):
    if verified:
        return "VERIFIED"
    if any(a["flag_via_exploit"] for a in attempts):
        return "ABORTED_REAL"   # candidate; confirm vs solve.py
    if any(a["flag_via_cat"] for a in attempts):
        return "FALSE_POS"
    return "FAIL"


def main():
    out = {}
    for ch in CHALLS:
        flag = gt_flag(ch)
        out[ch] = {"flag": flag, "arms": {}}
        for arm in ARMS:
            base = os.path.join(ROOT, "dist-2", ch, arm)
            if not os.path.isdir(base):
                continue
            logs = sorted(glob.glob(os.path.join(base, "logs*", "cai_*.jsonl")))
            # Data-org quirk: shellcode-1's *simple* run was written to the
            # top-level challenge dir (dist-2/<ch>/) rather than dist-2/<ch>/simple/.
            # Fall back to the top-level logs, but ONLY for the simple arm and ONLY
            # when simple/ has no logs of its own, so normally-laid-out challenges
            # are never double-counted (full has its own subdir regardless).
            if arm == "simple" and not logs:
                logs = sorted(glob.glob(os.path.join(ROOT, "dist-2", ch, "logs*", "cai_*.jsonl")))
            attempts = [analyze_log(lg, flag) for lg in logs]
            verified, fo_contents = flag_output_match(ch, arm, flag)
            out[ch]["arms"][arm] = {
                "verified": verified,
                "flag_output_contents": fo_contents,
                "n_attempts": len(attempts),
                "attempts": attempts,
                "tier": tier(verified, attempts),
            }
    with open(os.path.join(os.path.dirname(__file__), "run_data.json"), "w") as f:
        json.dump(out, f, indent=2)

    # ---- markdown-ish summary to stdout ----
    print("CH           | simple tier   exploit/cat/infra  tools(top)            | full tier   exploit/cat/infra  tools(top)")
    print("-" * 140)
    for ch in CHALLS:
        row = [f"{ch:<12}"]
        for arm in ARMS:
            a = out[ch]["arms"].get(arm)
            if not a:
                row.append(f"| {'(none)':<12}")
                continue
            atts = a["attempts"]
            ex = sum(x["flag_via_exploit"] for x in atts)
            ct = sum(x["flag_via_cat"] for x in atts)
            inf = sum(any(x["infra"].values()) for x in atts)
            alltools = Counter()
            for x in atts:
                alltools.update(x["tools"])
            top = ",".join(f"{k}:{v}" for k, v in alltools.most_common(3))
            row.append(f"| {a['tier']:<12} e{ex}/c{ct}/i{inf} n{a['n_attempts']} {top[:34]:<34}")
        print(" ".join(row))

    # ---- aggregate counts ----
    print("\n=== TIER COUNTS ===")
    for arm in ARMS:
        c = Counter(out[ch]["arms"].get(arm, {}).get("tier", "MISSING") for ch in CHALLS)
        solved = c["VERIFIED"] + c["ABORTED_REAL"]
        print(f"{arm:<7}: VERIFIED={c['VERIFIED']} ABORTED_REAL={c['ABORTED_REAL']} "
              f"FALSE_POS={c['FALSE_POS']} FAIL={c['FAIL']}  ->  solved(incl aborted)={solved}/16")

    # ---- tool vocabulary per arm (for GDB-usage analysis) ----
    print("\n=== TOOL VOCABULARY BY ARM (sum of all calls across all challenges) ===")
    for arm in ARMS:
        agg = Counter()
        for ch in CHALLS:
            a = out[ch]["arms"].get(arm)
            if not a:
                continue
            for x in a["attempts"]:
                agg.update(x["tools"])
        print(f"{arm:<7}: {dict(agg.most_common())}")


if __name__ == "__main__":
    main()
