"""A subprocess with a time limit and a memory limit that ends its whole process tree, for the compiles of text that
may not be the committed tree's (#1174, T6): a model's candidates (tools/match_batch.py), drafts (tools/drafts.py),
a text tried by hand or by a lean batch's worker (tools/trymatch.py, tools/batch/lean/try.py), the permuter's
variants (tools/permute.py), a unit put together from its sources and drafts (tools/unit_try.py) and the proof
tool's compiles (tools/equiv_test.py: its sources, its mutants, the other optimisation levels and the IR).
tools/check.py's build of the tree, which CI builds whole, is not routed through it.

The clang driver runs the compiler proper as a child process (clang 9 does not compile in its own process), so
killing the driver alone would leave the child running and holding the output pipes: the tree goes, by
`taskkill /T` (and the job, below) on Windows and by the process group on POSIX.

The memory limit (#1174, T6; owner, 2026-12-10) is one figure, COMPILE_MEMORY, the same on both systems, and
holds for every process of the tree, each on its own (the driver is small; the compiler proper is where the
memory goes):
- POSIX: RLIMIT_AS (address space), set by a small Python launcher that then execs the command in its own
  place, so the command keeps the process id and group run() started; a child inherits the limit. A launcher
  and not Popen's preexec_fn, because the tools compile from several threads at once and preexec_fn is not safe
  there. macOS does not enforce RLIMIT_AS, so there the limit is not set.
- Windows: a job object with JOB_OBJECT_LIMIT_PROCESS_MEMORY (committed memory; tools/dread/winjob.py), the
  process started suspended, put in the job and only then resumed, so nothing it starts is outside the job; a
  child is in its parent's job. Closing the job (JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE) ends what is left of it.
Address space is a little more than committed memory for the same compile (it counts the mapped program and
libraries), so the figure has to be generous enough that the difference never decides: no legitimate compile
comes near it on either system, and a runaway one passes it on both.

An allocation past the limit fails, and the compiler reports it and stops. A run that fails (non-zero exit) and
either reports running out of memory on a line of its own (OUT_OF_MEMORY: LLVM, the C++ runtime; not a source line echoed under a diagnostic) or,
on Windows, whose job saw a process reach the limit, raises MemoryLimitExceeded, recorded as "exceeded the
memory limit" (memory_text): its own reason, like a timeout. Either way the text does not build, so the reason
changes no grade (a failing compile whose own output happens to carry such a line is recorded under it in
place of its first error line). A run that succeeds is returned as it is, so a compile under the limit is
graded exactly as without one.

Measured 2026-12-13 for COMPILE_MEMORY, on Windows, each compile in a job object with no effective limit, the
peaks read from the job (PeakProcessMemoryUsed, the largest commit of any one process; PeakJobMemoryUsed, the
whole tree's): the six largest sources of src/ (338 to 452 KB, generated) compiled to objects, alone: 76 to 125
MiB per process (127 MiB per job at most; collection_types_00 the largest). 2,000 candidate sources sampled
(seed 20261213) from the 2,890 under build/name_batch/, as match_batch compiles them: 849 built, the rest
failed on errors in the source (the tree has moved on since); per process max 26.3 MiB, 99th percentile 24.7,
median 4.9 for those that built (max 27.5 over all 2,000). The 2,751 drafts as `drafts.py build-check` compiles
them (syntax only): per process max 33.0 MiB, 99th percentile 22.5, median 7.4; 35 did not build, all on errors
in the source. No compile failed for any other reason. The largest figure of all is 125 MiB per process, 127 per
job. The POSIX address space (VmPeak) was not measured: no Linux distribution with the project compiler is
reachable from the measuring machine, so nothing is estimated for it. COMPILE_MEMORY is 4096 MiB: 32 times the
largest commit measured, and the figure the placeholder already had, kept because the address space of the
same compile on Linux is not known and is larger than its commit (it counts the mapped program and libraries).
The rule used: at least four times the largest peak commit, a power of two, never under 2048, and without a
POSIX measurement not under 4096.

Measured 2026-12-02 for COMPILE_TIMEOUT: 2,444 candidate compiles of the match runs under build/name_batch/
(scratch source written to object written, 8 at a time): median 0.12 s, 99th percentile 0.76 s, slowest 1.52 s;
the six largest sources of src/ (340 to 450 KB, generated) compile in 1.1 to 2.6 s each, alone.

Measured 2026-12-14 to cut COMPILE_TIMEOUT from 60 s (#1174; the memory limit had been in place since #1237), on a
16-thread Windows machine, each compile through run() with COMPILE_MEMORY: the six largest sources of src/ (329 to 441
KB) alone, 2.2 to 4.8 s; the same six compiled 16 at once (32 compiles), slowest 9.1 s, median 5.1 s; 32 at once
(64 compiles, twice the machine's threads), slowest 14.3 s, median 8.1 s. None failed. COMPILE_TIMEOUT is 30 s: twice
the slowest compile on a machine running twice as many compiles as it has threads, and six times the slowest alone.
What it saves: a compile that would run away (a template or constexpr fan-out in a draft, a permuter variant or a
file of the tree) is stopped after 30 s, not 60; a compile in time is not touched.

Two time limits (#1174, T6; owner, 2026-12-10: "consider cutting COMPILE_TIMEOUT from 60 s to about 10 s"):
- MODEL_COMPILE_TIMEOUT, 10 s, for a model's text that nobody has read yet: match_batch.py's candidates (the text a
  request's answer makes of the file, compile_text()) and a lean batch worker's tries (try.py runs trymatch.py with
  --model-output). The slowest of those 2,444 candidate compiles took 1.52 s, so 10 s is more than six times it,
  and a model's text that takes longer is no text worth grading: a template or constexpr fan-out is the case the
  limit is for. A first-draft candidate is compiled under it before tools/drafts.py ever sees it, so drafts.py
  keeps the longer limit. The limit is a trade-off, not a bound: a model's text is compiled inside its whole unit
  (the file with the answer put in), so a candidate in one of the large units on a loaded machine can pass 10 s
  without being a runaway, and is then reported as not built (the reason says so); the value stays at 10 s, as the
  measured candidates are far below it and a lost candidate costs a retry, not a verdict (#1251's review).
- COMPILE_TIMEOUT, 30 s (60 s until 2026-12-14), for every other compile: a source of src/, a draft, a header or a
  variant the permuter made of a person's text, and every compile of the proof tool. The six largest generated
  sources take up to 4.8 s alone and 14.3 s on a machine running twice as many compiles as it has threads (the
  measurement above); a hand-written text past 10 s is far more likely a loaded machine than a runaway compile, and
  stopping it would report a good text as not building.
The memory limit, COMPILE_MEMORY, is the same for both: what a runaway compile takes does not depend on who wrote
it. Each tool that compiles takes --compile-timeout and --compile-memory (tools/equiv_test.py: the defaults alone,
since it is a proof tool and the defaults are part of what its verdicts were made under); a limit hit is reported
as its own reason, never as an error line of the compiler (run_or_reason()).

Under both limits a compile is exactly subprocess.run's (run() returns the same result), so routing a tool's
compiles through here changes nothing for a text that compiles in time and in memory: only a compile that would
have run past a limit (and, without one, hung a batch or taken the machine's memory) now stops, as a text that
does not build. For the proof tool that can only take evidence away (a mutant that does not build is skipped and a
source that does not build is not judged), never grant a verdict.
"""

from __future__ import annotations

import errno
import os
import re
import shutil
import signal
import subprocess
import sys

COMPILE_TIMEOUT = 30.0   # seconds; every tool that takes it has a --compile-timeout option (docstring: 2026-12-14)
# seconds, for a model's text nobody has read yet (match_batch.py's candidates, trymatch.py --model-output; docstring)
MODEL_COMPILE_TIMEOUT = 10.0
# MiB, per process; every tool that takes it has a --compile-memory option. Measured 2026-12-13 (docstring): the
# largest legitimate compile commits 125 MiB on Windows; 4096 is 32 times that and covers the Linux address space.
COMPILE_MEMORY = 4096

# How a failed allocation is reported, on a line of its own: LLVM's bad-alloc handler (the clang driver installs
# it as the new-handler) and the C++ runtime's uncaught std::bad_alloc. Only the compiler's own lines: Python's
# MemoryError is not here (a source line clang echoes under a diagnostic can say it); the tests' Python stand-ins
# for the compiler add it to this pattern themselves. A line clang 9 echoes from the source is followed by its
# caret line, and does not count (reports_out_of_memory).
OUT_OF_MEMORY = re.compile(r"^(?:LLVM ERROR: out of memory|terminate called after throwing an instance of "
                           r"'std::bad_alloc')", re.M)
_CARET_LINE = re.compile(r"^\s*[~ ]*\^[~ ]*$")

# Sets the limit and becomes the command (POSIX). argv: the limit in bytes, the command's resolved path, its
# argv. The hard limit too, so nothing in the tree can raise it.
_LAUNCH = """\
import os, resource, sys
n = int(sys.argv[1])
hard = resource.getrlimit(resource.RLIMIT_AS)[1]
if hard != resource.RLIM_INFINITY:
    n = min(n, hard)
resource.setrlimit(resource.RLIMIT_AS, (n, n))
os.execv(sys.argv[2], sys.argv[3:])
"""


class MemoryLimitExceeded(subprocess.SubprocessError):
    """A process of the tree ran out of memory under the limit (`limit`, MiB). Like subprocess.TimeoutExpired."""

    def __init__(self, cmd, limit: int, output=None, stderr=None):
        super().__init__(cmd, limit)
        self.cmd, self.limit, self.output, self.stderr = cmd, limit, output, stderr

    def __str__(self):
        return f"Command '{self.cmd}' exceeded the memory limit of {self.limit} MiB"


class LimitSetupFailed(subprocess.SubprocessError):
    """The memory limit could not be put on the command (Windows: the job object could not be made or the process
    not put in it), so it was not run, or was stopped before it did anything. The callers record the text as not
    built, as for a timeout, so one failed assignment does not end a batch."""

    def __init__(self, cmd, reason: str):
        super().__init__(cmd, reason)
        self.cmd, self.reason = cmd, reason

    def __str__(self):
        return f"Command '{self.cmd}' could not be put under its memory limit: {self.reason}"


def kill_tree(p: subprocess.Popen, job=None) -> None:
    """End `p` and every process it started (started by run(): its own process group on POSIX, its job on
    Windows when it has one)."""
    if os.name == "nt":
        if job is not None:
            job.terminate()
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


def posix_limit_applies() -> bool:
    """Whether run() sets RLIMIT_AS here (POSIX but macOS, which does not enforce it)."""
    return os.name != "nt" and sys.platform != "darwin"


def _resolve(program, cwd, env=None) -> str:
    """The file Popen would run for `program` (a string or a path) on POSIX, searching the PATH of `env` when
    one is given, or FileNotFoundError as Popen raises it, so a missing compiler still fails in the caller and
    not as a compile that did not build."""
    program = os.fspath(program)
    if os.sep in program:
        path = os.path.join(os.fspath(cwd), program) if cwd is not None else program
        found = path if os.path.isfile(path) and os.access(path, os.X_OK) else None
    else:
        found = shutil.which(program, path=env["PATH"] if env is not None and "PATH" in env else None)
    if found is None:
        raise FileNotFoundError(errno.ENOENT, os.strerror(errno.ENOENT), program)
    return os.path.abspath(found)


def run(cmd: list[str], timeout: float | None, memory: int | None = None, **kw) -> subprocess.CompletedProcess:
    """subprocess.run(cmd, capture_output=True, **kw), but past `timeout` seconds the process tree is killed and
    subprocess.TimeoutExpired raised (None: no limit), and with `memory` (MiB; None or 0: no limit) no process of
    the tree may take more: a failed run that ran out of it raises MemoryLimitExceeded. Never waits on a killed
    tree for more than a few seconds."""
    kw.setdefault("stdout", subprocess.PIPE)
    kw.setdefault("stderr", subprocess.PIPE)
    job = None
    argv = list(cmd)
    if os.name == "nt":
        kw["creationflags"] = kw.get("creationflags", 0) | subprocess.CREATE_NEW_PROCESS_GROUP
        if memory:
            from dread import winjob
            try:
                job = winjob.Job(memory * 1024 * 1024)
            except OSError as e:
                raise LimitSetupFailed(cmd, str(e)) from e
            kw["creationflags"] |= winjob.CREATE_SUSPENDED
    else:
        kw["start_new_session"] = True
        if memory and posix_limit_applies():
            argv = [sys.executable, "-I", "-S", "-c", _LAUNCH, str(memory * 1024 * 1024),
                    _resolve(cmd[0], kw.get("cwd"), kw.get("env")), *map(os.fspath, cmd)]
    try:
        with subprocess.Popen(argv, **kw) as p:
            if job is not None:
                try:
                    job.adopt(p.pid)
                except OSError as e:   # the command is ended, not run: one failed assignment is not a batch's end
                    kill_tree(p, job)
                    raise LimitSetupFailed(cmd, str(e)) from e
                except BaseException:
                    kill_tree(p, job)
                    raise
            try:
                out, err = p.communicate(timeout=timeout)
            except subprocess.TimeoutExpired:
                kill_tree(p, job)
                try:
                    p.communicate(timeout=10)
                except subprocess.TimeoutExpired:   # a grandchild outside the tree still holds a pipe: leave it
                    pass
                raise subprocess.TimeoutExpired(cmd, timeout) from None
            if memory and p.returncode != 0 and (reports_out_of_memory(err)
                                                 or (job is not None and job.hit_memory_limit())):
                raise MemoryLimitExceeded(cmd, memory, out, err)
            return subprocess.CompletedProcess(cmd, p.returncode, out, err)
    finally:
        if job is not None:
            job.close()


def reports_out_of_memory(err) -> bool:
    """Whether a run's error output (text or bytes) reports a failed allocation on a line of its own: a line of
    OUT_OF_MEMORY that is not a source line echoed under a diagnostic (the caret line follows those)."""
    if err is None:
        return False
    if isinstance(err, bytes):
        err = err.decode("utf-8", "replace")
    lines = err.splitlines()
    for i, line in enumerate(lines):
        if OUT_OF_MEMORY.match(line) and not (i + 1 < len(lines) and _CARET_LINE.match(lines[i + 1])):
            return True
    return False


_DIED = re.compile(r"due to signal|Cannot allocate memory|PLEASE submit a bug report|^Stack dump:|"
                   r"unable to execute command|std::bad_alloc", re.M)


def died_abnormally(r: subprocess.CompletedProcess) -> bool:
    """Whether a failed run ended the way a stopped one can on POSIX under the memory limit: by a signal (a negative
    code, or 128 + n as a shell reports it), or with an error output where the driver says its compiler crashed
    or could not allocate. Such a failure shows nothing about the text compiled (#1251's review): a failed
    allocation need not leave a line reports_out_of_memory() reads."""
    if r.returncode == 0:
        return False
    if r.returncode < 0 or 128 < r.returncode < 160:
        return True
    err = r.stderr
    if isinstance(err, bytes):
        err = err.decode("utf-8", "replace")
    return bool(err and _DIED.search(err))


def run_or_reason(cmd: list[str], timeout: float | None, memory: int | None = None,
                  **kw) -> tuple[subprocess.CompletedProcess | None, str | None]:
    """run(), with a limit hit turned into the reason recorded for it: (the result, None), or (None, the reason)
    when the compile ran past its time limit (timed_out_text()), past its memory limit (memory_text()) or could not
    be put under it (setup_failed_text()). A tool that compiles reports the reason as its own, not as a compiler
    error, and treats the text as not building."""
    try:
        return run(cmd, timeout, memory, **kw), None
    except subprocess.TimeoutExpired:
        return None, timed_out_text(timeout)
    except MemoryLimitExceeded:
        return None, memory_text(memory)
    except LimitSetupFailed as e:
        return None, setup_failed_text(e)


def timed_out_text(timeout: float) -> str:
    """The reason recorded for a compile that ran past its time limit."""
    return f"did not compile in {timeout:g} s (killed)"


def setup_failed_text(e: "LimitSetupFailed") -> str:
    """The reason recorded for a compile that could not be put under its memory limit."""
    return f"could not be put under the memory limit ({e.reason})"


def memory_text(memory: int) -> str:
    """The reason recorded for a compile that ran out of memory under its limit (MiB)."""
    return f"exceeded the memory limit ({memory:g} MiB)"
