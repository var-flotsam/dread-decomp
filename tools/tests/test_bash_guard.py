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
import unittest
from pathlib import Path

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

    def test_settings_hook_points_at_script(self):
        entries = SETTINGS["hooks"]["PreToolUse"]
        commands = [h["command"] for e in entries if "Bash" in e["matcher"].split("|") for h in e["hooks"]]
        self.assertTrue(any("tools/hooks/bash_guard.py" in c for c in commands))
        self.assertTrue(any("PowerShell" in e["matcher"].split("|") for e in entries))


if __name__ == "__main__":
    unittest.main()
