"""Rehearse the driver's controls against the same assembly simulation.

This exercises navigation with scheduling jitter, never Windows delivery.
Only Tests/live.py can provide evidence of actual foreground input.
"""
from collections import Counter
from datetime import datetime
from hashlib import sha256
from random import Random
import struct

from lab import ROOT, Walk, ENTER, E, R, SHIFT, TAB, CTRL, F, Q, SPACE, build
from live import Game
from measure import check, must_fail


class Rehearsal(Game):
    def __init__(self,w,seed,delay):
        self.w=w
        self.rand=Random(seed)
        self.delay=delay
        self.held=0
        self.dx=self.dy=0
        self.s = w.step(1,ENTER)

    def advance(self):
        self.s=self.w.step(1,self.held,self.dx,self.dy)
        self.dx=self.dy=0

    def send(self,*keys,dx=0,dy=0):
        if self.rand.random()<self.delay:
            self.advance()
        self.held=sum({"w":1,"a":4,"s":2,"d":8,"ctrl":CTRL,"shift":SHIFT,"q":Q,
                       "f":F,"e":E,"click":E,"space":SPACE,"tab":TAB,"enter":ENTER,"r":R}[k] for k in keys)
        self.dx+=dx
        self.dy+=dy

    def for_ticks(self,n):
        for i in range(n):
            self.advance()
        return self.s

    def mark(self,note):
        pass

    def wait(self,test,reason,timeout=3):
        for i in range(round((timeout+.2)*60)):
            if test(self.s):
                return self.s
            self.advance()
        raise ValueError((reason,self.s))


def route(r,init,all_boxes,alternate):
    r.for_ticks(init)
    r.baths()
    r.archive(all_boxes)
    r.relay()
    if alternate:
        r.revisit_ward()
    r.ward()
    r.machine()
    r.tanks()
    r.rescue()
    r.records()
    r.till(1 if all_boxes else -1,alternate)
    check(r.s.state==4 and not r.s.faults,"Keine Flucht in der Vorprobe")
    return r.s.time


def test(seed,delay,init,alternate=False):
    with Walk(False) as w:
        return route(Rehearsal(w,seed,delay),init,not alternate and seed%2==0,alternate)


class Reading(Rehearsal):
    """Compare voluntary viewing times. The simulation never pauses."""
    def __init__(self,w,plan,card):
        super().__init__(w,0,0)
        self.plan=plan
        self.card=card
        self.pages=Counter()
        self.maps=Counter()
        self.started=set()

    def advance(self):
        super().advance()
        if self.s.page:
            self.pages[self.s.page]+=1
        if self.held==TAB:
            self.maps[self.s.area]+=1

    def for_ticks(self,n):
        if self.held==TAB:
            n=self.plan
        if self.held==E and self.s.page and self.s.page not in self.started:
            self.started.add(self.s.page)
            n=self.card
        return super().for_ticks(n)


def study():
    folder=ROOT/"Build"/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    folder.mkdir()
    print("Leseversuch",folder.name,flush=True)
    with (folder/"reading.txt").open("x",encoding="utf-8",newline="\n") as log:
        print("Simulation",sha256((ROOT/"Build/lab.exe").read_bytes()).hexdigest(),file=log)
        for label,plan,card,boxes,start in (("quick",3,43,False,3),("study",120,240,False,3),
                                           ("search",120,240,True,3),("seen",120,240,False,88)):
            with Walk(False) as w:
                r=Reading(w,plan,card)
                try:
                    if label=="seen":
                        # A late start makes the same detour unsafe. Confirm
                        # the actual loss instead of accepting any exception.
                        must_fail(lambda t:route(r,t,boxes,False),start)
                        check(w.s.hide==3 and w.s.witnessed and w.s.mask==1,
                              "Beobachteter Einstieg fehlt")
                        print("Einstieg",w.s,file=log)
                        check(w.step(300).state==3,"Kein Zugriff nach verratenem Versteck")
                    else:
                        route(r,start,boxes,False)
                        check(w.s.mistakes==2*boxes and not w.s.bumps,"Abweichung beim Lesen")
                        check(set(r.maps)==set(range(9)) and min(r.maps.values())>=plan
                              and set(r.pages)==set(range(1,10)) and min(r.pages.values())>=card,
                              "Lesezeit oder Plan ausgelassen")
                finally:
                    with (folder/(label+".bin")).open("xb") as file:
                        for t,key,x,y,_ in w.trace:
                            file.write(struct.pack("<4i",t,key,x,y))
                    print(label,plan,card,start,dict(r.maps),dict(r.pages),w.s,file=log,flush=True)
                print(label,"Takte",w.s.time,"Sekunden",round(w.s.time/60,3),"Zustand",w.s.state)


if __name__=="__main__":
    build()
    study()
    for alternate in (False,True):
        for delay,ini in [(0,3),(0,88),(.02,96),(.04,114),(.1,128),(.05,71)]:
            result=[test(seed,delay,ini,alternate) for seed in range(1 if delay==0 else 6)]
            print("Wiederholung, Verzögerung, Beginn, Spielschritte",alternate,delay,ini,result,flush=True)
