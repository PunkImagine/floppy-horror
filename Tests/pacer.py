"""An experienced run through the assembly simulation, with no state writes."""
from datetime import datetime
import hashlib
import struct
from math import hypot,atan2,pi
from lab import Walk, ROOT, ENTER, E, F, SHIFT, SPACE, CTRL, Q, FORMAT
from measure import check,must_fail
from attempts import minute


class Run(Walk):
    def __init__(self):
        super().__init__(False)
        self.rows=[]
        self.step(1,ENTER)

    def step(self,*args,**kwargs):
        s=super().step(*args,**kwargs)
        if hasattr(self,"rows"):
            self.rows.append(s)
            check(s.state in (1,4) and not s.mistakes and not s.bumps and not s.faults,
                  "Route nicht fehlerfrei "+str(s))
        return s

    def go(self,*points):
        """Sprint while the game permits, except on explicit quiet legs."""
        for x,y,*key in points:
            if key:self.line(x,y,key[0])
            else:self.run_to(x,y)
            check(hypot(self.s.x-x,self.s.y-y)<7,"Wegpunkt verfehlt "+str(self.s))

    def use(self,job,yaw=0,key=E,hold=1):
        s=self.step(1,0,self.face(yaw),round(-self.s.pitch/.00235))
        check((s.station if s.area else s.valve)==job,"Falsches Ziel "+str(s))
        return self.step(hold,key)

    def start_section(self,area):
        check(self.s.area==area and not self.s.jobs,"Fehlender Abschnitt "+str(self.s))


def baths(w):
    w.start_section(0)
    w.step(1,F)
    w.go((55,900),(322,991),(1248,1073),(1650,1166),(1840,1462),(1958,1548),(2114,1662))
    w.use(1,pi/2,E,126)
    # B to A via the south doors, C through the western maintenance hall.
    w.go((1888,1532),(1685,1180),(1492,1138),(820,1078),(-1054,1070),
         (-1370,1360),(-2024,1390),(-2024,2380),(-1864,2468),(-1762,2820))
    w.use(0,0,E,126)
    w.step(1,SPACE)
    w.go((-1783,2395))
    w.step(1,Q)
    check(w.s.hide and not w.s.witnessed,'Kein Schutz')
    w.step(130)
    w.step(1,Q)
    w.go((-1367,2488,1|CTRL),(-1346,2740,1|CTRL),(-683,2755,1),(-669,3940,1),(-663,4434),(-101,4583))
    w.use(2,0,E,126)
    w.step(1,SPACE)
    w.go((683,4503),(692,1130),(54,1035),(42,-38))
    w.use(3,pi)


def office(w):
    w.start_section(1)
    if w.s.lamp:
        w.step(1,F)
    w.go((-781,519),(-1410,1092),(-1456,2112))
    w.use(0)
    w.go((-1053,995),(-799,795),(-564,818),(-300,574),(385,680),(467,1265),
         (601,1504),(813,1485),(1256,1191),(1390,1017),(1580,1263),
         (1591,3038),(1300,4118))
    w.use(2)
    w.go((527,3173),(149,3136),(-252,3300),(-660,3625),(-1526,4244))
    w.use(4)


def relay(w):
    w.start_section(2)
    if w.s.lamp:
        w.step(1,F)
    w.go((-1478,812))
    w.use(0)
    w.go((-822,1025),(-779,1222),(-1402,1640),(-1449,3319),(-1650,4059))
    w.use(1,0,SPACE)
    w.go((-1442,3116,1),(-844,3122,1),(342,3041,1),(1594,2776,1),(1584,2483),
         (1421,2186),(1398,1272),(955,1192),(933,1036),(1568,430))
    w.use(2,pi,SPACE)
    w.go((1341,399),(913,994),(946,1192),(1044,1247),(1044,2238),(1456,2400),
         (1504,2644),(384,3024),(-1045,3103),(-1346,3140),(-1355,3328),(66,4055))
    w.use(3,0,SPACE)
    w.go((-443,4077),(-1246,3378),(-1303,3078),(-1063,3105),(-406,3080))
    w.use(4)


def therapy(w):
    w.start_section(3)
    if not w.s.lamp:
        w.step(1,F)
    w.go((0,641))
    w.use(0)
    w.go((-1248,792),(-1517,945),(-1630,1873))
    def expose(job,flags,mirror=False):
        s=w.s
        y=8992-s.gy if mirror else s.gy
        w.use(job,atan2(s.gx-s.x,y-s.y))
        check(w.s.jobs==flags,"Fehlbelichtung "+str(w.s))
    expose(1,3)
    w.go((-1643,4305))
    expose(2,7,True)
    w.go((-1074,3659),(1102,3600),(1448,3232),(1595,830))
    expose(3,15)
    w.go((1176,1613),(795,1787),(492,3133))
    w.use(4)


def engine(w):
    w.start_section(4)
    if w.s.lamp:
        w.step(1,F)
    w.go((0,640))
    w.use(0)
    w.go((-1037,784),(-1476,1739))
    w.use(1)
    w.go((-1013,790),(1036,813),(1386,1291))
    w.use(2)
    w.go((1189,1511),(1005,2187),(-802,2274))
    w.step(1,SPACE)
    w.go((-1432,2472),(-1280,3030))
    w.step(1,Q)
    check(w.s.hide and not w.s.witnessed,'Kein Schutz')
    w.step(480)
    w.step(1,Q)
    w.go((-1488,3062,1|CTRL),(-1520,3123,1|CTRL),(-1542,4168))
    w.use(3)
    w.go((-981,3952))
    w.step(1,SPACE)
    w.go((-711,3782),(1033,3779),(1410,4160))
    w.use(4)
    w.go((1470,3529),(1468,3294),(1374,2513),(958,2469),(322,2408))
    check(not w.s.cooldown,'Pfiff zu früh')
    w.step(1,SPACE)
    w.go((-409,2471),(-515,3277))
    w.use(5)


def tanks(w):
    w.start_section(5)
    origin=w.s.time
    w.go((0,544))
    w.use(0)
    # Cross near the inside edges. Only wait if the current crest will catch us.
    for x,y in ((-1356,785),(1156,1635),(-986,2485),(1206,3335)):
        w.go((x,y-51))
        phase=(w.s.time-origin)%348
        if phase>69:
            w.step(348-phase)
        w.go((x,y+550))
    w.go((-1378,4181))
    w.use(5)


def rescue(w):
    w.start_section(6)
    w.go((-1041,625))
    w.use(0)
    w.go((-1281,871),(-1380,1458),(-1889,2332),(-1744,3347))
    w.use(1)
    w.go((-1820,2381),(-1397,1463),(-1259,878),(-1163,795),
         (-891,810),(1002,1835),(1123,2193),(1573,2979))
    w.use(2)
    w.go((990,1834),(82,1670))
    w.use(3)
    while w.s.jobs==15:
        y=w.s.y
        check(w.step(1,SHIFT|2).y<y,'Leine fest')
    check(w.s.jobs==31,"Kein Zug")
    w.go((134,1678))
    w.use(3)
    w.go((994,1834),(1113,3555),(1214,4173))
    w.use(4)


def records(w):
    w.start_section(7)
    if w.s.lamp:
        w.step(1,F)
    w.go((-1186,640),(-1467,936))
    w.use(0)
    w.go((-1163,1541),(-492,1698))
    w.use(1)
    w.go((-142,1772))
    w.use(2,0,SPACE)
    # Start running while the attendant still has the last metres to go.
    w.step(200)
    w.go((1162,1798),(1557,2091),(1671,2896))
    w.use(3)
    check(w.s.jobs==15,'Keine Akte')
    w.go((1119,3189),(989,3718),(198,3918),(-1542,4168))
    w.use(4)


def cashier(w):
    w.start_section(8)
    w.go((0,656))
    w.use(0)
    w.go((-226,801),(-239,1094),(-28,1863))
    minute(w,17)
    w.step(1,E)
    check(w.s.jobs==3,"Uhr")
    w.go((-1168,2020),(-1172,2425),(-933,2732),(-922,2957),(-98,3212))
    w.use(4)
    for k in (1,1,8,2,2,2,8,1,1,1,8,2,2):
        w.step(1,E|k)
        w.step(1,E)
    check(w.s.jobs==7,"Streifen")
    w.go((-877,3313),(-1088,3625),(-1497,4155))
    w.use(2)


SECTIONS=(baths,office,relay,therapy,engine,tanks,rescue,records,cashier)
INPUT=struct.Struct("<4i")


def duration(lengths):
    check(len(lengths)==len(SECTIONS) and min(lengths)>0 and sum(lengths)>=8*60*60,
          "Schnellweg zu kurz oder Abschnitt fehlt")


def replay(folder,expected):
    """Expand every interval on a fresh instance, including all 60 Hz ticks."""
    raw=(folder/"fast-input.bin").read_bytes()
    controls=list(INPUT.iter_unpack(raw))
    check(controls[0]==(1,ENTER,0,0) and len(controls)==len(expected),"Kein normaler Start")
    lengths=[0]*len(SECTIONS)
    run=walk=cover=remaining=0
    with Walk(False) as w,(folder/"fast-ticks.bin").open("xb") as out:
        for i,(ticks,key,dx,dy) in enumerate(controls):
            check(ticks>0,"Leerer Eingabeabschnitt")
            for t in range(ticks):
                old=w.s
                s=w.step(1,key,0 if t else dx,0 if t else dy)
                out.write(FORMAT.pack(*s))
                if not i:
                    check(s.time==0 and s.state==1 and not s.area,"Start zählt zur Spielzeit")
                    continue
                check(old.state==1 and s.state in (1,4) and s.time==old.time+1
                      and not (s.bumps or s.faults or s.mistakes or s.witnessed),
                      f"Fehler in Spielschritt {s.time}")
                lengths[old.area]+=1
                if s.area!=old.area:
                    check(key&E and ((s.area==old.area+1 and s.state==1) or
                          (old.area==8 and s.area==0 and s.state==4)),"Abschnitt übersprungen")
                    remaining+=1
                else:
                    distance=hypot(s.x-old.x,s.y-old.y)
                    check(distance<5.851,"Überhöhte Geschwindigkeit")
                    if distance>4:
                        run+=1
                    elif distance>0:
                        walk+=1
                    elif s.hide:
                        cover+=1
                    else:
                        remaining+=1
            check(s==expected[i],"Abweichung bei Einzelschritten")
    check(s.state==4 and s.time==sum(lengths)==sum(t for t,*_ in controls)-1
          and s.time==run+walk+cover+remaining, "Kein vollständiger Sieg oder falsche Zeit")
    duration(lengths)
    check(run+walk>=8*60*60,"Bewegung allein unter acht Minuten")
    return lengths,run,walk,cover,remaining


def main():
    duration([3200]*9)
    for bad in ([3200]*8,[3200]*8+[3199],[0]+[4000]*8):
        must_fail(duration,bad)
    folder=ROOT/"Build"/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    folder.mkdir()
    print("Schnellweg",folder.name,flush=True)
    with Run() as w,(folder/"fast-input.bin").open("xb") as controls:
        try:
            for section in SECTIONS:
                section(w)
        finally:
            for t,key,x,y,_ in w.trace:
                controls.write(INPUT.pack(t,key,x,y))
    lengths,run,walk,cover,remaining=replay(folder,w.rows)
    with (folder/"fast.txt").open("x",encoding="utf-8",newline="\n") as log:
        def note(*args):
            print(*args)
            print(*args,file=log)
        note("Simulation",hashlib.sha256((ROOT/"Build/lab.exe").read_bytes()).hexdigest())
        note("Eingaben",hashlib.sha256((folder/"fast-input.bin").read_bytes()).hexdigest())
        for n,t in enumerate(lengths):
            note(n,t,round(t/60,3))
        note("Sprint",run,"Gehen",walk,"Verborgen",cover,"Andere",remaining)
        note("Spielzeit",sum(lengths),"Schritte,",round(sum(lengths)/60,3),"s")


if __name__=="__main__":
    main()
