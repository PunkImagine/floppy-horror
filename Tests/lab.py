"""Explore keyboard routes using the game's world step, without drawing or mixing."""
from collections import namedtuple
from math import hypot, atan2, pi
from pathlib import Path
import struct
import subprocess
import re

ROOT = Path(__file__).resolve().parents[1]
Fields = namedtuple("Fields", "x y gx gy yaw pitch time state energy lock hunt seen heard gap alert "
                   "stun cooldown valve mask crank hide witnessed door lamp bumps faults scare seconds "
                   "chase touch choice help area jobs station page minute aimed mistakes ending")
FORMAT = struct.Struct("<6f34i")
E, SHIFT, ENTER, R, TAB, CTRL, SPACE, F, Q = (1 << i for i in range(4, 13))


def build():
    subprocess.run(["cmd.exe", "/d", "/c", "Tests\\lab.bat"], cwd=ROOT, check=True)


def controls(label,visiting=False):
    """Read an input sequence, never a position or a state override."""
    data = "\n".join((ROOT/"Source"/name).read_text(encoding="utf-8")
                     for name in ("routes.inc","orders.inc","endurance.inc","workroute.inc","visit.inc"))
    raw = data.split(label+" label dword",1)[1].split("    dd 0",1)[0]
    locker = data.split("firstLocker macro lampKey")[1].split("endm")[0]
    for light in ("TORCH_KEY","0"):
        raw = raw.replace("    firstLocker "+light,locker.replace("lampKey",light))
    raw = raw.replace("    walkHall",data.split("walkHall macro")[1].split("endm")[0])
    masks = {"USE_KEY":E, "RUN_KEY":SHIFT, "ENTER_KEY":ENTER, "RESTART_KEY":R,
             "MAP_KEY":TAB, "QUIET_KEY":CTRL, "WHISTLE_KEY":SPACE, "TORCH_KEY":F, "HIDE_KEY":Q}
    for fields in re.findall(r"^\s*stepInput ([^;\n]+)",raw,re.M):
        args = [p.strip() for p in fields.split(",")]+["0"]*4
        keys = 0
        for name in args[1].split(" or "):
            keys |= masks[name] if name in masks else int(name)
        if args[0]=="65535":
            target=args[4]
            if visiting and label not in ("visitRelay","visitPower","visitFiles") and target.startswith("resume"):
                target="visit"+target[6:]
            yield from controls(target,visiting or label=="insideRoute")
            return
        yield int(args[0]), keys, int(args[2]), int(args[3]), args[4] if args[4]!="0" else ""


class Walk:
    def __init__(self, verbose=True):
        self.p = subprocess.Popen([ROOT/"Build/lab.exe"], cwd=ROOT/"Build", stdin=subprocess.PIPE, stdout=subprocess.PIPE)
        self.trace = []
        self.show = verbose
        self.step(0)

    def close(self):
        self.p.stdin.close()
        if self.p.wait():
            raise ValueError("Lab failed")
        self.p.stdout.close()

    def __enter__(self):
        return self

    def __exit__(self, *_):
        self.close()

    def step(self, t, key=0, turn=0, tilt=0, cap=""):
        self.p.stdin.write(struct.pack("<4i", t, key, turn, tilt))
        self.p.stdin.flush()
        self.s = s = Fields(*FORMAT.unpack(self.p.stdout.read(FORMAT.size)))
        if t:
            self.trace.append((t, key, turn, tilt, cap))
        if self.show:
            print(len(self.trace), s.time, s.state, key, round(s.x), round(s.y), s.energy,
                  s.hunt, (round(s.gx), round(s.gy)), s.gap, s.chase, s.cooldown,
                  s.door, s.hide, s.witnessed, s.valve, s.mask, s.bumps)
        return s

    def face(self, angle):
        return round(((angle-self.s.yaw+pi)%(2*pi)-pi)/0.00235)

    def line(self, x, y, key=1, cap=""):
        s = self.s
        dx, dy = x-s.x, y-s.y
        v = 1.8 if key & CTRL else (5.85 if key & SHIFT else 3.65)
        steps = round(hypot(dx, dy)/v)
        if key & SHIFT and (steps>s.energy or s.lock):
            raise ValueError(("Not enough breath",s.time,steps,s.energy))
        return self.step(max(steps,1), key, self.face(atan2(dx,dy)), 0, cap)

    def follow(self, coords, key=1):
        for x,y in coords:
            self.line(x,y,key)
        return self.s

    def run_to(self,x,y,cap=""):
        from endurance import breath_after
        s = self.s
        dx,dy = x-s.x,y-s.y
        remaining = hypot(dx,dy)
        energy,locked = s.energy,s.lock
        t = 0
        while remaining>0:
            t += 1
            new,locked = breath_after(energy,locked,33,s.time+t)
            rate = 5.85 if new<energy else 3.65
            if remaining < rate/2:
                t -= 1
                break
            remaining -= rate
            energy = new
        return self.step(max(t,1),33,self.face(atan2(dx,dy)),0,cap)

    def replay(self, route):
        for entry in route:
            self.step(*entry)

    def asm(self):
        lines = []
        for t, key, turn, tilt, cap in self.trace:
            tail = [turn,tilt,cap]
            while tail and not tail[-1]:
                tail.pop()
            lines.append("    stepInput "+",".join(map(str,[t,key,*tail])))
        return "\n".join(lines)+"\n    dd 0\n"


if __name__ == "__main__":
    build()
    with Walk() as w:
        w.step(30)
        w.step(1,ENTER)
        w.step(325,1)
        assert abs(w.s.y-1067.25)<.01 and w.s.state == 1
        w.line(-1280,1078)
        w.line(-1280,1350)
        w.line(-1724,1350)
        assert w.s.door
        w.step(1,Q)
        assert w.s.hide and not w.s.witnessed
        w.step(1)
        w.step(1,Q)
        assert not w.s.hide
