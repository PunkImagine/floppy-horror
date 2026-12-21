"""Foreground-only Windows input and read-only presentation checks.

Run only after the presence check has released the workstation. The executable
is launched with no arguments. A single foreign input or focus loss cancels
the run. Only the newly launched game may ask for foreground at startup.
No enumeration, cursor moves to other windows or gameplay via window messages.
"""
from collections import namedtuple
import ctypes as c
from datetime import datetime
import hashlib
from math import atan2, cos, hypot, pi, sin
import struct
import subprocess
import sys
import time

from cputime import Sampler
from measure import EXE, PROJECT, check, must_fail

K = c.WinDLL("kernel32",use_last_error=True)
U = c.WinDLL("user32",use_last_error=True)
P, D, I = c.c_void_p, c.c_uint32, c.c_int32


def api(dll, name, result, *args):
    f = getattr(dll,name)
    f.restype, f.argtypes = result, args
    return f


open_view = api(K,"OpenFileMappingA",P,D,I,c.c_char_p)
map_view = api(K,"MapViewOfFile",P,P,D,D,D,c.c_size_t)
unmap_view = api(K,"UnmapViewOfFile",I,P)
close_file = api(K,"CloseHandle",I,P)
counter = api(K,"QueryPerformanceCounter",I,P)
millis = api(K,"GetTickCount",D)
foreground = api(U,"GetForegroundWindow",P)
request_focus = api(U,"SetForegroundWindow",I,P)
show_normal = api(U,"ShowWindowAsync",I,P,I)
show_above = api(U,"SetWindowPos",I,P,P,I,I,I,I,D)
get_focus = api(U,"GetGUIThreadInfo",I,D,P)
visible = api(U,"IsWindowVisible",I,P)
iconic = api(U,"IsIconic",I,P)
owner = api(U,"GetWindowThreadProcessId",D,P,P)
window_class = api(U,"GetClassNameW",I,P,P,I)
last_input = api(U,"GetLastInputInfo",I,P)
send = api(U,"SendInput",D,D,P,I)
post = api(U,"PostMessageW",I,P,D,P,P)


class Point(c.Structure):
    _fields_ = [("x",I),("y",I)]


cursor = api(U,"GetCursorPos",I,P)
hit = api(U,"WindowFromPoint",P,Point)
client = api(U,"GetClientRect",I,P,P)
to_screen = api(U,"ClientToScreen",I,P,P)
physical = api(U,"SetProcessDPIAware",I)


class Key(c.Structure):
    _fields_ = [("vk",c.c_ushort),("scan",c.c_ushort),("flags",D),("when",D),("tag",P)]


class Mouse(c.Structure):
    _fields_ = [("x",I),("y",I),("wheel",D),("flags",D),("when",D),("tag",P)]


class Packet(c.Union):
    _fields_ = [("key",Key),("mouse",Mouse)]


class Input(c.Structure):
    _fields_ = [("kind",D),("packet",Packet)]


KEYS = dict(up=38,down=40,left=37,right=39,enter=13,esc=27,f11=122,tab=9,
            shift=16,ctrl=17,space=32,**{v:ord(v.upper()) for v in "wasdeqrf"})
TAG = 0x46484D31
ROW = struct.Struct("<Q10I6f3Ii19Ii6I")
Frame = namedtuple("Frame","stamp tick time state choice help active full width height keys "
                   "x y yaw pitch gx gy gap hunt stamina valve crank mask lamp door hide witnessed "
                   "stun cooldown bumps dropped overflow scare remain vision heard sprint quiet "
                   "area jobs station page art sound mistakes age serial")
HEADER = struct.Struct("<IIQQ")
SIZE = 64+256*ROW.size
assert ROW.size == 192 and len(Frame._fields)==47 and c.sizeof(Input) == (40 if c.sizeof(P)==8 else 28)


def packet(key, down, t):
    if key=="click":
        return Input(0,Packet(mouse=Mouse(0,0,0,2 if down else 4,t,TAG)))
    extended = int(key in ("up","left","down","right"))
    return Input(1,Packet(key=Key(KEYS[key],0,extended | (0 if down else 2),t,TAG)))


def stamp(batch,when):
    # Write both union layouts only after constructing the complete batch.
    for event in batch:
        if event.kind:
            event.packet.key.when=when
        else:
            event.packet.mouse.when=when


def clock():
    q = c.c_longlong()
    check(counter(c.byref(q)),"Kein Leistungszähler")
    return q.value


def last():
    pair = (D*2)(8,0)
    check(last_input(c.byref(pair)),"Letzte Eingabe unbekannt")
    return pair[1]


def guarded(ours,active,user,allowed):
    check(ours and active and user in allowed,"Eingriff oder Fokusverlust, Eingabeprüfung abgebrochen")


class TickWindow:
    """Only submit a new batch early in a sampled GetTickCount period."""
    def __init__(self):
        self.tick=None
        self.sampled=0
        self.until=0

    def observe(self,before,tick):
        if self.tick!=tick:
            # The edge occurred after the previous observation. A long gap
            # invalidates this period, even if the current stamp is new.
            self.until=self.sampled+10_000_000 if self.tick is not None else before
            self.tick=tick
        self.sampled=before

    def fresh(self,now):
        return now<self.until


def clear_client(wnd,origin,size,at,window_at):
    # Never move the pointer to acquire focus. Check both the current hit
    # and a grid across the whole game before a single title-bar-free click.
    if not (wnd and size.x>32 and size.y>32 and
            0<=at.x-origin.x<size.x and 0<=at.y-origin.y<size.y):
        return False
    return all(window_at(Point(origin.x+x,origin.y+y))==wnd
               for x in (4,size.x//2,size.x-5)
               for y in (4,size.y//2,size.y-5)) and window_at(at)==wnd


def fps(frames,hz):
    intervals = [(b.stamp-a.stamp)*1e3/hz for a,b in zip(frames,frames[1:])]
    check(intervals and min(intervals)>0 and all(b.serial==a.serial+1 for a,b in zip(frames,frames[1:])),
          "Bildfolge lückenhaft")
    ordered = sorted(intervals)
    n = len(ordered)
    end = int((frames[-1].stamp-frames[0].stamp)//hz)
    per_second = [0]*end
    for f in frames[1:]:
        bucket = (f.stamp-frames[0].stamp-1)//hz
        if bucket<end:
            per_second[bucket] += 1
    return per_second, (ordered[n//2], ordered[(95*n-1)//100], max(ordered))


def rolling_min(frames,hz):
    # A sliding window loses an image only when its left edge passes a
    # presentation. Check all of those edges as well as the fixed buckets.
    least=len(frames)
    last=0
    for i,f in enumerate(frames):
        to=f.stamp+hz
        if to>frames[-1].stamp:
            break
        while last+1<len(frames) and frames[last+1].stamp<=to:
            last+=1
        least=min(least,last-i)
    check(least<len(frames),"Keine volle Sekunde")
    return least


def smooth(per_second,times,least):
    check(min(per_second)>=60 and least>=60,"Sekunde unter 60 Bildern")
    check(times[1]<=16.7,"P95 über 16,7 ms")


def self_test():
    region=(7,Point(10,20),Point(80,60))
    check(clear_client(*region,Point(12,21),lambda pt:7),"Eigener Treffer nicht anerkannt")
    check(not clear_client(*region,Point(12,21),lambda pt:0 if pt.x==50 else 7)
          and not clear_client(*region,Point(9,20),lambda pt:7)
          and not clear_client(*region,Point(12,21),lambda pt:8 if pt.x==12 else 7),
          "Verdeckter Titel würde angeklickt")
    window=TickWindow()
    window.observe(0,0xfffffff0)
    check(not window.fresh(0),"Unbekannter Beginn des Zeitabschnitts")
    window.observe(1_000_000,0xfffffff0)
    window.observe(2_000_000,0)
    check(window.fresh(2_005_000),"Zeitwechsel nicht erkannt")
    window.observe(5_000_000,0)
    check(not window.fresh(11_000_000),"Verlängerte Sendezeit ohne Zeitwechsel")
    window.observe(24_000_000,16)
    check(not window.fresh(24_000_000),"Sendefreigabe trotz Messlücke")
    guarded(True,True,55,{55})
    for args in [(False,True,55,{55}), (True,False,55,{55}), (True,True,56,{55})]:
        must_fail(lambda case:guarded(*case),args)
    r = Frame(*ROW.unpack(bytes(ROW.size)))
    sample = [r._replace(serial=i,stamp=i*10) for i in range(201)]
    check(fps(sample,1000)==([100,100],(10,10,10)),"Fehler des Bildzählers")
    must_fail(lambda data:fps(data,1000),sample[:90]+sample[91:])
    slow = [r._replace(serial=i,stamp=i*20) for i in range(101)]
    check(fps(slow,1000)==([50,50],(20,20,20)),"Langsame Sekunde übersehen")
    check(rolling_min(sample,1000)==100 and rolling_min(slow,1000)==50,"Gleitende Sekunde")
    smooth(*fps(sample,1000),100)
    for case in [([59,75],(10,12,100),59),([80,92],(10,16.71,30),70),([70],(9,12,90),59)]:
        must_fail(lambda bad:smooth(*bad),case)
    pair=(Input*2)(packet("shift",False,3),packet("click",True,3))
    stamp(pair,19)
    check(pair[0].packet.key.when==pair[1].packet.mouse.when==19 and
          pair[0].packet.key.flags==pair[1].packet.mouse.flags==2,"Falscher Eingabezeitpunkt")
    must_fail(lambda t:guarded(True,True,t,{19}),35)
    check(packet("left",False,3).packet.key.flags==3 and packet("click",True,5).packet.mouse.flags==2,
          "Tastenzuordnung")


class Game:
    last_area = 8

    def __init__(self):
        self.work = PROJECT/"Build"/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
        self.work.mkdir()
        self.report = (self.work/"live.txt").open("x",encoding="utf-8",newline="\n")
        self.raw = (self.work/"presents.bin").open("xb")
        self.sent = (self.work/"inputs.txt").open("x",encoding="ascii",newline="\n")
        self.log("Spiel ohne Schalter",hashlib.sha256(EXE.read_bytes()).hexdigest())
        self.window=TickWindow()
        self.held = set()
        self.ptr = self.file = self.wnd = self.proc = None
        self.n = 0
        self.cpu = None
        self.frames = []
        self.s = None

    def log(self,*fields):
        print(*fields,flush=True)
        print(*fields,file=self.report,flush=True)

    def owned(self):
        if not self.wnd or self.proc.poll() is not None:
            return False
        pid = D()
        buf = c.create_unicode_buffer(40)
        return bool(owner(self.wnd,c.byref(pid)) and pid.value==self.proc.pid
                    and window_class(self.wnd,buf,40) and buf.value=="FHBathWindow")

    def active(self):
        return bool(foreground()==self.wnd and visible(self.wnd) and not iconic(self.wnd))

    def window_info(self):
        # Only the owned game thread. No information about other windows.
        if not self.owned():
            return
        thread_id=owner(self.wnd,None)
        size=8+6*c.sizeof(P)+16
        status=(D*(size//4))()
        status[0]=size
        current=foreground()
        self.log("Vordergrund vorhanden",bool(current),"eigen",self.wnd==current,
                 "minimiert",iconic(self.wnd),"sichtbar",visible(self.wnd))
        if thread_id and get_focus(thread_id,c.byref(status)):
            handles=c.cast(c.byref(status,8),c.POINTER(P))
            self.log("Spielthread aktiv",handles[0]==self.wnd,"Fokus",handles[1]==self.wnd)
            return (handles[0]==handles[1]==self.wnd and not any(handles[i] for i in (2,3,4)))

    def title_focus(self,n):
        if not (self.window_info() and visible(self.wnd) and not iconic(self.wnd) and 0<n<256):
            return
        at,origin=Point(),Point()
        box=(Point*2)()
        if not (cursor(c.byref(at)) and client(self.wnd,box) and to_screen(self.wnd,c.byref(origin))):
            self.log("Titel nicht erreichbar")
            return
        size=box[1]
        frame=Frame(*ROW.unpack(c.string_at(self.ptr+64+(n-1)*ROW.size,ROW.size)))
        center=Point(origin.x+size.x//2,origin.y+size.y//2)
        self.log("Titel sichtbar und frei",clear_client(self.wnd,origin,size,center,hit),
                 "Maus über dem Spiel",hit(at)==self.wnd,"Titel aktiv",frame.active)
        if frame.state or not frame.active or not clear_client(self.wnd,origin,size,at,hit):
            return
        t=millis()
        pair=(Input*2)(packet("click",True,t),packet("click",False,t))
        if (self.owned() and not self.active() and cursor(c.byref(at))
                and clear_client(self.wnd,origin,size,at,hit) and last()==self.recent):
            check(send(2,pair,c.sizeof(Input))==2,"Fokusklick abgewiesen")
            self.expected={self.recent,t}
            self.recent=t
            print(clock()-self.start,n,0,0,"title-focus",file=self.sent,flush=True)

    def guard(self):
        self.window.observe(time.perf_counter_ns(),millis())
        current = last()
        owned=self.owned()
        focused=owned and self.active()
        if not owned or not focused or current not in self.expected:
            self.log("Abbruchgrund", "eigenes Fenster",owned,"Vordergrund",focused,
                     "letzte Eingabe vom Prüfer",current in self.expected,
                     "Abstand zur Sendemarke in ms",c.c_int32(current-self.recent).value,
                     "seit dem Versand in ms",c.c_int32(millis()-self.recent).value)
        guarded(owned,focused,current,self.expected)
        if current==self.recent:
            self.expected={current}

    def launch(self):
        # The caller runs the separate presence policy immediately before this
        # program and supplies its decision on stdin. No project-external paths.
        status = sys.stdin.readline().strip()
        check(status.startswith("frei "),"Rechner nicht freigegeben")
        physical()
        self.recent = last()
        self.expected = {self.recent}
        # Request an ordinary initial ShowWindow state even when the caller
        # of this helper runs without a visible console.
        startup = subprocess.STARTUPINFO()
        startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
        startup.wShowWindow = 1
        self.start = clock()
        self.proc = subprocess.Popen([EXE],cwd=self.work,startupinfo=startup)
        self.cpu = Sampler(self.proc,self.work)
        name = f"Local\\FloppyHorror.{self.proc.pid:08X}".encode("ascii")
        t0 = time.perf_counter()
        asked = probed = False
        n = 0
        while self.proc.poll() is None and time.perf_counter()-t0<6:
            current=last()
            if current not in self.expected:
                self.log("Beim Eingriff nach ms",round(1000*(time.perf_counter()-t0)),
                         "Protokoll",bool(self.ptr),"Einträge",n,
                         "eigenes Fenster",self.owned(),"aktiv",self.active() if self.owned() else False)
                raise ValueError("Eingriff beim Start")
            if current==self.recent:
                self.expected={current}
            if not self.file:
                self.file = open_view(4,False,name)
                if self.file:
                    self.ptr = map_view(self.file,4,0,0,SIZE)
                    check(self.ptr,"Keine Lesesicht")
            if self.ptr:
                n,self.wnd,self.hz,_ = HEADER.unpack(c.string_at(self.ptr,HEADER.size))
                if (not asked and self.owned() and visible(self.wnd)
                        and not self.active() and time.perf_counter()-t0>.5 and last()==self.recent):
                    asked = True
                    self.window_info()
                    if iconic(self.wnd):
                        show_normal(self.wnd,1)
                    if last()==self.recent and self.owned() and foreground():
                        self.log("Spiel bittet um Vordergrund",request_focus(self.wnd))
                        if not self.active() and last()==self.recent and self.owned():
                            self.log("Titel einblenden",show_above(self.wnd,-1,0,0,0,0,0x4053))
                if asked and not probed and n and self.owned() and not self.active() and time.perf_counter()-t0>.9:
                    probed=True
                    self.title_focus(n)
                if n and self.owned() and self.active():
                    self.guard()
                    if asked:
                        show_above(self.wnd,-2,0,0,0,0,0x4013)
                    self.read()
                    self.log("Erstes Titelbild nach ms",round(1000*(self.frames[0].stamp-self.start)/self.hz,3),
                             "Hz des Zählers",self.hz)
                    check(self.s.state==0 and self.s.active,"Kein bedienbarer Titel")
                    delay=(clock()-self.start)/self.hz
                    self.log("Bedienbar nach ms",round(delay*1000,3))
                    check(delay<=5,"Titel zu spät")
                    return
            time.sleep(.002)
        self.window_info()
        self.log("Prozessende",self.proc.poll(),"Protokoll",bool(self.ptr),"Einträge",n,
                 "eigenes Fenster",self.owned(),"sichtbar",visible(self.wnd) if self.owned() else False,
                 "aktiv",self.active() if self.owned() else False)
        raise ValueError("Kein aktives Spielfenster")

    def read(self):
        n = D.from_address(self.ptr).value
        check(self.n<=n<self.n+256,"Bildprotokoll überlaufen")
        while self.n<n:
            data = c.string_at(self.ptr+64+(self.n%256)*ROW.size,ROW.size)
            self.s = Frame(*ROW.unpack(data))
            self.n+=1
            check(self.s.serial==self.n,"Lücke im Bildprotokoll")
            self.frames.append(self.s)
            self.raw.write(data)
        self.cpu.sample(self.n)
        return self.s

    def wait(self, test, reason, timeout=3):
        start = time.perf_counter()
        while True:
            self.guard()
            if test(self.read()):
                return self.s
            check(time.perf_counter()-start < timeout, "Zeitüberschreitung bei "+reason)
            time.sleep(.001)

    def for_ticks(self,n):
        end = self.s.tick+n
        return self.wait(lambda s:s.tick>=end,"Spielschritte",n/60+3)

    def send(self,*keys,dx=0,dy=0):
        self.guard()
        pressed = set(keys)
        if self.held==pressed and not (dx or dy):
            return
        events = [packet(k,False,0) for k in sorted(self.held-pressed)]
        if dx or dy:
            events.append(Input(0,Packet(mouse=Mouse(dx,-dy,0,1,0,TAG))))
        events += [packet(k,True,0) for k in keys if k not in self.held]
        batch = (Input*len(events))(*events)
        # Use the first part of the observed 15/16 ms tick. In particular,
        # allow time for Windows to deliver a mouse and key change together.
        # This never accepts a different stamp after submission.
        while True:
            self.guard()
            now=self.window.tick
            if now==self.recent or not self.window.fresh(time.perf_counter_ns()):
                time.sleep(.0005)
                continue
            stamp(batch,now)
            self.guard()
            if self.window.tick==now and self.window.fresh(time.perf_counter_ns()) and millis()==now:
                break
        check(send(len(events),batch,c.sizeof(Input))==len(events),"Windows hat Eingaben abgewiesen")
        self.expected={self.recent,now}
        self.recent = now
        self.held=pressed
        print(clock()-self.start,self.s.serial,dx,dy,"+".join(keys) or "-",file=self.sent,flush=True)
        # Observe delivery before submitting the next batch in the same frame.
        # A foreign stamp or a focus loss still terminates immediately.
        sent_at=time.perf_counter()
        while len(self.expected)>1:
            self.guard()
            if len(self.expected)>1:
                check(time.perf_counter()-sent_at<.3,"Keine Eingabebestätigung von Windows")
                time.sleep(.0005)

    def tap(self,key):
        self.send(key)
        self.for_ticks(3)
        self.send()
        self.for_ticks(2)

    def exit_key(self,key):
        check(not self.held,"Beim Beenden sind noch Tasten gedrückt")
        t = millis()
        pair = (Input*2)(packet(key,True,t),packet(key,False,t))
        self.guard()
        check(send(2,pair,c.sizeof(Input))==2,"Fehlende Taste zum Beenden")
        print(clock()-self.start,self.s.serial,0,0,key,file=self.sent,flush=True)
        check(self.proc.wait(timeout=3)==0,"Fehler beim Schließen")
        self.log(key,"beendet")

    def mark(self,note):
        s=self.s
        self.log(note,"Bild",s.serial,"Takt",s.time,"Zustand",s.state,"Position",round(s.x),round(s.y),
                 "Ventile",s.mask,"Abstand",s.gap,"Kontakte",s.bumps)

    def angle(self,yaw,pitch=0):
        return (round(((yaw-self.s.yaw+pi)%(2*pi)-pi)/.00235),round((pitch-self.s.pitch)/.00235))

    def aim(self,yaw,pitch=0):
        dx,dy = self.angle(yaw,pitch)
        if dx or dy:
            self.send(dx=dx,dy=dy)
            self.wait(lambda s:self.angle(yaw,pitch)==(0,0),"Blickrichtung")

    def walk(self,x,y,mode="",*,keep=False):
        start = self.s
        dx,dy = x-start.x,y-start.y
        dist = hypot(dx,dy)
        rate = {"":3.65,"ctrl":1.8,"shift":5.85}[mode]
        if dist<rate*.5:
            if not keep:
                self.send()
            return
        mx,my = self.angle(atan2(dx,dy))
        self.send(*((mode,"w") if mode else ("w",)),dx=mx,dy=my)
        self.wait(lambda s: s.state!=1 or ((x-s.x)*dx+(y-s.y)*dy)<rate*.5*dist,
                  f"Gang nach {x},{y}",dist/min(rate,3.65)/60+2)
        if not keep:
            self.send()
        check(self.s.state==1 and hypot(x-self.s.x,y-self.s.y)<28,
              f"Ziel verfehlt bei {x},{y}")

    def along(self,*waypoints):
        for i,p in enumerate(waypoints):
            self.walk(*p,keep=i+1<len(waypoints))

    def menu(self):
        for key,pick in (("up",2),("right",0),("a",2),("w",1),("s",2),("d",0),("down",1)):
            self.tap(key)
            check(self.s.choice==pick,"Auswahl mit "+key)
        self.tap("enter")
        check(self.s.help,"Steuerung nicht geöffnet")
        self.for_ticks(43)
        self.tap("enter")
        self.tap("left")
        check(not self.s.help and self.s.choice==2,"Zurück mit Enter")
        self.tap("right")
        check(self.s.choice==0,"Spielen fehlt")
        self.mark("Titel, Steuerung, alle Richtungen")
        self.tap("f11")
        self.wait(lambda s:s.full,"Vollbild")
        self.tap("f11")
        self.wait(lambda s:not s.full,"Fenster")
        self.tap("f11")
        self.wait(lambda s:s.full,"Vollbild")
        self.for_ticks(30)
        self.log("Vollbild",self.s.width,self.s.height)

    def play(self):
        now = clock()
        self.send("enter")
        self.wait(lambda s:s.state==1 and s.full,"Spielbeginn")
        first=next(f for f in reversed(self.frames) if f.state!=1)
        initial=self.frames[first.serial]
        delay=(initial.stamp-now)/self.hz
        self.log("Erstes Spielbild nach ms",round(1000*delay,3))
        check(0<=delay<=3,"Spielbeginn außerhalb des Zeitfensters")
        self.first_play=initial.serial
        self.send()
        self.for_ticks(3)

    def basic_controls(self):
        for button,mask in zip(("w","a","s","d","tab","e","click"),(1,4,2,8,256,16,16)):
            self.send(button)
            self.wait(lambda s:s.keys==mask,"Taste "+button)
            self.for_ticks(6)
            self.send()
            self.wait(lambda s:s.keys==0,"Loslassen "+button)
        self.aim(.3525,-.235)
        self.log("Mausachsen",self.s.yaw,self.s.pitch)
        self.aim(0)
        self.tap("f")
        check(not self.s.lamp,"Licht aus")
        self.tap("f")
        check(self.s.lamp,"Licht an")
        self.mark("Gehen, Plan, Benutzen, Blick, Licht")

    def turn(self,idx,angle,button="e"):
        self.aim(angle)
        self.wait(lambda s:s.valve==idx,"Reichweite des Ventils")
        self.send(button)
        self.wait(lambda s:s.mask & (1<<idx),"Ventil drehen")
        self.send()
        self.mark("Ventil "+"ABC"[idx]+" mit "+button)

    def hide(self,idx,duration):
        check(self.s.door==idx,"Versteck verfehlt")
        self.tap("q")
        check(self.s.hide==idx and not self.s.witnessed,"Kein sicherer Einstieg")
        self.mark("Versteck "+str(idx))
        self.for_ticks(duration)
        self.tap("q")
        check(not self.s.hide,"Versteck nicht verlassen")

    def baths(self):
        self.walk(38,1078,"shift" if self.s.time>90 else "")
        self.tap("f")
        self.along((-1284,1078),(-1284,1350),(-1724,1350))
        self.tap("tab")
        self.along((-2050,1350),(-2050,2510),(-1778,2510),(-1778,2860))
        self.turn(0,0,"click")
        self.walk(-1778,2480,"shift")
        self.hide(3,642)
        self.along((-1285,2491,"ctrl"),(-1285,2774,"ctrl"),(-655,2774),(-300,2885),
                   (300,2885),(655,2774),(1800,2740),(1800,1726),(2144,1726))
        self.turn(1,pi/2)
        self.walk(2120,2190,"shift")
        self.hide(6,919)
        self.along((2120,1726),(1779,1726),(1779,2745),(1160,2745),(659,2825,"ctrl"),
                   (659,3900,"ctrl"),(659,4513),(0,4513),(0,4597))
        self.turn(2,0)
        self.tap("space")
        check(self.s.stun and self.s.cooldown,"Pfiff blieb wirkungslos")
        self.along((717,4585,"shift"),(717,3730,"shift"),(675,3060),(675,1078),(38,1078),(38,-74))
        self.aim(pi)
        self.send("e")
        if self.last_area==0:
            return self.depart()
        self.wait(lambda s:s.area==1,"Fundbüro")
        self.send()
        self.mark("Fundbüro")

    def archive(self,all_boxes):
        self.tap("f")
        self.walk(0,650)
        self.tap("tab")
        self.along((-1150,650),(-1150,1650),(-1530,1650),(-1530,2150))
        self.aim(0)
        self.wait(lambda s:s.station==0,"Rotlicht")
        self.tap("e")
        check(not self.s.jobs,"Im weißen Licht entwickelt")
        self.tap("f")
        self.send("e")
        self.wait(lambda s:s.page==1,"Abzug")
        self.for_ticks(43)
        self.send()
        self.tap("f")
        self.mark("Abzug gelesen")
        self.along((-1530,1620),(-1170,1620),(-1170,660),(490,660),(490,1640),
                   (1050,1640),(1050,1140),(1770,1140),(1770,3240))
        if all_boxes:
            for x in (1912,588):
                self.along((x,3240),(x,4150))
                self.aim(0)
                self.tap("e")
                check(self.s.jobs==1,"Falsches Fach gab Schlüssel")
                self.walk(x,3240)
        self.along((1250,3240),(1250,4150))
        self.aim(0)
        self.tap("click")
        check(self.s.jobs==3,"Schlüssel fehlt")
        self.mark("Schlüssel aus Fach 17")
        self.along((1250,3240),(-380,3240),(-380,4030),(-1610,4030),(-1610,4250))
        self.aim(0)
        self.send("e")
        if self.last_area==1:
            return self.depart()
        self.wait(lambda s:s.area==2,"Rufanlage")
        self.send()
        self.mark("Rufanlage")

    def relay(self):
        self.tap("tab")
        self.along((0,566),(-1610,566),(-1610,794))
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.page==2,"Schaltplan")
        self.for_ticks(47)
        self.send()
        self.along((-1508,625),(-600,635),(-600,1435),(-1620,1488),(-1620,2420),
                   (-1441,3320),(-1775,3510),(-1775,4050))
        self.aim(0)
        self.tap("space")
        check(self.s.jobs==3 and self.s.hunt,"Westruf")
        self.mark("Westruf")
        self.tap("f")
        self.along((-1775,3802),(-771,3802),(890,3802),(1641,3270),(1641,2414),
                   (1984,2258),(1984,1276),(759,1276),(759,764),(1703,764),(1703,450))
        self.aim(pi)
        self.tap("space")
        check(self.s.jobs==7,"Ostruf")
        self.mark("Ostruf")
        self.along((1703,765),(750,765),(750,1340),(750,2144,"ctrl"),(725,2360,"ctrl"))
        self.hide(2,80)
        self.along((800,2320),(1602,2345),(1650,2450),(1650,3010),(1379,3670),(180,3689),(180,4050))
        self.aim(0)
        self.tap("space")
        check(self.s.jobs==15,"Nordruf")
        self.mark("Nordruf")
        self.tap("f")
        self.along((180,3840),(-1423,3680),(-1431,2881),(-1528,1537),(-392,1537),(-392,2952))
        self.aim(0)
        self.send("e")
        if self.last_area==2:
            return self.depart()
        self.wait(lambda s:s.area==3,"Bewegungsbad")
        self.send()
        self.mark("Bewegungsbad")

    def retry_ward(self,restart=False):
        # Let the patient reach the reader. R clears the campaign, Enter retries this wing.
        self.walk(0,674)
        self.aim(0)
        self.tap("e")
        check(self.s.jobs==1 and self.s.hunt,"Patientin fehlt")
        self.wait(lambda s:s.state==3,"Zugriff am Patientenblatt",15)
        self.mark("Niederlage im Bewegungsbad")
        if restart:
            self.tap("r")
            s=self.s
            check(s.state==1 and not (s.area or s.mask or s.hunt or s.jobs or s.mistakes)
                  and s.lamp and s.time<20,"R hat den bisherigen Fortschritt übernommen")
            self.mark("Von der Patientin mit R zurück zur Kasse")
            return
        elapsed=self.s.time
        self.tap("enter")
        s=self.s
        check(s.state==1 and s.area==3 and s.mask==7 and (s.x,s.y)==(0,160) and s.lamp
              and not (s.hunt or s.jobs) and elapsed<=s.time<elapsed+20,
              "Neustart am Abschnitt hat den Fortschritt verändert")
        self.mark("Abschnitt mit Enter neu begonnen")

    def revisit_ward(self):
        # Both resets in the same process also cross the 1,000 s counter rebase.
        self.retry_ward(restart=True)
        self.baths()
        self.archive(False)
        self.relay()
        self.retry_ward()

    def ward(self):
        self.tap("tab")
        self.walk(0,674)
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.page==3,"Röntgenbild")
        self.for_ticks(47)
        self.send()
        self.along((-475,357),(-1665,415),(-1690,2000))
        for idx in (1,2,3):
            if idx==2:
                self.walk(-1690,4172)
                self.aim(0)
            else:
                if idx==3:
                    self.along((-1690,3780),(-500,3920),(575,3940),(1660,3855),(1660,580))
                self.aim(atan2(self.s.gx-self.s.x,self.s.gy-self.s.y))
            self.tap("e")
            check(self.s.jobs==(2<<idx)-1,"Aufnahme verfehlt")
            self.mark(("Direkt A","Spiegel B","Direkt C")[idx-1])
        self.along((1330,585),(1340,1770),(623,1770),(630,2670),(510,3150))
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.area==4,"Maschinenhaus")
        self.send()
        self.mark("Maschinenhaus")

    def machine(self):
        self.tap("tab")
        self.walk(0,674)
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.page==4,"Lastverteilung")
        self.for_ticks(47)
        self.send()
        self.along((-1580,590),(-1600,1720))
        self.aim(0)
        self.tap("e")
        check(self.s.jobs==3 and self.s.hunt,"Rote Sicherung")
        self.tap("f")
        self.along((-1588,615),(1510,615),(1530,1275))
        self.aim(0)
        self.tap("e")
        check(self.s.jobs==5,"Motor")
        self.mark("Motor an")
        self.along((1236,1275),(1236,2180))
        self.tap("space")
        check(self.s.stun,"Der Pfiff hat die Wache verfehlt")
        self.along((530,2230,"shift"),(473,2450,"shift"))
        self.hide(2,180)
        self.along((479,2280),(-523,2280),(-1260,2230),(-1228,3060),(-1443,3060),
                   (-1443,3510),(-1640,4150))
        self.aim(0)
        self.tap("e")
        check(self.s.jobs==13,"Weiße Sicherung")
        self.along((-1610,3805),(-1290,3745),(1290,3745),(1510,4150))
        self.aim(0)
        self.tap("e")
        check(self.s.jobs==21,"Pumpe")
        self.mark("Stromkreis geschlossen")
        self.along((1220,3730),(1220,2280),(-482,2280),(-480,3280))
        self.tap("f")
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.area==5,"Schwallbecken")
        self.send()
        self.mark("Schwallbecken")

    def tanks(self):
        start=self.s.time
        self.tap("tab")
        self.walk(0,575)
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.page==5,"Warnkarte")
        self.for_ticks(43)
        self.send()
        self.tap("f")
        for idx,(x,y) in enumerate([(-1560,785),(1360,1635),(-1190,2485),(1410,3335)]):
            self.walk(x,y-179)
            self.aim(0,-.235)
            self.wait(lambda s:(s.time-start)%348<76,"Niedrigwasser",6.4)
            self.walk(x,y+653,"shift")
            check(self.s.jobs==(4<<idx)-1,"Steg verfehlt")
            self.mark("Steg "+str(idx+1))
        self.tap("f")
        self.along((-1470,4023),(-1470,4190))
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.area==6,"Bahn 17")
        self.send()
        self.mark("Bahn 17")

    def rescue(self):
        self.tap("tab")
        self.walk(-1060,640)
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.page==6,"Rettungsplan")
        self.for_ticks(43)
        self.send()
        self.along((-1370,640),(-1370,1710),(-1980,1920),(-1980,2720),(-1680,3380))
        self.aim(0)
        self.tap("e")
        check(self.s.jobs==3,"Leine fehlt")
        self.along((-1980,2720),(-1980,1920),(-1370,1710),(-1370,549),(1440,549),(1690,2990))
        self.aim(0)
        self.tap("e")
        check(self.s.jobs==7,"Winde lose")
        self.along((1330,2760),(1270,1520),(0,1510),(0,1730))
        self.aim(0,-.17)
        self.tap("e")
        check(self.s.jobs==15,"Ring verfehlt")
        self.send("s")
        self.wait(lambda s:s.jobs!=15,"Rückwärts ziehen",8)
        self.send()
        check(self.s.jobs==31 and self.s.y<695,"Leine abgesprungen")
        self.mark("Rettung")
        self.walk(0,1730)
        self.aim(0,-.42)
        self.tap("e")
        check(self.s.jobs==63,"Marke fehlt")
        self.along((1313,1600),(1325,3820),(1250,4190))
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.area==7,"Protokoll")
        self.send()
        self.mark("Protokoll")

    def records(self):
        self.tap("tab")
        self.along((0,432),(-1540,454),(-1540,970))
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.page==7,"Räumungsakte")
        self.for_ticks(43)
        self.send()
        self.along((-1540,500),(0,500),(0,1530),(-436,1730))
        self.aim(0)
        self.tap("e")
        check(self.s.jobs==3 and self.s.hunt,"Wache fehlt")
        self.walk(0,1720)
        self.aim(0,-.14)
        self.tap("space")
        self.wait(lambda s:s.jobs==7 and s.stun,"Wache auf der Platte",8)
        self.mark("Abdruck")
        self.tap("f")
        self.along((1120,1650,"shift"),(1550,1790,"shift"))
        self.hide(2,147)
        self.along((1730,1734),(1790,2370),(1730,2930))
        self.aim(0,-.24)
        self.tap("e")
        check(self.s.jobs==15,"Kopie fehlt")
        self.along((1170,2860),(1150,3726),(638,3750))
        self.aim(-1.6)
        self.tap("space")
        check(self.s.stun,"Zweiter Pfiff verfehlt")
        self.along((617,4233,"shift"),(-641,4242,"shift"),(-1640,4180,"shift"))
        self.tap("f")
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.area==8,"Kasse")
        self.send()
        self.mark("Kasse")

    def clock_face(self,m):
        a=m*pi/30
        dx=82*sin(a)-self.s.x
        dy=2088-self.s.y
        self.aim(atan2(dx,dy),atan2(10+82*cos(a),hypot(dx,dy)))
        self.tap("e")

    def till(self,side,wrong_minute=False):
        self.tap("tab")
        self.walk(0,660)
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.page==8,"Letzte Karte")
        self.for_ticks(43)
        self.send()
        self.along((-581,647),(-581,1394),(0,1648),(0,1900))
        self.aim(0)
        self.for_ticks(6)
        if wrong_minute:
            self.clock_face(15)
            check(self.s.jobs==1,"Falsche Uhrzeit angenommen")
            self.mark("03:15 abgewiesen")
            self.for_ticks(21)
        self.clock_face(17)
        check(self.s.jobs==3,"Uhr falsch gestellt")
        self.mark("Stechuhr auf 03:17")
        self.along((side*1470,1830),(side*1470,2491),(side*662,2491),
                   (side*662,3142),(0,3200))
        self.aim(0)
        self.send("e")
        self.wait(lambda s:s.page==9,"Wachbild")
        self.for_ticks(21)
        for key in "adwwdsssdwwwdss":
            self.send("e",key)
            self.for_ticks(3)
            self.send("e")
            self.for_ticks(3)
        check(self.s.jobs==7 and self.s.page==9,"Streifen nicht ausgerichtet")
        self.mark("Wachbild zusammengesetzt")
        self.for_ticks(65)
        self.send()
        self.along((side*1580,3142),(side*1620,4160))
        self.aim(0)
        self.wait(lambda s:s.station==(2 if side<0 else 3),"Drehkreuz")
        self.mark("Ich gehe" if side<0 else "Sie geht")
        self.send("e")
        self.depart()

    def depart(self):
        self.wait(lambda s:s.state==4,"Ausgang")
        self.send()
        self.mark("Entkommen")

    def ending(self):
        self.for_ticks(24)
        self.tap("right")
        check(self.s.choice==1,"Beenden fehlt")
        self.tap("a")
        check(self.s.choice==0,"Wiederholen fehlt")
        self.play()
        check(self.s.mask==0 and self.s.lamp,"Unvollständiger Neustart")
        self.mark("Neustart über Schlussmenü")

    def lose(self,restart=True):
        self.along((38,1078),(-665,1078),(-665,2760))
        self.wait(lambda s:s.state==3,"Niederlage",30)
        self.mark("Niederlage")
        self.tap("down")
        check(self.s.choice==1,"Keine Auswahl nach Niederlage")
        if not restart:
            return
        self.tap("up")
        self.tap("r")
        check(self.s.state==1 and self.s.time<20,"R startet nicht neu")
        self.mark("Neustart mit R")

    def finish_measurement(self,first,last):
        frames = self.frames[first-1:last]
        check(all(f.full and f.active for f in frames),"Vollbild unterbrochen")
        per_second, times = fps(frames,self.hz)
        self.log("Vollbild",first,last,len(per_second),"Sekunden, Minimum",min(per_second),
                 "Median/P95/Max ms",*(round(x,3) for x in times))
        least=rolling_min(frames,self.hz)
        self.log("Minimum in gleitenden Sekunden",least)
        if hasattr(frames[0],"area"):
            for level in sorted({f.area for f in frames}):
                intervals=sorted(1000*(b.stamp-a.stamp)/self.hz
                                 for a,b in zip(frames,frames[1:]) if b.area==level)
                n=len(intervals)
                if n:
                    self.log("Etage",level,n,"Bilder, Median/P95/Max ms",
                             *(round(intervals[k],3) for k in (n//2,(95*n-1)//100,-1)))
        self.log("Unter 60",[(i,n) for i,n in enumerate(per_second) if n<60])
        self.log("Audiopuffer verloren, Stimmen erschöpft",frames[-1].dropped,frames[-1].overflow)
        check(not frames[-1].dropped and not frames[-1].overflow,"Tonaussetzer")
        smooth(per_second,times,least)
        return per_second,times

    def exercise(self,mode):
        self.launch()
        self.menu()
        if mode=="quit":
            self.tap("up")
            check(self.s.choice==2,"Beenden fehlt im Titel")
            self.exit_key("enter")
            return
        self.play()
        first = self.first_play
        if mode!="route":
            self.basic_controls()
        if mode!="smoke":
            self.baths()
            if self.last_area>=1:
                self.archive(mode=="full")
            if self.last_area>=2:
                self.relay()
            if self.last_area>=3:
                if mode=="alternate":
                    self.revisit_ward()
                self.ward()
            if self.last_area>=4:
                self.machine()
            if self.last_area>=5:
                self.tanks()
            if self.last_area>=6:
                self.rescue()
            if self.last_area>=7:
                self.records()
            if self.last_area>=8:
                self.till(1 if mode=="full" else -1,mode=="alternate")
            if mode=="alternate":
                self.for_ticks(24)
                self.tap("right")
                check(self.s.choice==1,"Beenden fehlt im Schlussmenü")
                self.finish_measurement(first,self.s.serial)
                self.exit_key("enter")
                return
            self.ending()
        if mode!="route":
            self.lose(mode!="smoke")
        self.finish_measurement(first,self.s.serial)
        if mode=="smoke":
            self.exit_key("enter")
        else:
            self.exit_key("esc")

    def stop(self):
        if self.proc and self.owned():
            if self.held and self.active():
                keys = [packet(k,False,millis()) for k in sorted(self.held)]
                send(len(keys),(Input*len(keys))(*keys),c.sizeof(Input))
            # Cleanup only. All controls, including regular exit, use SendInput.
            post(self.wnd,16,0,0)
        if self.proc:
            try:
                self.proc.wait(timeout=3)
            except subprocess.TimeoutExpired:
                # The only process this test can ever close is its own child.
                self.proc.terminate()
                self.proc.wait()
            self.log("Rückgabe", self.proc.returncode, "Bilder", self.n)
        if self.ptr:
            unmap_view(self.ptr)
        if self.file:
            close_file(self.file)
        self.report.close()
        self.raw.close()
        self.sent.close()
        if self.cpu:
            self.cpu.close()


if __name__=="__main__":
    self_test()
    if sys.argv[1:]!=["selftest"]:
        if len(sys.argv)==4:
            # Earlier milestone snapshots have shorter campaigns and E1 also
            # has a shorter record. Only accept byte-identical local releases.
            stage,folder=sys.argv[2:]
            check(stage in ("E1","E2"),"Unbekannter Stand")
            EXE=(PROJECT/folder/"Release"/EXE.name).resolve()
            check(EXE.is_relative_to(PROJECT/"Build"),"Unerwarteter Archivort")
            rev={"E1":"ac29aac","E2":"baca422"}[stage]
            check(subprocess.check_output(["git","show",rev+":Release/"+EXE.name],cwd=PROJECT)
                  == EXE.read_bytes(),"Abweichender Archivstand")
            Game.last_area=int(stage[1])-1
            if stage=="E1":
                ROW=struct.Struct("<Q10I6f3Ii18I")
                Frame=namedtuple("Frame",Frame._fields[:38]+("serial",))
                SIZE=64+256*ROW.size
                self_test()
        check(len(sys.argv) in (2,4) and sys.argv[1] in ("full","smoke","route","quit","alternate"),"Prüfart fehlt")
        game=Game()
        try:
            print(game.work.name,flush=True)
            game.exercise(sys.argv[1])
        except Exception as exc:
            game.log("Abbruch",str(exc))
            if game.s:
                game.mark("Letzter Stand")
                game.log("Letztes Bild",game.s)
            raise
        finally:
            game.stop()
