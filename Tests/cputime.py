"""Correlate frame counts with CPU time, without enumerating other processes.

Windows reports the idle time as part of kernel time. Subtract idle and the
specific child process to estimate other busy CPU seconds per wall second.
The optional command runs only a hidden route. Live input uses the same
sampler and provides presentation serials instead of timing file lengths.
"""
import csv
import ctypes as c
from datetime import datetime
import hashlib
import subprocess
import sys
import time

from measure import check, must_fail, EXE, PROJECT

kernel=c.WinDLL("kernel32",use_last_error=True)
counter=c.c_uint64
address=c.POINTER(counter)
system_times=kernel.GetSystemTimes
system_times.argtypes=[address]*3
process_times=kernel.GetProcessTimes
process_times.argtypes=[c.c_void_p]+[address]*4


def snapshot(handle,serial):
    idle,system,users,created,exited,priv,app=(counter() for _ in range(7))
    now=time.perf_counter_ns()
    check(system_times(idle,system,users) and process_times(handle,created,exited,priv,app),
          "CPU-Zeiten fehlen")
    return now,serial,system.value+users.value,idle.value,priv.value+app.value


def interval(before,after):
    ns,images,capacity,idle,game=(b-a for a,b in zip(before,after,strict=True))
    check(ns>0 and images>=0 and capacity>0 and idle>=0 and game>=0,"Ungültiges Zeitintervall")
    secs=ns/1e9
    scale=100/ns
    # The OS counters are tick-based and may be slightly out of phase.
    return secs,images/secs,game*scale,(capacity-idle-game)*scale,idle*scale


class Sampler:
    def __init__(self,proc,work):
        self.handle=int(proc._handle)
        self.file=(work/"cpu.csv").open("x",encoding="ascii",newline="")
        self.writer=csv.writer(self.file,lineterminator="\n")
        self.writer.writerow(("ns","frame","total_100ns","idle_100ns","game_100ns"))
        self.deadline=0
        self.sample(0)

    def sample(self,serial):
        if time.perf_counter_ns()>=self.deadline:
            row=snapshot(self.handle,serial)
            self.writer.writerow(row)
            self.file.flush()
            self.deadline=row[0]+1_000_000_000

    def close(self):
        self.file.close()


def summary(work):
    with (work/"cpu.csv").open(encoding="ascii") as f:
        rows=[tuple(map(int,row)) for row in list(csv.reader(f))[1:]]
    values=[interval(a,b) for a,b in zip(rows,rows[1:]) if a[1]>0]
    check(values,"Keine vollständige CPU-Probe nach dem Start")
    print("Abtastungen, mittlere Bilder/s, CPU Spiel, CPU sonst, CPU frei")
    for title,group in (("Alle",values),("Schneller",[v for v in values if v[1]>=60]),
                        ("Langsamer",[v for v in values if v[1]<60])):
        if group:
            duration=sum(v[0] for v in group)
            print(title,len(group),*(round(sum(v[i]*v[0] for v in group)/duration,2) for i in range(1,5)))


def self_test():
    base=(0,0,0,0,0)
    good=(2_000_000_000,240,160_000_000,70_000_000,50_000_000)
    check(interval(base,good)==(2,120,2.5,2,3.5),"Falsche Zuordnung der CPU-Zeit")
    for wrong in (base,(1,-1,8,2,1),(1,5,0,1,1),(1,10,8,1,-1)):
        must_fail(lambda bad:interval(base,bad),wrong)


def measure(flag):
    from check import verify_run
    check(flag in ("-hall","-replay"),"Nur Messungen ohne Spielfenster")
    work=PROJECT/"Build"/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    work.mkdir()
    print(flag,work.name,flush=True)
    (work/"run.txt").write_bytes(f"{flag}\n{hashlib.sha256(EXE.read_bytes()).hexdigest()}\n".encode())
    timings=work/"timing.bin"
    with subprocess.Popen([EXE,flag],cwd=work) as proc:
        observer=Sampler(proc,work)
        try:
            while proc.poll() is None:
                try:
                    proc.wait(timeout=1)
                except subprocess.TimeoutExpired:
                    observer.sample(max(0,timings.stat().st_size//4-1) if timings.exists() else 0)
        finally:
            observer.close()
        check(proc.returncode==0,"Messlauf abgebrochen")
    summary(work)
    verify_run(work,flag)


if __name__=="__main__":
    self_test()
    if sys.argv[1:]!=["selftest"]:
        measure(*sys.argv[1:])
