#!/usr/bin/env python3
"""Give a git worktree the local, untracked inputs the tools need, from the checkout this runs in.

A new worktree has only the tracked files. The matching tools also need the dump (orig/), the
Python environment (.venv), the function bounds (build/recon/<version>) and the submodules; the
boot slice and tools/hubs.py need the Ghidra export; the P-code oracle needs its two caches. This
links or copies each one, initialises the submodules, and then proves the result by grading one
source that is known to match. Run it from the checkout that has those inputs (the main one).

  linked   .venv, orig, build/ghidra_export   read by the tools, never written from a worktree
  copied   build/recon/<version>              small, and tools/recon/run.py rewrites it
  copied   build/port/abi_facts_v*.pickle, build/port/pcode_cache.pickle   with --oracle: runs add to them

A directory link is a junction on Windows (no privilege needed; Git Bash's `ln -s` copies instead,
12.6 GB once) and a symbolic link elsewhere. Nothing that exists in the worktree is replaced or
removed. Remove a link with `rmdir` (Windows) or `rm` (elsewhere), never with a recursive delete.

--remove takes a worktree away without reaching through its links: it refuses the main checkout, a folder git does
not list as this repository's worktree, a locked worktree, a detached one whose HEAD no branch or tag holds (its
commits would be lost), one with a folder it cannot look in, and one with changes git reports (commit or discard
them first; a link git lists, or a file behind one, is not a change); it removes every link in the tree (orig, build,
.venv, build/ghidra_export or any other: a junction or a symbolic link, found without following one), each
as a link, never what it points to; it looks again and stops if one is left; only then `git worktree remove
--force` (forced because a worktree with submodules is otherwise refused; git's own check of changes is the
first step's). The branch stays.

Usage:
  python tools/worktree_setup.py ../dread-decomp-topic --new claude/topic   # git worktree add -b <branch> <path> origin/main, then set it up
  python tools/worktree_setup.py ../dread-decomp-topic                      # set up a worktree that exists
  python tools/worktree_setup.py ../dread-decomp-topic --oracle             # also the oracle's caches
  python tools/worktree_setup.py ../dread-decomp-topic --check              # only report; exit 1 if something is missing
  python tools/worktree_setup.py ../dread-decomp-topic --remove             # unlink orig, build and the rest, then remove it
"""

from __future__ import annotations

import argparse
import os
import shutil
import stat
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hostenv  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
PROOF = "src/atk_id/nn_atk_Shutdown_pilot.cpp"  # a small source that matches (the kits' own check)


@dataclass
class Item:
    how: str        # "link" (a directory link) or "copy" (a file or a directory)
    path: str       # relative to both checkouts
    why: str
    required: bool = True


def items(source: Path, version: str, oracle: bool) -> list[Item]:
    out = [Item("link", ".venv", "the Python environment"),
           Item("link", "orig", "the dump"),
           Item("copy", f"build/recon/{version}", "function bounds (tools/recon/run.py)"),
           Item("link", "build/ghidra_export", "the Ghidra export: the boot slice, tools/hubs.py", required=False)]
    if oracle:
        port = source / "build" / "port"
        facts = sorted(port.glob("abi_facts_v*.pickle"), key=lambda p: int(p.stem.rsplit("v", 1)[1]))
        out.append(Item("copy", f"build/port/{facts[-1].name}" if facts else "build/port/abi_facts_v*.pickle",
                        "argument facts (tools/abi_facts.py)", required=False))
        out.append(Item("copy", "build/port/pcode_cache.pickle", "P-code of instruction words (tools/ghidra/pcode.py)",
                        required=False))
    return out


def link_dir(target: Path, link: Path) -> None:
    """A directory link at `link` to `target`: a junction on Windows, a symbolic link elsewhere."""
    link.parent.mkdir(parents=True, exist_ok=True)
    if hostenv.WINDOWS:
        r = subprocess.run(["cmd", "/c", "mklink", "/J", str(link), str(target.resolve())], capture_output=True, text=True)
        if r.returncode != 0:
            raise OSError(f"mklink /J {link}: {(r.stdout + r.stderr).strip()}")
    else:
        os.symlink(target.resolve(), link, target_is_directory=True)


def provide(item: Item, source: Path, dest: Path, dry: bool) -> str:
    """'present', 'linked', 'copied', 'missing' (dry run) or 'no source': what was done for one item."""
    src, dst = source / item.path, dest / item.path
    if dst.exists():
        return "present"
    if not src.exists():
        return "no source"
    if dry:
        return "missing"
    if item.how == "link":
        link_dir(src, dst)
        return "linked"
    dst.parent.mkdir(parents=True, exist_ok=True)
    if src.is_dir():
        shutil.copytree(src, dst)
    else:
        shutil.copy2(src, dst)
    return "copied"


def run(cmd: list[str], cwd: Path) -> subprocess.CompletedProcess:
    return subprocess.run(cmd, cwd=cwd, capture_output=True, text=True)


def is_link(entry: os.DirEntry) -> bool:
    """A symbolic link or a junction (on Windows any reparse point): never followed, removed as a link. OSError when
    the entry cannot be looked at."""
    st = entry.stat(follow_symlinks=False)
    return stat.S_ISLNK(st.st_mode) or bool(getattr(st, "st_file_attributes", 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT)


def links_in(tree: Path) -> list[Path]:
    """Every link under `tree`, sorted, found without following any (what lies behind a link is not looked at).
    OSError when a folder or an entry cannot be looked at: a link there could not be ruled out."""
    out, todo = [], [tree]
    while todo:
        with os.scandir(todo.pop()) as it:
            entries = list(it)
        for e in entries:
            if is_link(e):
                out.append(Path(e.path))
            elif e.is_dir(follow_symlinks=False):
                todo.append(Path(e.path))
    return sorted(out)


def remove_link(link: Path) -> None:
    """Remove a link itself: rmdir for a junction or a directory link on Windows (it fails on a real folder that
    holds anything), unlink for a file link and for any link elsewhere. Never a recursive delete."""
    if hostenv.WINDOWS:
        try:
            os.rmdir(link)
            return
        except NotADirectoryError:
            pass
    os.unlink(link)


def worktree_record(dest: Path, main: Path) -> dict[str, str] | str:
    """git's record of the linked worktree `dest` (`git worktree list --porcelain`: HEAD, branch or detached,
    locked), or why there is none: git failed, it is not this repository's, or it is the main checkout."""
    r = run(["git", "worktree", "list", "--porcelain"], main)
    if r.returncode != 0:
        return f"git worktree list failed: {r.stderr.strip()[-300:]}"
    for i, block in enumerate(r.stdout.replace("\r\n", "\n").split("\n\n")):
        fields = dict((ln.split(" ", 1) + [""])[:2] for ln in block.splitlines() if ln)
        if "worktree" in fields and Path(fields["worktree"]).resolve() == dest.resolve():
            return "the main checkout" if i == 0 else fields
    return "not a worktree of this repository"


def unheld_head(record: dict[str, str], main: Path) -> str | None:
    """The commit a detached worktree's HEAD names when no branch, tag or remote branch holds it (removing the
    worktree would lose it and every commit only it reaches; its HEAD's reflog goes with it); None otherwise."""
    if "detached" not in record:
        return None
    head = record.get("HEAD", "")
    r = run(["git", "for-each-ref", "--contains", head, "--format=%(refname)", "refs/heads", "refs/tags",
             "refs/remotes"], main)
    return head if not head or r.returncode != 0 or not r.stdout.strip() else None


def remove_worktree(dest: Path, main: Path) -> int:
    """--remove (the module docstring): 0 when the worktree is gone, 1 when it was refused or failed (what is left
    is said)."""
    if dest == main or not (dest / ".git").is_file():
        print(f"{dest}: not a linked worktree (its .git is not a file); nothing removed")
        return 1
    record = worktree_record(dest, main)
    if isinstance(record, str):
        print(f"{dest}: {record}; nothing removed")
        return 1
    if "locked" in record:
        print(f"{dest}: locked{': ' + record['locked'] if record['locked'] else ''} (`git worktree unlock` it first); "
              "nothing removed")
        return 1
    head = unheld_head(record, main)
    if head is not None:
        print(f"{dest}: its HEAD {head or '(unknown)'} is detached and no branch or tag holds it, so its commits would "
              f"be lost: keep them with `git branch <name> {head or 'HEAD'}` first; nothing removed")
        return 1
    try:
        links = links_in(dest)
    except OSError as e:
        print(f"{dest}: cannot look in {e.filename} ({e.strerror}), so a link there cannot be ruled out; "
              "nothing removed")
        return 1
    rel = [p.relative_to(dest).as_posix() for p in links]
    r = run(["git", "status", "--porcelain", "--untracked-files=all"], dest)
    if r.returncode != 0:
        print(f"git status failed: {r.stderr.strip()[-300:]}; nothing removed")
        return 1

    def behind_a_link(path: str) -> bool:
        return any(path == link or path.startswith(link + "/") for link in rel)
    # A link git lists as untracked, or a file behind it (git lists the files behind an un-ignored junction, not the
    # junction), is not a change: a symbolic link or a junction that a `build/` pattern does not ignore.
    changes = [ln for ln in r.stdout.splitlines()
               if ln.strip() and not (ln.startswith("?? ") and behind_a_link(ln[3:].strip('"').rstrip("/")))]
    if changes:
        print(f"{dest}: {len(changes)} change(s) git reports, e.g. `{changes[0]}`: commit or discard them first; "
              "nothing removed")
        return 1
    for link in links:
        remove_link(link)
        print(f"unlinked   {link.relative_to(dest).as_posix()}")
    try:
        left = links_in(dest)
    except OSError as e:
        print(f"cannot look in {e.filename} again ({e.strerror}); git worktree remove not run")
        return 1
    if left:
        print(f"{len(left)} link(s) still in the worktree ({', '.join(p.relative_to(dest).as_posix() for p in left)}); "
              "git worktree remove not run")
        return 1
    r = run(["git", "worktree", "remove", "--force", str(dest)], main)
    if r.returncode != 0:
        print(f"git worktree remove failed: {r.stderr.strip()[-300:]}")
        return 1
    print(f"removed    {dest} (its branch, if it had one, stays)")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("worktree", type=Path)
    ap.add_argument("--new", metavar="BRANCH", help="create the worktree first, on a new branch from --base")
    ap.add_argument("--base", default="origin/main", help="what --new branches from (default %(default)s)")
    ap.add_argument("--version", default="2.1.0")
    ap.add_argument("--oracle", action="store_true", help="also copy the P-code oracle's caches (build/port)")
    ap.add_argument("--check", action="store_true", help="report only; exit 1 if a required input is missing")
    ap.add_argument("--no-proof", action="store_true", help="skip grading the known match")
    ap.add_argument("--remove", action="store_true",
                    help="remove the worktree: refuse one with changes, unlink every link in it (never through one), "
                         "then git worktree remove --force")
    args = ap.parse_args()
    if args.remove and (args.new or args.check or args.oracle):
        ap.error("--remove goes alone (not with --new, --check or --oracle)")
    dest = args.worktree.resolve()
    if dest == ROOT:
        ap.error("the worktree is this checkout")
    if args.remove:
        return remove_worktree(dest, ROOT)

    if args.new and not args.check:
        r = run(["git", "worktree", "add", "-b", args.new, str(dest), args.base], ROOT)
        if r.returncode != 0:
            print(r.stderr.strip())
            return 1
    if not (dest / ".git").exists():
        print(f"{dest}: not a git worktree (create it with --new BRANCH, or `git worktree add`)")
        return 1

    bad = 0
    for item in items(ROOT, args.version, args.oracle):
        state = provide(item, ROOT, dest, args.check)
        failed = state in ("missing", "no source") and item.required
        bad += failed
        print(f"{state:9}  {item.path}  ({item.why})" + ("" if item.required else "  [optional]"))
    if args.check:
        return 1 if bad else 0
    if bad:
        print(f"{bad} required input(s) could not be provided from {ROOT}")
        return 1

    r = run(["git", "submodule", "update", "--init"], dest)
    print("submodules  " + ("ready" if r.returncode == 0 else f"FAILED: {r.stderr.strip()[-300:]}"))
    if r.returncode != 0:
        return 1
    if args.no_proof or not (dest / PROOF).is_file():
        return 0
    r = run([sys.executable, "tools/trymatch.py", "--version", args.version, PROOF], dest)
    last = (r.stdout.strip().splitlines() or [r.stderr.strip()[-300:]])[-1]
    print(f"proof       {PROOF}: {last}")
    return 0 if r.returncode == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
