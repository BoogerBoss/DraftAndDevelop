"""Run a program with a memory cap (Windows job object): it is killed at the cap instead of starving the machine.

    py tools/capped.py [--gb 12] -- build/all/mgmt/Release/footballmgmt_tests.exe -tse=slow

Exit code: the program's own, or 137 when the cap killed it (the reason is printed). Added 2026-12-08 after a test
looping forever grew footballmgmt_tests.exe to ~80 GB and crashed the PC three times.
"""
import ctypes
import os
import shutil
import ctypes.wintypes as wt
import subprocess
import sys

JOB_OBJECT_LIMIT_PROCESS_MEMORY = 0x100
JOB_OBJECT_LIMIT_JOB_MEMORY = 0x200
JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE = 0x2000
JobObjectExtendedLimitInformation = 9
JobObjectLimitViolationInformation = 13


class IO_COUNTERS(ctypes.Structure):
    _fields_ = [(n, ctypes.c_ulonglong) for n in
                ("ReadOperationCount", "WriteOperationCount", "OtherOperationCount",
                 "ReadTransferCount", "WriteTransferCount", "OtherTransferCount")]


class BASIC_LIMIT(ctypes.Structure):
    _fields_ = [("PerProcessUserTimeLimit", ctypes.c_longlong), ("PerJobUserTimeLimit", ctypes.c_longlong),
                ("LimitFlags", wt.DWORD), ("MinimumWorkingSetSize", ctypes.c_size_t),
                ("MaximumWorkingSetSize", ctypes.c_size_t), ("ActiveProcessLimit", wt.DWORD),
                ("Affinity", ctypes.c_size_t), ("PriorityClass", wt.DWORD), ("SchedulingClass", wt.DWORD)]


class EXTENDED_LIMIT(ctypes.Structure):
    _fields_ = [("BasicLimitInformation", BASIC_LIMIT), ("IoInfo", IO_COUNTERS),
                ("ProcessMemoryLimit", ctypes.c_size_t), ("JobMemoryLimit", ctypes.c_size_t),
                ("PeakProcessMemoryUsed", ctypes.c_size_t), ("PeakJobMemoryUsed", ctypes.c_size_t)]


def main():
    args = sys.argv[1:]
    gb = 12.0
    if args[:1] == ["--gb"]:
        gb = float(args[1])
        args = args[2:]
    if args[:1] == ["--"]:
        args = args[1:]
    if not args:
        print(__doc__)
        return 2
    k32 = ctypes.WinDLL("kernel32", use_last_error=True)
    k32.CreateJobObjectW.restype = wt.HANDLE
    job = k32.CreateJobObjectW(None, None)
    info = EXTENDED_LIMIT()
    info.BasicLimitInformation.LimitFlags = (JOB_OBJECT_LIMIT_PROCESS_MEMORY | JOB_OBJECT_LIMIT_JOB_MEMORY
                                             | JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE)
    cap = int(gb * 1024 ** 3)
    info.ProcessMemoryLimit = cap
    info.JobMemoryLimit = cap
    if not k32.SetInformationJobObject(wt.HANDLE(job), JobObjectExtendedLimitInformation,
                                       ctypes.byref(info), ctypes.sizeof(info)):
        print("capped.py: couldn't set the job's limit", ctypes.get_last_error())
        return 3
    # Started suspended, put in the job, then resumed: it never runs a moment uncapped
    CREATE_SUSPENDED = 0x4
    exe = args[0] if os.path.isfile(args[0]) else shutil.which(args[0])
    if not exe:
        print("capped.py: no program at", args[0])
        return 2
    args = [os.path.abspath(exe)] + args[1:]
    p = subprocess.Popen(args, creationflags=CREATE_SUSPENDED)
    k32.OpenProcess.restype = wt.HANDLE
    hp = k32.OpenProcess(0x1F0FFF, False, p.pid)
    if not k32.AssignProcessToJobObject(wt.HANDLE(job), wt.HANDLE(hp)):
        p.kill()
        print("capped.py: couldn't put the program in the job", ctypes.get_last_error())
        return 3
    # resume its threads
    ntdll = ctypes.WinDLL("ntdll")
    ntdll.NtResumeProcess(wt.HANDLE(hp))
    try:
        code = p.wait()
    except KeyboardInterrupt:
        p.kill()
        raise
    k32.QueryInformationJobObject(wt.HANDLE(job), JobObjectExtendedLimitInformation,
                                  ctypes.byref(info), ctypes.sizeof(info), None)
    peak = info.PeakProcessMemoryUsed / 1024 ** 3
    if peak >= gb * 0.98:
        print(f"capped.py: the program hit the {gb:g} GB cap (peak {peak:.1f} GB, exit {code})")
        return 137 if code != 0 else 0
    print(f"capped.py: peak memory {peak:.1f} GB of the {gb:g} GB cap")
    return code


if __name__ == "__main__":
    sys.exit(main())
