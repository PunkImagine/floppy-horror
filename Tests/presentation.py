"""Recheck a complete foreground session offline and export one row per second.

No keyboard or window operations. The frame records come from the normal game's
read-only journal, after each successful StretchDIBits and GdiFlush.
"""
from bisect import bisect_right
from datetime import datetime
import csv
import hashlib
import re
import subprocess
import sys

from live import Frame, ROW, fps, rolling_min, smooth
from measure import check, must_fail, PROJECT, EXE


def timeline(frames,hz):
    times=[f.stamp for f in frames]
    check(hz>0 and times[-1]-times[0]>=hz,"Keine volle Sekunde")
    check(all(f.active and f.full and f.width==frames[0].width and f.height==frames[0].height
              for f in frames),"Unterbrochene Vollbildausgabe")
    check(all(a<b for a,b in zip(times,times[1:])),"Zeitfolge springt")
    check(frames[-1].serial==frames[0].serial+len(frames)-1 and
          all(f.serial==frames[0].serial+i for i,f in enumerate(frames)),"Lücke in der Bildfolge")
    # Use interval (start, end]. The initial presentation anchors the clock.
    rows=[]
    at=1
    for i in range((times[-1]-times[0])//hz):
        stop=bisect_right(times,times[0]+(i+1)*hz)
        n=stop-at
        check(n>0,"Leere Sekunde")
        span=frames[at:stop]
        def describe(field):
            return "/".join(str(v) for v in dict.fromkeys(getattr(f,field) for f in span))
        dt=sorted((times[j]-times[j-1])*1000/hz for j in range(at,stop))
        rows.append((i+1,frames[at].serial,frames[stop-1].serial,describe("area"),
                     describe("state"),n,dt[n//2],dt[(95*n-1)//100],dt[-1]))
        at=stop
    least=min(bisect_right(times,t+hz)-i-1 for i,t in enumerate(times) if t+hz<=times[-1])
    counts,stats=fps(frames,hz)
    check(counts==[r[5] for r in rows] and least==rolling_min(frames,hz),
          "Widerspruch zwischen Sekundenzählern")
    smooth(counts,stats,least)
    return rows,least,stats


def controls(lines,frames,alternate):
    # Input events and presentation serials come from independent logs.
    calls=[(*map(int,line.split()[:4]),line.split()[4]) for line in lines]
    check(calls and all(0<=c[1]<=len(frames) for c in calls)
          and all(a[0]<b[0] and a[1]<=b[1] for a,b in zip(calls,calls[1:])),
          "Ungültige Eingabereihenfolge")
    keys={k for *_,pressed in calls for k in pressed.split("+")}
    required=set("w a s d up left down right enter f11 tab click e f q shift ctrl space r".split())
    check(required<=keys and any(c[2] for c in calls) and any(c[3] for c in calls),
          "Unvollständige Tastatur- oder Mauseingabe")
    check(calls[-1][1]==len(frames) and calls[-1][-1]==("enter" if alternate else "esc"),
          "Beenden fehlt")
    check(any(f.sprint for f in frames) and any(f.quiet for f in frames)
          and any(f.stun for f in frames) and any(f.keys & 2048 for f in frames),
          "Sprint, Schleichen, Pfiff oder Lampenwechsel fehlen im Spiel")
    check({f.full for f in frames if not f.state}=={0,1},"Fensterwechsel fehlt")
    check({f.choice for f in frames if not f.state}=={0,1,2},"Titelmenü unvollständig")
    return len(calls)


def rebase(frames,hz):
    # The window clock begins just before the first presentation. Compare
    # adjacent seconds on both sides of the reset with the global 60 Hz tick.
    begin=frames[0].stamp
    check(frames[-1].stamp-begin>=1002*hz,"Wechsel der Zeitbasis nicht erreicht")
    left=next(f for f in frames if f.stamp>=begin+998*hz)
    right=next(f for f in frames if f.stamp>=begin+1002*hz)
    ticks=right.tick-left.tick
    seconds=(right.stamp-left.stamp)/hz
    check(abs(ticks-60*seconds)<2,"Zeitsprung am Wechsel der Zeitbasis")
    return ticks,seconds


def campaign(frames,last,alternate):
    route=[f for f in frames if f.state==1]
    check(list(dict.fromkeys(f.area for f in route))==list(range(last+1)),
          "Es fehlt ein Bereich")
    check({f.area for f in route if f.keys & 256}==set(range(last+1)),"Plan ausgelassen")
    check({f.page for f in route if f.page}==set(range(1,10) if last==8 else (1,)),
          "Nicht alle Abzüge gelesen")
    expected={(0,3),(0,6)}
    if last==8:
        expected.update([(2,2),(4,2),(7,2)])
    check({(f.area,f.hide) for f in route if f.hide}==expected,"Versteck ausgelassen")
    check(all(not f.hide or not (f.lamp or f.witnessed) for f in route),"Versteck verraten")
    wins=[f for f in frames if f.state==4]
    check(wins and wins[0].mask==7 and wins[0].art==wins[0].sound==(511 if last==8 else 1),
          "Inhalt oder Schlussmenü fehlt")
    check({f.choice for f in wins}=={0,1},"Schlussmenü nicht bedient")
    if last==8:
        before=next(a for a,b in zip(frames,frames[1:]) if b.state==4)
        check(before.area==8 and before.jobs==7 and (before.x<0)==alternate,
              "Falsches Drehkreuz oder unvollständiges Wachbild")
    if alternate:
        check(any(a.state==3 and a.area==3 and b.state==1 and b.keys & 128 and b.lamp
                  and b.time<3 and not (b.area or b.mask or b.art or b.sound or b.mistakes)
                  for a,b in zip(frames,frames[1:])),"Kein vollständiger Neustart aus dem Bewegungsbad")
        check(any(a.state==3 and b.state==1 and a.area==b.area==3 and a.time<=b.time and b.keys & 64
                  and b.mask==7 and not b.jobs for a,b in zip(frames,frames[1:])),
              "Neustart am Abschnitt fehlt")
    else:
        check(any(a.state==4 and b.state==1 and not b.area and not b.mask and b.time<3
                  for a,b in zip(frames,frames[1:])),"Keine Rückkehr ins Spiel")
        check(any(a.state==3 and b.state==1 and b.time<3 and not b.mask
                  for a,b in zip(frames,frames[1:])),"Neustart nach Niederlage fehlt")
    check(not any(f.overflow or f.dropped for f in frames),"Audiofehler")
    return wins[0]


def self_test():
    sample=Frame(*ROW.unpack(bytes(ROW.size)))
    def series(delta):
        return [sample._replace(stamp=i*delta,full=1,active=1,serial=i+1) for i in range(201)]
    boundary=[sample._replace(stamp=i*1000,tick=i*60) for i in (0,998,1002)]
    check(rebase(boundary,1000)==(240,4),"Zeitprobe am Wechsel fehlgeschlagen")
    must_fail(lambda data:rebase(data,1000),boundary[:-1])
    must_fail(lambda data:rebase(data,1000),boundary[:-1]+[boundary[-1]._replace(tick=60115)])
    good=series(10)
    rows,least,stats=timeline(good,1000)
    check(rows==[(1,2,101,"0","0",100,10,10,10),(2,102,201,"0","0",100,10,10,10)]
          and least==100 and stats==(10,10,10),"Fehler am exakten Sekundenrand")
    for bad in (series(20),good[:14]+good[15:],
                good[:12]+[good[12]._replace(active=0)]+good[13:]):
        must_fail(lambda data:timeline(data,1000),bad)
    # Both aligned seconds meet the limit but the interval after the burst fails.
    bursts=[f._replace(stamp=10*i if i<=100 else 1500+5*(i-100)) for i,f in enumerate(good)]
    check(fps(bursts,1000)[0]==[100,100] and rolling_min(bursts,1000)==50,"Ungültige Gegenprobe")
    must_fail(lambda data:timeline(data,1000),bursts)


def export(tag,mode):
    root=PROJECT/"Build"
    work=(root/tag).resolve()
    check(work.parent==root and mode in ("full","alternate","E2"),"Unbekannter Messlauf")
    text=(work/"live.txt").read_text(encoding="utf-8")
    data=(work/"presents.bin").read_bytes()
    exe=EXE.read_bytes() if mode!="E2" else subprocess.check_output(
        ["git","show","baca422:Release/FloppyHorror.exe"],cwd=PROJECT)
    check(text.splitlines()[0]=="Spiel ohne Schalter "+hashlib.sha256(exe).hexdigest(),
          "Falscher Programmstand")
    frames=[Frame(*f) for f in ROW.iter_unpack(data)]
    check(text.splitlines()[-1]==f"Rückgabe 0 Bilder {len(frames)}" and "Abbruch" not in text,
          "Abgebrochener Lauf")
    check(frames[0].state==0 and any(f.help for f in frames),"Titel oder Steuerung fehlt")
    hz=int(re.search(r"Hz des Zählers (\d+)",text)[1])
    lines=(work/"inputs.txt").read_text(encoding="ascii").splitlines()
    count=controls(lines,frames,mode=="alternate")
    must_fail(lambda data:controls(data,frames,mode=="alternate"),
              [line for line in lines if "click" not in line])
    print("Eingabepakete",count)
    if mode=="alternate":
        ticks,seconds=rebase(frames,hz)
        print("Zeitbasis bei 1.000 s",ticks,"Takte in",round(seconds,5),"Sekunden")
    first=next(i for i,f in enumerate(frames) if f.state==1)
    start,stop=map(int,re.search(r"Vollbild (\d+) (\d+) \d+ Sekunden",text).groups())
    check((start,stop)==(first+1,len(frames)),"Abweichende Messgrenzen")
    play=frames[first:]
    last=1 if mode=="E2" else 8
    win=campaign(play,last,mode=="alternate")
    must_fail(lambda path:campaign(path,last,mode=="alternate"),[f for f in play if f.area!=1])
    rows,least,stats=timeline(play,hz)
    out=root/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    out.mkdir()
    with (out/"seconds.csv").open("x",encoding="utf-8",newline="") as file:
        writer=csv.writer(file,lineterminator="\n")
        writer.writerow("Sekunde Erstes_Bild Letztes_Bild Bereich Zustand Bilder Median_ms P95_ms Maximum_ms".split())
        for row in rows:
            writer.writerow([*row[:6],*(f"{v:.4f}" for v in row[6:])])
    print("Messreihe",out.name,"für",tag,"erste Wahl nach",win.time,"Takten")
    print("Sekunden",len(rows),"Bilder",len(play),"Minimum",min(r[5] for r in rows),
          "gleitend",least,"Median/P95/Max",*(round(x,4) for x in stats))
    print("Zusammenhängende Folge",start,stop,"Dauer",round((play[-1].stamp-play[0].stamp)/hz,4),
          "Kontakte",max(f.bumps for f in play),"Höchste Bildzeit in Bereich",
          max(zip(play,play[1:]),key=lambda pair:pair[1].stamp-pair[0].stamp)[1].area)


if __name__=="__main__":
    self_test()
    export(*sys.argv[1:])
