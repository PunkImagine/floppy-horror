"""Paired attempts against the assembly game. Only keys, mouse deltas and time."""
from datetime import datetime
import hashlib
from math import pi
from lab import Walk, ROOT, E, F, controls
from measure import check, must_fail


def until(w,name):
    for action in controls("finishRoute"):
        w.step(*action)
        if action[-1]==name:
            check(w.s.state==1 and not w.s.faults,"Fehler auf dem Weg zum Versuch")
            return
    raise ValueError("Prüfpunkt fehlt")


def photo(record):
    direct,dark,away,up,glass,wrong,death=record
    check((direct,dark,away,up,glass,wrong,death)==(3,1,1,1,7,3,3),
          "Aufnahme ohne Licht, bei falschem Winkel oder ohne Spiegel")


def ward(note):
    result=[]
    for mode in ("direct","dark","away","up","glass","wrong","caught"):
        with Walk(False) as w:
            until(w,"mirrorName" if mode in ("glass","wrong") else "patientAName")
            old=w.s
            if mode=="dark":
                w.step(1,F)
            if mode in ("away","wrong"):
                w.step(1,0,w.face(0 if mode=="away" else pi))
            if mode=="up":
                w.step(1,0,0,330)
            if mode=="caught":
                w.step(300)
                check((old.gx,old.gy)==(w.s.gx,w.s.gy),"Im Licht weitergelaufen")
                w.step(510,F)
                result.append(w.s.state)
            else:
                w.step(1,E)
                result.append(w.s.jobs)
            note(mode,old,w.s)
    photo(result)
    print("Belichtungen, Gegenproben und Niederlage",result)


def main():
    photo((3,1,1,1,7,3,3))
    must_fail(photo,(3,1,1,1,7,7,3))
    folder=ROOT/"Build"/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    folder.mkdir()
    print("Versuchsreihe",folder.name)
    with (folder/"attempts.txt").open("x",encoding="utf-8",newline="\n") as log:
        def note(*args):
            print(*args,file=log,flush=True)
        note(hashlib.sha256((ROOT/"Build/lab.exe").read_bytes()).hexdigest())
        ward(note)


if __name__=="__main__":
    main()
