"""Rehearse the driver's controls against the same assembly simulation.

This exercises navigation with scheduling jitter, never Windows delivery.
Only Tests/live.py can provide evidence of actual foreground input.
"""
from random import Random

from lab import Walk, ENTER, E, SHIFT, TAB, CTRL, F, Q, SPACE, build
from live import Game
from measure import check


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
                       "f":F,"e":E,"click":E,"space":SPACE,"tab":TAB}[k] for k in keys)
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


def test(seed,delay,init):
    with Walk(False) as w:
        r=Rehearsal(w,seed,delay)
        r.for_ticks(init)
        r.baths()
        r.archive(seed%2==0)
        r.relay()
        r.ward()
        r.machine()
        r.tanks()
        r.rescue()
        r.records()
        r.till(1 if seed%2==0 else -1)
        check(r.s.state==4 and not r.s.faults,"Keine Flucht in der Vorprobe")
        return r.s.time


if __name__=="__main__":
    build()
    for delay,ini in [(0,3),(0,88),(.02,96),(.04,114),(.1,128),(.05,71)]:
        result=[test(seed,delay,ini) for seed in range(1 if delay==0 else 6)]
        print("Verzögerung, Beginn, Spielschritte",delay,ini,result,flush=True)
