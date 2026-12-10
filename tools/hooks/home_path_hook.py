#!/usr/bin/env python3
"""PostToolUse hook for the Write and Edit tools: warns when the file just written holds a personal home path.

tools/policy_check.py (pre-push hook and the policy job) rejects a home directory path with a user name in it
(HOME_PATH there, imported here so the two cannot drift). This hook catches one at the edit, while it is cheap to
take out: when the edited file is inside a checkout of this repository (its resolved path too, so a symbolic link
or junction out of the checkout is skipped) and not gitignored, and its text matches, it tells the model the file
and line (never the matched text) through hookSpecificOutput.additionalContext. It never blocks, prints nothing
when there is nothing to say, and exits 0 on any error (malformed input, a missing file, no git).

Input: the hook's JSON on stdin (tool_input.file_path). Output: nothing, or one hookSpecificOutput JSON.
"""

import json
import os
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent.parent
MAX_BYTES = 1024 * 1024   # policy_check's limit; a larger file fails it anyway


def repo_root(path: Path):
    """The checkout (main or worktree) holding `path`: the nearest parent with a .git entry and this repository's
    tools/policy_check.py. None when there is none."""
    for parent in path.parents:
        if (parent / ".git").exists():
            return parent if (parent / "tools" / "policy_check.py").is_file() else None
    return None


def ignored(root: Path, rel: str) -> bool:
    """True when git ignores the path, or cannot say (the hook then stays quiet)."""
    try:
        r = subprocess.run(["git", "-C", str(root), "check-ignore", "-q", "--", rel], capture_output=True, timeout=5)
    except (OSError, subprocess.SubprocessError):
        return True
    return r.returncode != 1


def finding(file_path: str):
    """The warning for one edited file, or None."""
    if not isinstance(file_path, str) or not file_path:
        return None
    path = Path(os.path.abspath(file_path))
    if not path.is_file():
        return None
    root = repo_root(path)
    if root is None:
        return None
    # Through a symbolic link or a junction the file may live outside the checkout (a worktree's build/ is the
    # main checkout's): only a file whose resolved path stays under the resolved root is this checkout's.
    try:
        path.resolve(strict=True).relative_to(root.resolve(strict=True))
    except (OSError, ValueError, RuntimeError):
        return None
    rel = path.relative_to(root).as_posix()
    if ignored(root, rel):
        return None
    with open(path, "rb") as fh:
        data = fh.read(MAX_BYTES)
    if b"\0" in data[:8192]:
        return None
    sys.path.insert(0, str(TOOLS))
    from policy_check import HOME_PATH  # noqa: E402  (standard library only)
    text = data.decode("utf-8", "replace")
    m = HOME_PATH.search(text)
    if not m:
        return None
    line = text.count("\n", 0, m.start()) + 1
    # Only where it is, never the matched text: the warning goes into the transcript.
    return (f"home_path_hook: {rel}:{line} contains a personal home path. "
            "tools/policy_check.py rejects it in any tracked file (pre-push hook and the policy job): write "
            "%USERPROFILE%, $HOME or a placeholder such as <main checkout> or <repos> instead.")


def hook_output(payload):
    """The hook's stdout for one PostToolUse payload (a dict), or None to print nothing."""
    tool_input = payload.get("tool_input")
    if not isinstance(tool_input, dict):
        return None
    message = finding(tool_input.get("file_path"))
    if message is None:
        return None
    return {"hookSpecificOutput": {"hookEventName": "PostToolUse", "additionalContext": message}}


def main():
    try:
        raw = sys.stdin.buffer.read().decode("utf-8", "replace").lstrip(chr(0xFEFF))  # PowerShell pipes add a BOM
        payload = json.loads(raw)
        out = hook_output(payload) if isinstance(payload, dict) else None
    except Exception:  # a warning hook: any error means no warning, never a blocked edit
        return 0
    if out is not None:
        sys.stdout.write(json.dumps(out) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
