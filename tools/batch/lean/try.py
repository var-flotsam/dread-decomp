#!/usr/bin/env python3
"""try.py <file.cpp> [--full]: tools/trymatch.py with short output, for agents.

Prints each function's summary line (MATCH / similarity / differing insns), its RELOC, TAG, STATIC and
UNCHECKED lines, and only the differing instructions with one line of context, at most 30 diff lines per function (--full: all).
A build failure prints the first 20 error lines. Objects go under build/lean/obj/<file stem>/ so
parallel agents never share one. Exit status as trymatch: 0 all match, 1 differs, 2 build failure.
The text is a worker's, so trymatch compiles it with --model-output: the shorter time limit for a model's text
(tools/dread/limited.py, MODEL_COMPILE_TIMEOUT), past which, or past the memory limit, trymatch prints a LIMIT
line and the run is a build failure.

The attempt cap. While a function's job is running (coord.py wave gave it a budget), each run that builds
and is graded is one attempt. try.py counts them in build/lean/attempts/<addr>.json and ends every run
with an ATTEMPT line: how many are graded, the best score, how many are left. When the budget is spent it
does not build any more (BUDGET SPENT, exit status 3). A MATCH with a RELOC, TAG, STATIC or UNCHECKED line
under it (a wrong relocation target, instance call, destructor or static initial value, an address a tag
shares with another function, a static the tree names at two addresses, or unchecked references above the
function's ceiling: what check.py refuses; trymatch.py, issues #1172 and #1255) is graded as no match. What does not count: a build failure (as many as the
budget are free, then each one counts), CONFIRM runs after a match (declfile.py's fixes are graded again),
and a run that crashed before grading (a traceback and no summary line for the function; the tool failed, not
the text): it prints RUN CRASHED, charges nothing and caches nothing, so rerun it. A run that fails on a file
missing under it (a traceback or a build failure that names a missing file: another worker's file deleted
while the tree-wide checks read src/) is made once more at once, and only the second run is graded (RETRIED).
Outside a running job (coord.py land, a hand run) nothing is counted. The count also keeps the file last
graded (`file`): coord.py rebuilds the result of a worker that ended without writing one from it. With it the
sha256 of that file's bytes as try.py read them before grading (`last_sha`, a text already graded included) and the
run (`started`, from config.json): finish.py puts the committed text back in a last-mile target only when the
record is this run's and the file still holds exactly that text.

The early stop (#1184). A run may set a line in config.json (`early_stop`: {"after": N, "under": S}, from
prepare.py --early-stop-after/--early-stop-under): once a job has N graded attempts without a match and its best
score is under S%, the job ends there, as if its budget were spent (EARLY STOP, exit status 3), and the count
records `ended_early`. Without the key nothing changes. The line comes from the runs' own record
(tools/batch/lean/outcomes.py, "Early stop"): how often a job whose best was that low after N attempts went on
to match.

A text already graded. Within one run, a function's text that is the same as one try.py has graded for that
function (comments and whitespace aside, with the same extra compiler flags) is not built again and costs no
attempt: try.py prints `ALREADY GRADED: <that run's result>` and the output it printed then, with the exit
status it had then. That covers a retry job that grades its starting draft first.

The verifiers. While a lean run is set up (build/lean/config.json or queue.json exists), try.py first checks
that no verifier file (verifiers.py: this file, trymatch.py and what they load) differs from the hash
prepare.py recorded or from the committed version; if one does, it grades nothing, names the file and exits
with status 4.

The model. The count records the model of the job it belongs to (`model`, the queue entry's `running_model`:
coord.py wave's choice), so outcomes.py can read each job's model from the count alone, the queue gone.
"""
import hashlib
import json
import re
import subprocess
import sys
from pathlib import Path

KIT = Path(__file__).resolve().parent
sys.path.insert(0, str(KIT))
import verifiers  # noqa: E402  (this folder)

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "build" / "lean"
CAP = 30
CONFIRM = 2   # runs after a match that do not count
REFUSED = 4   # exit status when a verifier file changed
SUMMARY = re.compile(r"^\s*(MATCH|[\d.]+%)\s+0x([0-9a-f]+)\s")
# C++ tokens, longest first, so that `x + +y` and `x++y` stay apart once the spaces are dropped.
TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[A-Za-z_0-9.]+|->\*?|\+\+|--|<<=|>>=|<<|>>|<=|>=|'
                   r'==|!=|&&|\|\||::|##|[-+*/%&|^]=|\S')
COMMENT = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/', re.S)


def normalised(text):
    """The text's tokens without comments and whitespace: two texts that differ only there give the same."""
    text = COMMENT.sub(lambda m: m.group(0) if m.group(0)[0] in "\"'" else " ", text)
    return " ".join(TOKEN.findall(text))


def text_key(src, flags):
    """The key a graded text is remembered by: its normalised source and the extra compiler flags."""
    try:
        text = Path(src).read_text(encoding="utf-8", errors="replace")
    except OSError:
        return None
    return hashlib.sha256((normalised(text) + "\0" + "\0".join(flags)).encode()).hexdigest()


def load_seen(addr, run, out=None):
    """The texts graded for `addr` in this run (`run`: config.json's `started`): {"run", "texts": {key: result}}.
    A file left by an earlier run is not this run's."""
    path = (out or OUT) / "attempts" / f"{addr}.seen.json"
    try:
        seen = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        seen = {}
    if seen.get("run") != run or not isinstance(seen.get("texts"), dict):
        seen = {"run": run, "texts": {}}
    return seen, path


def already_line(prev):
    """The line that opens the output of a text graded before."""
    what = ("a build failure" if prev["returncode"] == 2 else
            f"{prev['score']:.1f}%" + (f", KIND {prev['kind']}" if prev.get("kind") else "") +
            (" (MATCH)" if prev.get("match") else ""))
    return (f"ALREADY GRADED: {what}, in job {prev['job'] + 1} after {prev['graded']} graded attempt(s). The same "
            "text (comments and whitespace aside) is not built again and costs no attempt; its output then:")


def config():
    try:
        return json.loads((OUT / "config.json").read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return {}


def verifier_refusal():
    """Why try.py must not grade (a verifier file changed), or None. Checked only while a lean run is set up."""
    if not (OUT / "config.json").exists() and not (OUT / "queue.json").exists():
        return None
    return verifiers.refusal(config(), ROOT)


def job_of(src, queue):
    """The running queue entry that `src` is the source of, or None: by the file name's address suffix
    (`..._l<last six digits>.cpp`, or `<addr>.cpp` for a draft), else by the function the text defines."""
    running = [e for e in queue if e.get("status") == "running" and e.get("budget")]
    stem = Path(src).stem
    m = re.search(r"_l([0-9a-f]{6})$", stem)
    found = [e for e in running if e["addr"] == stem.replace("fn_", "") or (m and e["addr"][-6:] == m.group(1))]
    if len(found) != 1:
        try:
            text = Path(src).read_text(encoding="utf-8", errors="replace")
        except OSError:
            text = ""
        found = [e for e in found or running
                 if re.search(rf"^[A-Za-z_][^;\n]*\bfn_{e['addr']}\s*\([^;]*$", text, re.M)]
    return found[0] if len(found) == 1 else None


def repo_path(src):
    """src as a path from the repository root with forward slashes, or as given when it is outside."""
    try:
        return Path(src).resolve().relative_to(ROOT.resolve()).as_posix()
    except ValueError:
        return Path(src).as_posix()


def early_line(cfg):
    """The run's early-stop line, {"after": N, "under": S} (config.json `early_stop`), or None when it sets none."""
    line = (cfg or {}).get("early_stop") or {}
    try:
        after, under = int(line["after"]), float(line["under"])
    except (KeyError, TypeError, ValueError):
        return None
    return {"after": after, "under": under} if after >= 1 and under > 0 else None


def load_state(entry, out=None, cfg=None):
    """This job's count so far. A count left by an earlier job of the same function is not this job's. The run's
    early-stop line (config.json) goes into the count, so spent() and count() read it from there."""
    job = len(entry.get("attempts") or [])
    path = (out or OUT) / "attempts" / f"{entry['addr']}.json"
    try:
        state = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        state = {}
    if state.get("job") != job:
        state = {"addr": entry["addr"], "job": job, "graded": [], "build_failures": 0, "confirm": 0}
    state["budget"] = int(entry["budget"])
    state["model"] = entry.get("running_model")
    state["early_stop"] = early_line(config() if cfg is None else cfg)
    return state, path


def spent(state):
    """Why try.py will not grade now, or None."""
    matched = any(g["match"] for g in state["graded"])
    if matched and state["confirm"] >= CONFIRM:
        return "the function matched and the confirmation runs are used"
    if not matched and len(state["graded"]) >= state["budget"]:
        return f"{len(state['graded'])} of {state['budget']} attempts are graded"
    return None if matched else early(state)


def best(state):
    return max((g["score"] for g in state["graded"]), default=0.0)


def early(state):
    """Why the job ends before its budget is spent (the run's early-stop line), or None."""
    line = state.get("early_stop")
    n = len(state["graded"])
    if not line or n < line["after"] or n >= state["budget"] or best(state) >= line["under"]:
        return None
    return (f"the best after {n} graded attempt(s) is {best(state):.1f}%, under the run's early-stop line "
            f"({line['under']:g}% after {line['after']}; config.json)")


def spent_line(state, why):
    last = state["graded"][-1] if state["graded"] else {}
    head = "EARLY STOP" if state.get("ended_early") or early(state) else "BUDGET SPENT"
    return (f"{head}: {why} (best {best(state):.1f}%, last KIND {last.get('kind') or 'n/a'}). try.py did not "
            "build. Write the result now (worker.md, step 5).")


def grade_of(lines, addr, returncode):
    """(score 0-100, KIND, match) of the function at addr in trymatch's output."""
    score, kind, match, own = 0.0, "", False, False
    for l in lines:
        m = SUMMARY.match(l)
        if m:
            own = m.group(2) == addr
            if own:
                match = m.group(1) == "MATCH"
                score = 100.0 if match else float(m.group(1).rstrip("%"))
        elif own and l.startswith("  KIND"):
            kind = l.split(None, 1)[1].strip()
        # not "  TAG-KNOWN" or "  STATIC-NEW", which check.py lets pass
        elif own and l.startswith(("  RELOC", "  TAG ", "  STATIC ", "  UNCHECKED ")):
            match = False
    return score, kind, match and returncode == 0


def crashed(lines, addr, returncode):
    """True when trymatch died before grading this function: a return code other than 0 and 2 (2 is a build
    failure; 1 counts only with a Python traceback in the output) and no summary line for addr. Such a run says nothing about the text, so it is not an attempt."""
    if returncode in (0, 2):
        return False
    if returncode == 1 and not any("Traceback (most recent call last)" in l for l in lines):
        return False   # an ordinary "differs" exit that printed no summary is still graded as before
    return not any((m := SUMMARY.match(l)) and m.group(2) == addr for l in lines)


# A file the run read went away under it: Python's FileNotFoundError (the tree-wide checks list src/, then read each
# file) or the compiler's or the OS's message for a missing file.
VANISHED = re.compile(r"FileNotFoundError|No such file or directory|file not found|cannot find the (?:file|path)",
                      re.I)


def vanished(lines, returncode):
    """True when a run failed (not 0, not an ordinary `differs` exit 1 without a traceback) and its output says a
    file it read was missing: another worker's file deleted during the run, most likely (several workers add and
    delete files under src/ in one worktree). main() runs it once more and grades only that second run, so the
    failure costs no attempt and no free build failure; a text's own missing include fails the second run the same
    way and is graded as before."""
    if returncode == 0:
        return False
    if returncode == 1 and not any("Traceback (most recent call last)" in l for l in lines):
        return False
    return any(VANISHED.search(l) for l in lines)


RETRIED_LINE = ("RETRIED: the first run failed on a file that was missing ({}), most likely another worker's file "
                "deleted during the run; only the run below is graded.")


CRASHED_LINE = ("RUN CRASHED before grading (not an attempt, not recorded): the tool failed, not your text. "
                "Rerun the same command.")


def count(state, lines, returncode):
    """Add this run to the count; the line that ends its output."""
    n, budget = len(state["graded"]), state["budget"]
    if any(g["match"] for g in state["graded"]):
        state["confirm"] += 1
        left = CONFIRM - state["confirm"]
        return f"CONFIRM run {state['confirm']} of {CONFIRM} after the match (not an attempt); {left} left."
    if returncode == 2:
        state["build_failures"] += 1
        free = budget - state["build_failures"]
        if free >= 0:
            return (f"BUILD FAILURE {state['build_failures']} (not an attempt; {free} more are free, then each one "
                    f"counts). ATTEMPT {n} of {budget} graded.")
        score, kind, match = 0.0, "build failure", False
    else:
        score, kind, match = grade_of(lines, state["addr"], returncode)
    state["graded"].append({"score": score, "kind": kind, "match": match})
    n += 1
    if match:
        return (f"ATTEMPT {n} of {budget}: MATCH. Run declfile.py and fix what it lists; {CONFIRM} confirmation runs "
                "are free.")
    if n >= budget:
        return (f"ATTEMPT {n} of {budget} graded (best {best(state):.1f}%): the budget is spent. Write the result now "
                "(worker.md, step 5); try.py will not grade this function again.")
    why = early(state)
    if why:
        state["ended_early"] = {"after": n, "best": best(state), "under": state["early_stop"]["under"]}
        return (f"ATTEMPT {n} of {budget} graded. EARLY STOP: {why}, so this job ends here and its other "
                f"{budget - n} attempt(s) are not spent. Write the result now (worker.md, step 5); try.py will not "
                "grade this function again.")
    return f"ATTEMPT {n} of {budget} graded (best {best(state):.1f}%). {budget - n} left."


def note_text(state, src, started=None):
    """The file this job grades (what coord.py rebuilds a result from when a worker writes none), the sha256 of its
    bytes as read before trymatch runs, so the text graded (`last_sha`: finish.py puts the committed text back in a
    last-mile target only over it), and the run it belongs to (config.json `started`)."""
    state["file"] = repo_path(src)
    state["started"] = started
    try:
        state["last_sha"] = hashlib.sha256(Path(src).read_bytes()).hexdigest()
    except OSError:
        state["last_sha"] = None


def main():
    args = [x for x in sys.argv[1:] if x != "--full"]
    full = "--full" in sys.argv
    src = args[0]
    refused = verifier_refusal()
    if refused:
        print(refused)
        return REFUSED
    entry = state = None
    if (OUT / "queue.json").exists():
        entry = job_of(src, json.loads((OUT / "queue.json").read_text(encoding="utf-8")))
    if entry:
        state, state_path = load_state(entry)
        why = spent(state)
        if why:
            print(spent_line(state, why))
            return 3
        key = text_key(src, args[1:])
        seen, seen_path = load_seen(entry["addr"], config().get("started"))
        prev = seen["texts"].get(key) if key else None
        if prev:
            note_text(state, src, config().get("started"))
            state_path.parent.mkdir(parents=True, exist_ok=True)
            state_path.write_text(json.dumps(state), encoding="utf-8")
            print(already_line(prev))
            print(prev["output"])
            return prev["returncode"]
    if entry:
        note_text(state, src, config().get("started"))   # the bytes trymatch is about to grade
    py = ROOT / ".venv" / "Scripts" / "python.exe"
    if not py.exists():
        py = Path(sys.executable)
    cmd = [str(py), str(ROOT / "tools" / "trymatch.py"), "--version", "2.1.0", src, "-v",
           "--obj-dir", str(ROOT / "build" / "lean" / "obj" / Path(src).stem), "--model-output", *args[1:]]
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    lines = (p.stdout + p.stderr).splitlines()
    retried = None
    if vanished(lines, p.returncode):
        # (another worker's file, listed by the tree-wide checks, was deleted while this run read the tree: the
        # failure says nothing about the text, so the run is made again and only the second one is graded)
        retried = next((l.strip() for l in lines if VANISHED.search(l)), "")
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
        lines = (p.stdout + p.stderr).splitlines()
    output = shown(lines, p.returncode, full)
    if retried is not None:
        output = RETRIED_LINE.format(retried[:160]) + "\n" + output
    if entry and crashed(lines, entry["addr"], p.returncode):
        print(output + "\n" + CRASHED_LINE)   # no attempt charged, nothing cached for the text
        return p.returncode
    if entry:
        deadline = count(state, lines, p.returncode)
        state_path.parent.mkdir(parents=True, exist_ok=True)
        state_path.write_text(json.dumps(state), encoding="utf-8")
        if key:
            score, kind, match = grade_of(lines, entry["addr"], p.returncode)
            seen["texts"][key] = {"score": score, "kind": kind, "match": match, "returncode": p.returncode,
                                  "job": state["job"], "graded": len(state["graded"]),
                                  "output": "\n".join(output.splitlines()[:200])}
            seen_path.write_text(json.dumps(seen), encoding="utf-8")
        output += "\n" + deadline
    print(output)
    return p.returncode


def shown(lines, returncode, full=False):
    """What try.py prints of trymatch's output (without the ATTEMPT line)."""
    if returncode == 2:
        errs = [l for l in lines if "error" in l.lower()] or lines
        text = errs[:20]
        if len(errs) > 20:
            text.append(f"... {len(errs) - 20} more error lines")
        return "\n".join(text)
    out, block = [], []

    def flush():
        if not block:
            return
        keep = set()
        for i, l in enumerate(block):
            if l.lstrip().startswith("!!"):
                keep.update((i - 1, i, i + 1))
        shown, last = 0, -2
        for i in sorted(k for k in keep if 0 <= k < len(block)):
            if not full and shown >= CAP:
                out.append(f"      ... {sum(1 for l in block if l.lstrip().startswith('!!'))} differing in all; "
                           "fix the first ones, then rerun")
                break
            if i != last + 1:
                out.append("      ...")
            out.append(block[i])
            shown += 1
            last = i
        block.clear()

    for l in lines:
        if l.startswith("  ") and not any(t in l for t in ("RELOC", "KIND", "ALIAS", "SHAPE")) \
                and not l.startswith(("  TAG", "  STATIC", "  UNCHECKED")):
            block.append(l)
        else:
            flush()
            out.append(l)
    flush()
    return "\n".join(out)


if __name__ == "__main__":
    sys.exit(main())
