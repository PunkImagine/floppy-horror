"""Build gate and isolated, deterministic in-game capture."""
import datetime
import hashlib
from collections import Counter
import struct
import subprocess
import sys
import wave
import numpy as np

import endurance
import floor
import works
from measure import PROJECT, EXE, LIMIT, measure, must_fail, check

HALL = {"-hall", "-screen", "-pace", "-vsync"}
STORIES = {"-interiors", "-finish", "-journey", "-loss", "-bounds", "-corner", "-dive", "-ambush", "-kiting"}
WINGS = {"-west": (-1776,2522), "-east": (1399,2313), "-north": (631,3847)}
ROUTES = HALL | STORIES | set(WINGS) | {"-test", "-replay", "-marathon", "-ui", "-off", "-ghost", "-interiors"}
SUITE = ["-test", "-off", "-ui", "-hall", "-west", "-east", "-north", "-corner", "-dive", "-bounds",
         "-loss", "-interiors", "-ambush", "-kiting", "-finish", "-ghost", "-journey", "-replay", "-marathon"]


def header(data):
    check(data[:2] == b"BM" and len(data) == 54+960*540*4, "Falsches BMP")
    check(struct.unpack_from("<iiHH", data, 18) == (960, -540, 1, 32), "Falsches Bildformat")

def verify_plan(data,plant=True):
    # A plan has a deliberately limited palette, independent of how dark the
    # room behind it is. Require the actual ink, not stray background shades.
    header(data)
    image=np.frombuffer(data,"<u4",offset=54).reshape(540,960)&0xffffff
    drawing=image[61:480,143:545]
    legend=image[133:315,574:820]
    check((drawing==0x19363b).sum()>75000 and (drawing==0x7b918b).sum()>7000,
          "Plan ohne Fläche oder Wände")
    check((drawing==0xfaeecf).sum()==62 and (legend==0xfaeecf).sum()>1100,
          "Standort, Blickrichtung oder Legende fehlt")
    if plant:
        for tone in (0xffc06e,0xe15c42,0x64d6cd):
            check((drawing==tone).sum()>=90 and (legend==tone).sum()>=90,
                  "Farbmarkierung oder Legende fehlt")


def verify_bmp(data):
    header(data)
    # A red lamp may leave only a handful of blue levels. Ignore the
    # unused alpha byte, and require real spatial variation in one channel.
    for offset in range(54,57):
        pixels = data[offset::4]
        if (len(set(pixels)) > 25 and max(pixels)-min(pixels) >= 30
                and max(Counter(pixels).values()) < len(pixels)*0.98):
            return
    raise ValueError("Leeres oder einfarbiges Bild")


def verify_sound(path, ticks):
    with wave.open(str(path)) as sound:
        check(sound.getnframes() == ticks*800 and sound.getnchannels() == 2, "Tonlänge")
        check(sound.getframerate() == 48000 and sound.getsampwidth() == 2, "PCM-Format")
        for start in range(0, ticks, 60):
            count = min(60, ticks-start)*800
            samples = sound.readframes(count)
            check(len(samples) == count*4 and samples.count(0) != len(samples), "Stille oder kurzer Ton")
            if not start:
                check(len(set(samples[:96000])) > 8, "Kein Spielton")


def verify_path(rows, flag):
    check(rows and rows[0][0] > 0 and all(a[0]<b[0] for a,b in zip(rows,rows[1:])), "Unstetiger Takt")
    check(all(-2330 <= r[2] <= 2330 and -200 <= r[3] <= 4770 for r in rows), "Welt verlassen")
    if flag in WINGS:
        x,y = WINGS[flag]
        check(abs(rows[-1][2]-x)<5 and abs(rows[-1][3]-y)<5, "Ziel im Seitenflügel verfehlt")
    if flag == "-north":
        check(rows[-5][4]-rows[-6][4] == 95 and rows[-5][2:4] == (631,3500)
              and rows[-4][2] > 655 and rows[-1][4] == rows[-5][4],
              "Kessel nicht berührt oder nicht umgangen")
    if flag in HALL:
        x,y,hits = rows[-1][2:5]
        # Nearest point on the corner of the bench. Logs round to centimetres.
        gap = (max(0,351-x)**2 + max(0,y-910)**2)**0.5
        check(hits > 0 and 23 <= gap <= 28 and 920 <= y < 934, "Kollision an der Bank fehlt")
    check(any(r[2:4] != rows[0][2:4] for r in rows), "Keine Bewegung")


def verify_story(rows, game, flag):
    check(len(game) == len(rows) and len(game)>1, "Unvollständige Spielspur")
    check(all(g[7] == g[11] == 0 for g in game), "Wegsuche oder Stimmenlimit")
    if flag not in STORIES:
        return
    states = [r[7] for r in rows]
    check(states[0] == 0 and states[1] == 1, "Titel oder Start fehlt")
    check(states[-1] == 1 and game[-1][0]==0 and game[-1][3]==0 and game[-1][10]==1,
          "Unvollständiger Neustart")
    check(rows[-1][2:4]==(38,-119), "Falsche Startposition nach Neustart")
    if flag == "-corner":
        check(rows[4][2:4] == (293, 180) and states[-2] == 3, "Versteck hinter dem Pfeiler")
        return
    if flag == "-dive":
        check(rows[6][2:4] == (-217, 2739) and game[6][3] == 0 and game[7][3]
              and game[7][4:6] == (219, 2738) and states[-2] == 3, "Erscheinen am Sprungturm")
        return
    if flag == "-bounds":
        check(rows[-2][4]>1000 and states[-2]==3 and game[-1][8:10]==(0,1), "Randroute unvollständig")
        return
    if flag in ("-loss", "-ambush", "-kiting"):
        check(states[-2]==3 and game[-1][8:10]==(0,1), "Niederlage fehlt")
        return
    check(any(g[3]==2 and g[6]<650 for g in game), "Verfolgung fehlt")
    check(states[-2]==4 and game[-1][8:10]==(1,0) and game[-2][0]==7,
          "Kein gültiger Sieg")
    expected = {"-journey":[0,2,6,7],"-interiors":[0,4,6,7]}.get(flag,[0,1,3,7])
    check(list(dict.fromkeys(g[0] for g in game)) == expected, "Falsche Ventilfolge")
    check(sum(g[1]==72 for g in game)==3, "Drehen der Handräder fehlt")
    if flag=="-journey":
        check(any(g[0]==6 and g[2]==3 and r[7]==1 and r[1]&16 for g,r in zip(game,rows)),
              "Vorzeitiger Ausgang nicht geprüft")
        check(rows[-3][0]-rows[1][0]>=120*60, "Zu kurzer Erkundungslauf")


def check_cover(rows, events, flag):
    if flag == "-kiting":
        check(all(r[1]==33 for r in rows[2:-1]) and not rows[-2][4]
              and max(e[12] for e in events) == 322 and events[-2][15]==2,
              "Sprintprobe mit anderer Eingabe, Wandkontakt oder falscher Ursache")
        return
    entry = next((i for i,e in enumerate(events) if e[3]),None)
    seen = flag=="-ambush"
    check(entry and events[entry][3:5] == (3,seen) and events[entry-1][2]==seen
          and events[entry-1][11]==seen, "Sicht beim Einstieg")
    if seen:
        check(events[-2][15]==1, "Beobachteter Einstieg blieb ohne Folgen")
    else:
        check({e[3] for e in events} == {0,3,6} and not any(e[4] for e in events)
              and sum(e[14] for e in events)>800, "Verstecke oder Schleichen fehlen")


def spooks(events,zones=None):
    attacks = [(i,e[7]) for i,e in enumerate(events) if e[8]==42]
    check(sorted(kind for i,kind in attacks[:3])==[1,2,3], "Drei verschiedene Erscheinungen fehlen")
    if zones:
        check([zones[i][0] for i,kind in attacks]==[0,0,0,1,6,8]
              and attacks[3][1]==2 and attacks[4][1] in (1,2) and attacks[5][1] in (2,3),
              "Erscheinung im neuen Abschnitt fehlt")
    for i,kind in attacks:
        check(i+42<=len(events) and all((r[7],r[8])==(kind,42-j) for j,r in enumerate(events[i:i+42])),
              "Fehlerhafter Verlauf einer Erscheinung")
    return attacks


def variation(a,b):
    def samples(work):
        events = list(struct.iter_unpack("<16I",(work/"events.bin").read_bytes()))
        motion = list(endurance.POSE.iter_unpack((work/"motion.bin").read_bytes()))
        return ([r[1:] for r in motion if r[1]],
                [(kind,*(round(x) for x in motion[i][4:6])) for i,kind in spooks(events,list(endurance.ZONE.iter_unpack((work/"zones.bin").read_bytes())))])
    poses, start = samples(a)
    other, again = samples(b)
    check(poses==other and set(start[:3]).isdisjoint(again[:3]) and start[-1][1:]!=again[-1][1:],
          "Geänderter Weg oder dieselben Schreckmomente")
    print("Gleicher Weg, veränderte Erscheinungen",start,again)


def verify_run(work, flag):
    continuous = flag in HALL or flag in ("-test", "-off", "-replay")
    if flag == "-replay":
        flag = "-journey"
    if flag == "-ghost":
        flag = "-finish"
    us, n, init, faces, polys, hits, moves, w, h, device, stopped = struct.unpack(
        "<11I", (work/"stats.bin").read_bytes())
    print(f"{w}x{h} {'sichtbar' if flag in ('-screen','-pace') else 'DIB'}, {device} Audiopuffer")
    check(not stopped, "Eingabe beim sichtbaren Lauf")
    check(w*h>0 and faces>=polys>0 and us>0 and n>0, "Ungültige Laufmessung")
    names = ["stand","walk","close"]
    if flag=="-ui":
        names += ["title","focus","help","quit"]
    if flag=="-interiors":
        names += [f"cover{i}" for i in range(1,12)]
        names += [f"{area}-{i}" for area in ("relay","machine","file") for i in (1,3)]
        names += "listen cage file-hide title won reset".split()
    if flag in WINGS:
        names += ["door","room","near","far"]
    if flag in HALL:
        names += ["basin","tower","bay"]
    if flag in {"-finish","-journey"}:
        names += "office desk office-map red wash tray negative mail issue token claw service".split()
        names += "relay-map relay chart-room chart switchboard trap bridge west-bell wind east-bell".split()
        names += "listen north-bell listener operator bath-hatch".split()
        names += "ward ward-map patient exposure stand-a patient-a reflection mirror east patient-c annexe ward-close".split()
        names += "engine engine-map circuit fuse carrier motor charge cage corridor boiler west-locker white pump shaft".split()
        names += "reservoir water-map tide-board tide breaker fresh grip inlet0 wash0 ford0 inlet1 wash1 ford1 inlet2 wash2 ford2 inlet3 wash3 ford3".split()
        names += "rescue rescue-map sling-notice tow curtain rope shelf drum tied lane cast flight pull hauled swimmer bracelet empty-ring".split()
        names += "records records-map notice-case ledger press placed red-mat lure advance imprint footprint file-hide tray-east evidence corridor-west".split()
        names += "cash-hall till-map last-guest punch dial-face dial clock divide final-grip queue viewer cut watch developed checkpoint coin".split()
        names += ["visitor","hand","throat"]
        names += ["title","exit","won","reset"]+[f"{s}-{v}" for v in "abc" for s in ("valve","spin","open")]
    if flag=="-loss":
        names += ["title","plan","chase","caught","lost","reset"]
    if flag in ("-finish","-ambush"):
        names += ["sight","slit"]
    if flag in ("-ambush","-kiting"):
        names += ["title","lost","reset"]
    if flag in ("-loss", "-bounds", "-corner", "-dive", "-ambush", "-kiting"):
        names += ["grab", "sink"]
    if flag=="-bounds":
        names += ["title","near","door","basin","lost","reset"]
    if flag=="-corner":
        names += ["title","near","lost","reset"]
    if flag=="-dive":
        names += ["title","room","chase","lost","reset"]
    if flag=="-journey":
        names += ["locked","pressure","poster","plan","door","basin","tower"]
    captures = [(work / (name+".bmp")).read_bytes() for name in names]
    for name,cap in zip(names,captures):
        if name.endswith("-map") or name=="plan":
            verify_plan(cap,name!="plan")
        else:
            verify_bmp(cap)
    if flag=="-finish":
        verify_plan((work/"room.bmp").read_bytes(),False)
        must_fail(verify_plan,(work/"sling-notice.bmp").read_bytes())
    must_fail(verify_bmp, captures[0][:54]+bytes(len(captures[0])-54))
    check(len(set(captures)) == len(captures), "Identische Aufnahme")
    path = list(struct.iter_unpack("<8i",(work/"path.bin").read_bytes()))
    print(f"{len(path)} Abschnitte, Zielposition {path[-1][2:4]}")
    verify_path(path, flag)
    events = list(struct.iter_unpack("<16I", (work/"events.bin").read_bytes()))
    check(len(events)==path[-1][0], "Unvollständige Ereignisfolge")
    if flag in ("-finish","-ambush","-kiting"):
        zone = list(endurance.ZONE.iter_unpack((work/"zones.bin").read_bytes()))
        check_cover(path,[e for i,e in enumerate(events) if not zone[i][0]],flag)
        must_fail(lambda bad: check_cover(path,bad,flag),[events[0]]*len(events))
    if flag in ("-finish","-journey"):
        works.inspect(work,flag=="-journey")
        spooks(events,list(endurance.ZONE.iter_unpack((work/"zones.bin").read_bytes())))
        must_fail(spooks,[events[0]]*len(events))
    if flag in ("-test","-off"):
        check(all(e[2] == (flag == "-test") for e in events), "Lampenumschaltung")
    if flag=="-interiors":
        zones=list(endurance.ZONE.iter_unpack((work/"zones.bin").read_bytes()))
        keys = [m[2] for m in endurance.POSE.iter_unpack((work/"motion.bin").read_bytes())]
        def all_doors(log,buttons=keys):
            visited = set()
            expected = {(0,k) for k in range(1,12)} | {(n,k) for n in (2,4,7) for k in (1,2,3)}
            prev = hold = last = 0
            for e,z,k in zip(log,zones,buttons,strict=True):
                door = e[3]
                if prev!=door:
                    check((k & ~last & 4096) and (not prev or not door),"Wechsel ohne Q")
                    if prev:
                        check(hold>=52 and e[5]==prev,"Ausstieg an der falschen Tür")
                        visited.add((z[0],prev))
                hold = hold+1 if door else 0
                check(e[6]==hold and not e[4] and (not door or (e[5]==door and not e[2])),
                      "Unstimmige Versteckzeit, Tür, Lampe oder Sichtkontakt")
                prev,last=door,k
            check(visited==expected and not prev and path[-1][7]==1 and not path[-1][4],
                  "Fehlendes Versteck, Wandkontakt oder Neustart")
        all_doors(events)
        release = next(i for i in range(1,len(events)) if events[i-1][3] and not events[i][3])
        must_fail(lambda bad:all_doors(events,bad),keys[:release]+[0]+keys[release+1:])
        for area in (0,2,4,7):
            must_fail(all_doors,[e[:3]+(0,)+e[4:] if e[3]==1 and z[0]==area else e
                                 for e,z in zip(events,zones,strict=True)])
        works.inspect(work)
        print("20 Verstecke samt Ausstieg, neun Bereiche und Schlussmenü in einem Durchgang")
    if flag == "-ui":
        def verify_menu(samples):
            picks = [samples[r[0]-1][:2] for r in path]
            check(picks[:12] == [(0,0),(1,0),(1,0),(1,1),(1,1),(0,0),
                                  (0,0),(2,0),(2,0),(0,0),(0,0),(0,0)]
                  and path[10][7] == 0 and path[11][7] == 1, "Menüauswahl")
        verify_menu(events)
        must_fail(verify_menu, [events[0]]*len(events))
    if flag in HALL:
        inside = path[:-1] + [(path[-1][0],8,410,905,28,90,4,0)]
        must_fail(lambda bad: verify_path(bad,flag),inside)
    must_fail(lambda bad: verify_path(bad,flag),path+path[:1])
    verify_sound(work/"sound.wav",path[-1][0])
    must_fail(lambda ticks: verify_sound(work/"sound.wav",ticks),path[-1][0]+1)
    game = list(struct.iter_unpack("<12i",(work/"game.bin").read_bytes()))
    verify_story(path,game,flag)
    must_fail(lambda bad: verify_story(path,bad,flag),game[:-1])
    if flag in STORIES:
        must_fail(lambda bad: verify_story(bad,game,flag),path[:-2]+[path[-1]]*2)
    endurance.audit(work, flag, path, game)
    if flag in ("-test", "-corner", "-marathon"):
        floor.inspect(work)
    if flag=="-test":
        works.light_maps(work)
    rate,*times = struct.unpack(f"<{n+1}I",(work/"timing.bin").read_bytes())
    check(0 < sum(times) <= us and min(times)>0, "Ungültige Bildzeiten")
    if continuous:
        ordered = sorted(times)
        print(f"Hz {rate} / Median {ordered[n//2]} / P95 {ordered[n*95//100]} / P99 {ordered[n*99//100]} / Maximum {max(times)} µs")
        check(n==path[-1][0], "Ausgelassene Bilder")
        check(n*1000000 >= 60*us, "Unter 60 Bildern/s")
        print(f"{n} Bilder in {us} µs, {n*1e6/us:.1f} fps")
    else:
        print(f"{n} ausgewählte Bilder aus {path[-1][0]} Schritten, keine Bildratenmessung")
    print(f"Start {init} µs, {faces} Flächen, {polys} projiziert, {hits} Kontakte, {moves} Bewegungsschritte")


def compare_routes(a, b):
    def results(work):
        names = {p.name for p in work.glob("*.bmp")}
        names.update(["sound.wav", "game.bin", "path.bin", "motion.bin", "totals.bin", "events.bin", "zones.bin", "floors.bin", "visible.bin"])
        return {name: hashlib.sha256((work/name).read_bytes()).digest() for name in names}

    def identical(other):
        different = sorted(set(reference) ^ set(other) |
                           {k for k in reference.keys() & other.keys() if reference[k] != other[k]})
        check(not different, f"Abweichung bei unterschiedlicher Bildfolge: {different}")

    reference = results(a)
    identical(results(b))
    must_fail(identical, dict(reference, **{"stand.bmp": bytes(32)}))
    print(f"{len(reference)-9} Bilder, Ton und acht Spielprotokolle bytegleich")


def main():
    endurance.self_test()
    floor.self_test()
    works.self_test()
    raw, parts = measure()
    print("Linkbereiche in Bytes", " ".join(f"{k}={n}" for k,n in parts.items()))
    print(f"PE32  {len(raw):,} / {LIMIT:,} B  {hashlib.sha256(raw).hexdigest()[:16]}",flush=True)
    flags = sys.argv[1:] or ["-test"]
    if flags == ["--all"]:
        flags = SUITE
    check(set(flags) <= ROUTES,"Unbekannter Schalter")
    runs = {}
    for flag in flags:
        tag = datetime.datetime.now().strftime("%Y%m%d-%H%M%S-%f")
        work = PROJECT / "Build" / tag
        work.mkdir()
        (work/"run.txt").write_bytes(f"{flag}\n{hashlib.sha256(raw).hexdigest()}\n".encode("ascii"))
        print(flag, work.name,flush=True)
        result = subprocess.run([EXE, flag], cwd=work)
        check(result.returncode != 14, "Statische Geometrie beim Zeichnen verändert")
        check(result.returncode == 0, f"Abbruch {result.returncode:#x}")
        verify_run(work, flag)
        runs[flag] = work
    if "-replay" in runs and "-journey" in runs:
        compare_routes(runs["-journey"], runs["-replay"])
    if "-ghost" in runs and "-finish" in runs:
        variation(runs["-finish"],runs["-ghost"])
        must_fail(lambda bad:variation(runs["-finish"],bad),runs["-finish"])
    check(raw == EXE.read_bytes(), "Programm während der Prüfung verändert")


if __name__ == "__main__":
    main()
