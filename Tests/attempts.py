"""Paired attempts against the assembly game. Only keys, mouse deltas and time."""
from datetime import datetime
import hashlib
from math import pi, sin, cos, atan2, hypot
from lab import Walk, ROOT, E, F, ENTER, R, Q, controls
from measure import check, must_fail
from mesh import inventory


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
            if mode=="caught":
                age=w.s.time
                w.step(1,ENTER)
                check((w.s.area,w.s.state,w.s.time,w.s.hunt,w.s.mask,w.s.jobs,w.s.lamp)==(3,1,age,0,7,0,1),
                      "Etappenstart fehlerhaft")
                note("retry",w.s)
                w.line(0,674)
                w.step(1,E)
                w.step(620)
                check(w.s.state==3,"Wiederholte Niederlage fehlt")
                w.step(1,R)
                note("restart",w.s)
                check((w.s.area,w.s.state,w.s.mask,w.s.time)==(0,1,0,0),"Neustart blieb in Station")
    photo(result)
    print("Belichtungen, Gegenproben und Niederlage",result)


def machine(note):
    with Walk(False) as w:
        until(w,"circuitName")
        w.follow([(-1228,616),(-1228,2254),(0,2254)])
        note("grille",w.s)
        check(-110<w.s.x<=-104 and w.s.bumps and w.s.state==1,"Gitter ohne Strom offen")
    with Walk(False) as w:
        until(w,"takeFuseName")
        w.step(1)
        w.step(1,E)
        note("return red",w.s)
        check(w.s.jobs==1 and w.s.hunt,"Zurücklegen oder Wache fehlt")
    with Walk(False) as w:
        until(w,"winderName")
        w.follow([(530,2230),(473,2450)])
        w.step(130)
        note("chase",w.s)
        check(w.s.state==3,"Spind ohne Pfiff erreicht")
    with Walk(False) as w:
        until(w,"takeFuseName")
        w.step(1,F)
        w.follow([(-1234,1720),(-1234,3000),(-1443,3000),(-1443,3510),(-1640,4150)])
        w.step(1,0,w.face(0))
        note("second rack",w.s)
        check(w.s.station==3 and w.s.state==1,"Weißes Fach verfehlt")
        w.step(1,E)
        check(w.s.jobs==3,"Zwei Sicherungen getragen")
        note("one hand",w.s)
    print("Gitter, Tragegrenze, Rückgabe und Fluchtversuch geprüft")


def cover_trial(w,area,delay,key):
    # Reuse the escape up to the open locker. The only changed key is F.
    for action in controls("finishRoute"):
        if w.s.area==area and action[1]==Q and not w.s.hide:
            break
        w.step(*action)
    start=w.s
    check((start.area,start.door,start.lamp,start.state)==(area,2,0,1),"Versteck verfehlt")
    sound=w.step(1,key)
    outside=w.step(delay-1)
    inside=w.step(1,Q)
    result=w.step(440)
    check(not (outside.stun or inside.lamp or result.bumps or result.faults)
          and inside.hide==start.door and (result.x,result.y)==(start.x,start.y),
          "Unzulässige Bewegung oder Schutz am Spind")
    if result.state==1:
        s=w.step(1,Q)
        check(s.state==1 and not s.hide and (s.x,s.y)==(start.x,start.y),"Kein sicherer Ausstieg")
    return start,sound,outside,inside,result


def outcomes(pair):
    check(pair==[(0,0,0,1,2),(1,1,1,3,0)],"Licht, Sichtkontakt oder Zugriff am Versteck fehlt")


def lockers(note):
    outcomes([(0,0,0,1,2),(1,1,1,3,0)])
    must_fail(outcomes,[(0,0,0,1,2),(1,1,0,1,2)])
    for area,delay in ((2,109),(4,84),(7,12)):
        pair=[]
        for key in (0,F):
            with Walk(False) as w:
                result=cover_trial(w,area,delay,key)
                note("locker",area,delay,key,*result)
                start,sound,outside,inside,end=result
                if not key:
                    origin=start
                check(start==origin,"Verschiedene Ausgangspunkte")
                if area==2:
                    check(sound.heard==bool(key) and not sound.seen,"Sucher hört den Schalter nicht")
                pair.append((outside.lamp,outside.seen,inside.witnessed,end.state,end.hide))
        outcomes(pair)
    print("Gleicher Spind und Zeitpunkt mit und ohne Lampe in Rufanlage, Maschinenhaus und Archiv")


def water(note):
    for delay,expect in [(0,1),(110,1),(225,3)]:
        with Walk(False) as w:
            until(w,"freshName")
            w.step(delay)
            w.step(142,33)
            w.step(97)
            note("water",delay,w.s)
            check(w.s.state==expect and not w.s.bumps,"Falsches Schwallfenster")
            if expect==3:
                w.step(1,ENTER)
                check((w.s.area,w.s.state,w.s.y,w.s.jobs)==(5,1,160,0),"Kein neuer Einstieg am Steg")
            else:
                check(w.s.jobs==3 and w.s.y>1297,"Steg fehlt nach Niedrigwasser")
    print("Erster und letzter blauer Start gelingen, bei Rot ertrunken")


def rope(note):
    for action in ("turn","strafe","lift"):
        with Walk(False) as w:
            until(w,"castName")
            w.step(18,2)
            check(w.s.jobs==15,"Kein Zug an der Leine")
            if action=="turn":
                w.step(1,0,w.face(1.71))
            elif action=="strafe":
                w.step(65,8)
            else:
                w.step(1,0,0,622)
            note(action,w.s)
            check(w.s.jobs==7,"Leine blieb ohne Blickkontakt gespannt")
            if action=="turn":
                w.step(1,0,w.face(0))
                w.step(1,E)
                w.step(276,2)
                note("retake",w.s)
                check(w.s.jobs==31,"Kein zweiter Wurf möglich")
    print("Blick abwenden, hochsehen, seitlicher Ausstieg und neuer Wurf geprüft")


def files(note):
    with Walk(False) as w:
        until(w,"redMatName")
        w.step(1,F)
        w.step(150)
        w.line(0,2310)
        w.step(17)
        note("player on mat",w.s)
        check(w.s.jobs==3 and abs(w.s.x)<30 and 2200<w.s.y<2400,"Eigener Abdruck reichte aus")
    with Walk(False) as w:
        until(w,"redMatName")
        w.step(1,F)
        w.step(455)
        note("no call",w.s)
        check(w.s.jobs==3 and not w.s.stun and w.s.gy>3100,"Abdruck ohne Lockruf")
    with Walk(False) as w:
        until(w,"imprintName")
        check(w.s.jobs==7 and w.s.stun==224,"Abdruck fehlt")
        w.step(690)
        note("caught on platform",w.s)
        check(w.s.state==3,"Wache blieb auf der Platte hängen")
        w.step(1,ENTER)
        note("retry file",w.s)
        check(w.s.state==1 and w.s.area==7 and not w.s.hunt and not w.s.jobs,"Keine neue Akte")
    with Walk(False) as w:
        until(w,"evidenceName")
        w.step(1,F)
        w.follow([(1170,2860),(1150,3726),(638,3750)])
        w.step(87)
        note("light after stamp",w.s)
        check(w.s.state==3,"Wache hat die Lampe im Gang übersehen")
    print("Presse, stilles Warten, Zugriff, Wiederholung und Flucht mit Lampe geprüft")


def minute(w,m,radius=82):
    a=m*pi/30
    dx=radius*sin(a)-w.s.x
    dy=2088-w.s.y
    pitch=atan2(10+radius*cos(a),hypot(dx,dy))
    return w.step(1,0,w.face(atan2(dx,dy)),round((pitch-w.s.pitch)/.00235))


def till(note):
    with Walk(False) as w:
        until(w,"punchName")
        s=minute(w,17)
        check((s.jobs,s.minute,s.aimed)==(1,15,0),"Fernbedienung der Uhr")
    with Walk(False) as w:
        until(w,"dialFaceName")
        w.step(18)
        for radius in (12,140):
            s=minute(w,17,radius)
            check(s.station==1 and not s.aimed,"Uhr jenseits des Zifferblatts")
            check(w.step(1,E).jobs==1,"Uhr ohne Treffer gestellt")
        for m in range(60):
            s=minute(w,m)
            note("minute",m,s.minute,s.aimed,s.station)
            check(s.aimed and s.minute==m and s.station==1,"Minutenzeiger außerhalb der Markierung")
        m=minute(w,15)
        s=w.step(1,E)
        note("forged time",s)
        check(s.jobs==1 and s.mistakes==m.mistakes+1,"Falscher Eintrag öffnet das Drehkreuz")
        minute(w,17)
        s=w.step(1,E)
        note("last call",s)
        check(s.jobs==3 and s.minute==17,"Letzter Ruf abgewiesen")
    for direction in (1,-1):
        with Walk(False) as w:
            turn=0
            for t,keys,dx,dy,name in controls("finishRoute"):
                if name=="escapeName":
                    s=w.step(1,keys)
                    note("ending",direction,s)
                    check(s.state==4 and s.ending==(direction<0),"Ausgänge vertauscht")
                    break
                w.step(t,keys,dx*direction if turn==2 else dx,dy)
                if name=="clockName":
                    turn=1
                elif turn==1:
                    turn=2
            else:
                raise ValueError("Ausgang fehlt")
    print("Zifferblatt, 60 Minuten, Fehlversuch um 03:15, Korrektur und beide Drehkreuze geprüft")


def portrait(note):
    def edit(w,sequence):
        for letter in sequence:
            w.step(12,E|{"w":1,"s":2,"a":4,"d":8}[letter],-187,178)
            w.step(3,E)
    with Walk(False) as w:
        until(w,"cutName")
        old=w.s
        edit(w,"adwwdsss")
        s=w.step(1)
        check(s.page==0 and s.jobs==3 and (s.x,s.y,s.yaw,s.pitch)==(old.x,old.y,old.yaw,old.pitch),
              "Tastendruck oder Maus bewegt den Betrachter")
        w.step(1,E)
        edit(w,"dwwwds")
        note("one missing",w.s)
        check(w.s.page==9 and w.s.jobs==3,"Wachbild zu früh gelöst")
        edit(w,"s")
        note("corrected",w.s)
        check(w.s.jobs==7 and w.s.page==9,"Fortsetzen am Wachbild gescheitert")
        edit(w,"wasd")
        check(w.s.jobs==7,"Wachbild nach der Lösung verrutscht")
    with Walk(False) as w:
        until(w,"cutName")
        w.step(1)
        w.follow([(-1580,3142),(-1620,4160)])
        w.step(1,0,w.face(0))
        s=w.step(1,E)
        note("gate without portrait",s)
        check(s.station==2 and s.state==1 and s.jobs==3 and not s.bumps,
              "Schranke ohne Wachbild passiert")
    print("Streifen, unterbrochene Betrachtung, letzter Rastpunkt und gesperrte Schranke geprüft")


def main():
    photo((3,1,1,1,7,3,3))
    must_fail(photo,(3,1,1,1,7,7,3))
    folder=ROOT/"Build"/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    folder.mkdir()
    print("Versuchsreihe",folder.name)
    inventory(folder)
    with (folder/"attempts.txt").open("x",encoding="utf-8",newline="\n") as log:
        def note(*args):
            print(*args,file=log,flush=True)
        note(hashlib.sha256((ROOT/"Build/lab.exe").read_bytes()).hexdigest())
        ward(note)
        machine(note)
        lockers(note)
        water(note)
        rope(note)
        files(note)
        till(note)
        portrait(note)


if __name__=="__main__":
    main()
