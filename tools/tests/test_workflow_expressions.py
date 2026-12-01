"""No `${{ }}` expression inside a workflow's `run:` script (review of 2026-12-01, S6).

An expression in a script is pasted into its text before the shell reads it, so a value such as a branch name is
run as code; passed through `env:` it reaches the script as a variable. Read without a YAML library, which the
CI image lacks: a `run:` key and the lines indented under it.
"""

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORKFLOWS = ROOT / ".github" / "workflows"
RUN = re.compile(r"^(\s*)(?:- )?run:\s*(.*)$")


def run_scripts(text: str) -> list[tuple[int, str]]:
    """(line number, line) of every line of every `run:` script: the value on the key's own line, and for a block
    scalar (`|` or `>`) the lines below indented deeper than the key."""
    lines = text.splitlines()
    out = []
    for i, line in enumerate(lines):
        m = RUN.match(line)
        if not m:
            continue
        key_indent = len(m.group(1)) + (2 if line.lstrip().startswith("- ") else 0)
        value = m.group(2)
        if not re.fullmatch(r"[|>][+-]?\d*\s*(#.*)?", value):
            out.append((i + 1, value))
            continue
        for j in range(i + 1, len(lines)):
            nxt = lines[j]
            if nxt.strip() and len(nxt) - len(nxt.lstrip()) <= key_indent:
                break
            out.append((j + 1, nxt))
    return out


class WorkflowExpressions(unittest.TestCase):
    def test_reader(self):
        text = ("steps:\n"
                "  - run: echo ${{ a }}\n"
                "  - name: x\n"
                "    env:\n"
                "      B: ${{ b }}\n"
                "    run: |\n"
                "      echo \"$B\"\n"
                "\n"
                "      echo ${{ c }}\n"
                "    shell: bash\n"
                "  - uses: some/action@0123\n"
                "    with:\n"
                "      key: k-${{ d }}\n")
        script = run_scripts(text)
        self.assertEqual([n for n, ln in script if "${{" in ln], [2, 9])
        self.assertNotIn(10, [n for n, _ in script])  # the block ends at the next key

    def test_no_expression_in_any_run_script(self):
        files = sorted(WORKFLOWS.glob("*.yml"))
        self.assertTrue(files)
        found = [f"{f.name}:{n}: {ln.strip()}" for f in files
                 for n, ln in run_scripts(f.read_text(encoding="utf-8")) if "${{" in ln]
        self.assertEqual(found, [], "pass these values to the script through the step's `env:` instead")


if __name__ == "__main__":
    unittest.main()
