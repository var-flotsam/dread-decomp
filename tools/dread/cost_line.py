"""The pull request cost line's shared pieces (issue #1186): tools/batch/lean/usage.py session writes the line and
tools/daily.py reads it back, both from these, so the pattern and the kinds have one copy.

The line sits first under a body's "## Cost" heading (.github/pull_request_template.md):

  Cost: $12.34 API-equivalent (kind: matching; ...

KINDS is what the work was, with what each covers; the template lists them for the author.
"""

from __future__ import annotations

import re

KINDS = {
    "matching": "functions matched, proved or drafted",
    "naming": "names for functions, members or classes",
    "reading": "sampled reads of generated families",
    "layout": "class layouts and header batches",
    "tools": "tools, generators and CI",
    "docs": "documents only",
    "review": "reviewing a pull request or fixing a review's findings",
    "other": "anything else",
}
COST_LINE = re.compile(r"Cost: \$([0-9][0-9,]*(?:\.[0-9]+)?) API-equivalent \(kind: ([a-z]+)")
HEADING = re.compile(r"^#{1,6}[ \t]*Cost[ \t]*#*[ \t]*$", re.I)
ANY_HEADING = re.compile(r"^#{1,6}[ \t]")
COMMENT = re.compile(r"<!--.*?-->", re.S)


def read(body: str | None) -> tuple[float, str] | None:
    """(dollars, kind) of a pull request body's cost line: the first non-blank line under its "Cost" heading, template
    comments left out. None when there is no such heading, the section is empty, or its first line is not a cost line
    (a "Cost: not known ..." line among them). The kind is returned as written, known or not."""
    lines = COMMENT.sub("", body or "").splitlines()
    for i, line in enumerate(lines):
        if not HEADING.match(line.strip()):
            continue
        for after in lines[i + 1:]:
            text = after.strip()
            if not text:
                continue
            if ANY_HEADING.match(text):
                return None
            m = COST_LINE.match(text)
            return (float(m.group(1).replace(",", "")), m.group(2)) if m else None
        return None
    return None
