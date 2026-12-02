"""A subprocess with a time limit that ends its whole process tree: the compiles of a model's candidates
(tools/match_batch.py) and of drafts (tools/drafts.py), whose text nobody has read yet.

The clang driver runs the compiler proper as a child process (clang 9 does not compile in its own process), so
killing the driver alone would leave the child running and holding the output pipes: the tree goes, by
`taskkill /T` on Windows and by the process group on POSIX.

No memory limit: on POSIX one is a line (resource.setrlimit in the child), on Windows it needs a job object
through the Win32 API, which is not simple, and a limit on one system only would make a candidate's grade depend
on where it was harvested. The time limit bounds the memory a runaway compile can take in practice.

Measured 2026-12-02 for COMPILE_TIMEOUT: 2,444 candidate compiles of the match runs under build/name_batch/
(scratch source written to object written, 8 at a time): median 0.12 s, 99th percentile 0.76 s, slowest 1.52 s;
the six largest sources of src/ (340 to 450 KB, generated) compile in 1.1 to 2.6 s each, alone. 60 s is more than
twenty times the slowest.
"""

from __future__ import annotations

import os
import signal
import subprocess

COMPILE_TIMEOUT = 60.0   # seconds; every tool that takes it has a --compile-timeout option


def kill_tree(p: subprocess.Popen) -> None:
    """End `p` and every process it started (started by run(): its own process group on POSIX)."""
    if os.name == "nt":
        subprocess.run(["taskkill", "/F", "/T", "/PID", str(p.pid)], capture_output=True)
    else:
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except (ProcessLookupError, PermissionError):
            pass
    try:
        p.kill()
    except OSError:
        pass


def run(cmd: list[str], timeout: float | None, **kw) -> subprocess.CompletedProcess:
    """subprocess.run(cmd, capture_output=True, **kw), but past `timeout` seconds the process tree is killed and
    subprocess.TimeoutExpired raised (None: no limit). Never waits on a killed tree for more than a few seconds."""
    kw.setdefault("stdout", subprocess.PIPE)
    kw.setdefault("stderr", subprocess.PIPE)
    if os.name == "nt":
        kw["creationflags"] = kw.get("creationflags", 0) | subprocess.CREATE_NEW_PROCESS_GROUP
    else:
        kw["start_new_session"] = True
    with subprocess.Popen(cmd, **kw) as p:
        try:
            out, err = p.communicate(timeout=timeout)
        except subprocess.TimeoutExpired:
            kill_tree(p)
            try:
                p.communicate(timeout=10)
            except subprocess.TimeoutExpired:   # a grandchild outside the tree still holds a pipe: leave it
                pass
            raise subprocess.TimeoutExpired(cmd, timeout) from None
        return subprocess.CompletedProcess(cmd, p.returncode, out, err)


def timed_out_text(timeout: float) -> str:
    """The reason recorded for a compile that ran past its limit."""
    return f"did not compile in {timeout:g} s (killed)"
