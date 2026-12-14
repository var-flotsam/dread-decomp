"""A Windows job object that limits each of its processes' committed memory, for tools/dread/limited.py.

Job(limit_bytes) makes the job with JOB_OBJECT_LIMIT_PROCESS_MEMORY and JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE and
a completion port that receives its notices; adopt(pid) puts a process started with CREATE_SUSPENDED in the job
and resumes its threads, so every process it starts is in the job too (a child is in its parent's job);
hit_memory_limit() says whether the job reported a process reaching the limit; terminate() ends every process
in it; close() closes the handles, which ends what is left. Windows only (ctypes, kernel32).
"""

from __future__ import annotations

import ctypes
from ctypes import wintypes

CREATE_SUSPENDED = 0x00000004

_JOB_OBJECT_LIMIT_PROCESS_MEMORY = 0x00000100
_JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE = 0x00002000
_JobObjectAssociateCompletionPortInformation = 7
_JobObjectExtendedLimitInformation = 9
_JOB_OBJECT_MSG_PROCESS_MEMORY_LIMIT = 9
_JOB_OBJECT_MSG_JOB_MEMORY_LIMIT = 10
_PROCESS_SET_QUOTA = 0x0100
_PROCESS_TERMINATE = 0x0001
_THREAD_SUSPEND_RESUME = 0x0002
_TH32CS_SNAPTHREAD = 0x00000004
_INVALID_HANDLE_VALUE = wintypes.HANDLE(-1).value


class _BASIC_LIMIT(ctypes.Structure):
    _fields_ = [("PerProcessUserTimeLimit", ctypes.c_int64), ("PerJobUserTimeLimit", ctypes.c_int64),
                ("LimitFlags", wintypes.DWORD), ("MinimumWorkingSetSize", ctypes.c_size_t),
                ("MaximumWorkingSetSize", ctypes.c_size_t), ("ActiveProcessLimit", wintypes.DWORD),
                ("Affinity", ctypes.c_size_t), ("PriorityClass", wintypes.DWORD),
                ("SchedulingClass", wintypes.DWORD)]


class _IO_COUNTERS(ctypes.Structure):
    _fields_ = [(n, ctypes.c_uint64) for n in ("ReadOperationCount", "WriteOperationCount",
                                                "OtherOperationCount", "ReadTransferCount",
                                                "WriteTransferCount", "OtherTransferCount")]


class _EXTENDED_LIMIT(ctypes.Structure):
    _fields_ = [("BasicLimitInformation", _BASIC_LIMIT), ("IoInfo", _IO_COUNTERS),
                ("ProcessMemoryLimit", ctypes.c_size_t), ("JobMemoryLimit", ctypes.c_size_t),
                ("PeakProcessMemoryUsed", ctypes.c_size_t), ("PeakJobMemoryUsed", ctypes.c_size_t)]


class _COMPLETION_PORT(ctypes.Structure):
    _fields_ = [("CompletionKey", ctypes.c_void_p), ("CompletionPort", wintypes.HANDLE)]


class _THREADENTRY32(ctypes.Structure):
    _fields_ = [("dwSize", wintypes.DWORD), ("cntUsage", wintypes.DWORD), ("th32ThreadID", wintypes.DWORD),
                ("th32OwnerProcessID", wintypes.DWORD), ("tpBasePri", wintypes.LONG),
                ("tpDeltaPri", wintypes.LONG), ("dwFlags", wintypes.DWORD)]


def _kernel32():
    k = ctypes.WinDLL("kernel32", use_last_error=True)
    H, B, D = wintypes.HANDLE, wintypes.BOOL, wintypes.DWORD
    for name, res, args in (
            ("CreateJobObjectW", H, [ctypes.c_void_p, wintypes.LPCWSTR]),
            ("SetInformationJobObject", B, [H, ctypes.c_int, ctypes.c_void_p, D]),
            ("AssignProcessToJobObject", B, [H, H]),
            ("TerminateJobObject", B, [H, wintypes.UINT]),
            ("CreateIoCompletionPort", H, [H, H, ctypes.c_size_t, D]),
            ("GetQueuedCompletionStatus", B, [H, ctypes.POINTER(D), ctypes.POINTER(ctypes.c_size_t),
                                              ctypes.POINTER(ctypes.c_void_p), D]),
            ("OpenProcess", H, [D, B, D]),
            ("OpenThread", H, [D, B, D]),
            ("ResumeThread", D, [H]),
            ("CreateToolhelp32Snapshot", H, [D, D]),
            ("Thread32First", B, [H, ctypes.POINTER(_THREADENTRY32)]),
            ("Thread32Next", B, [H, ctypes.POINTER(_THREADENTRY32)]),
            ("CloseHandle", B, [H])):
        f = getattr(k, name)
        f.restype, f.argtypes = res, args
    return k


def _check(ok, what: str):
    if not ok:
        raise ctypes.WinError(ctypes.get_last_error(), f"{what} failed")
    return ok


class Job:
    """A job object whose processes may each commit at most `limit` bytes."""

    def __init__(self, limit: int):
        self.k = _kernel32()
        self.job = self.port = None
        self.memory_hit = False
        try:
            self.job = _check(self.k.CreateJobObjectW(None, None), "CreateJobObject")
            info = _EXTENDED_LIMIT()
            info.BasicLimitInformation.LimitFlags = (_JOB_OBJECT_LIMIT_PROCESS_MEMORY
                                                     | _JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE)
            info.ProcessMemoryLimit = limit
            _check(self.k.SetInformationJobObject(self.job, _JobObjectExtendedLimitInformation,
                                                  ctypes.byref(info), ctypes.sizeof(info)),
                   "SetInformationJobObject (limits)")
            self.port = _check(self.k.CreateIoCompletionPort(_INVALID_HANDLE_VALUE, None, 0, 1),
                               "CreateIoCompletionPort")
            assoc = _COMPLETION_PORT(None, self.port)
            _check(self.k.SetInformationJobObject(self.job, _JobObjectAssociateCompletionPortInformation,
                                                  ctypes.byref(assoc), ctypes.sizeof(assoc)),
                   "SetInformationJobObject (completion port)")
        except BaseException:
            self.close()
            raise

    def adopt(self, pid: int) -> None:
        """Put the process `pid` (started with CREATE_SUSPENDED) in the job, then resume its threads."""
        h = _check(self.k.OpenProcess(_PROCESS_SET_QUOTA | _PROCESS_TERMINATE, False, pid), "OpenProcess")
        try:
            _check(self.k.AssignProcessToJobObject(self.job, h), "AssignProcessToJobObject")
        finally:
            self.k.CloseHandle(h)
        snap = self.k.CreateToolhelp32Snapshot(_TH32CS_SNAPTHREAD, 0)
        if snap == _INVALID_HANDLE_VALUE:
            _check(False, "CreateToolhelp32Snapshot")
        resumed = 0
        try:
            entry = _THREADENTRY32()
            entry.dwSize = ctypes.sizeof(entry)
            more = self.k.Thread32First(snap, ctypes.byref(entry))
            while more:
                if entry.th32OwnerProcessID == pid:
                    t = _check(self.k.OpenThread(_THREAD_SUSPEND_RESUME, False, entry.th32ThreadID), "OpenThread")
                    try:
                        if self.k.ResumeThread(t) == 0xFFFFFFFF:
                            _check(False, "ResumeThread")
                        resumed += 1
                    finally:
                        self.k.CloseHandle(t)
                more = self.k.Thread32Next(snap, ctypes.byref(entry))
        finally:
            self.k.CloseHandle(snap)
        if not resumed:
            raise OSError(f"no thread of process {pid} to resume")

    def hit_memory_limit(self) -> bool:
        """Whether the job has reported a process reaching the memory limit (the notices queued so far)."""
        if self.port is not None:
            msg, key, ov = wintypes.DWORD(), ctypes.c_size_t(), ctypes.c_void_p()
            while self.k.GetQueuedCompletionStatus(self.port, ctypes.byref(msg), ctypes.byref(key),
                                                   ctypes.byref(ov), 0):
                if msg.value in (_JOB_OBJECT_MSG_PROCESS_MEMORY_LIMIT, _JOB_OBJECT_MSG_JOB_MEMORY_LIMIT):
                    self.memory_hit = True
        return self.memory_hit

    def terminate(self) -> None:
        if self.job is not None:
            self.k.TerminateJobObject(self.job, 1)

    def close(self) -> None:
        for name in ("job", "port"):
            h = getattr(self, name)
            if h is not None:
                self.k.CloseHandle(h)
                setattr(self, name, None)
