"""Build gate and isolated, deterministic in-game capture."""
import datetime
import hashlib
from collections import Counter
import struct
import subprocess
import sys
import wave

from measure import PROJECT, EXE, LIMIT, measure, must_fail, check

ROUTES = {"-test", "-hall", "-screen", "-east", "-west", "-north", "-loss"}
WINGS = {"-west": (-1776,2522), "-east": (1399,2313), "-north": (631,3847)}


def verify_bmp(data):
    check(data[:2] == b"BM" and len(data) == 54+960*540*4, "Falsches BMP")
    check(struct.unpack_from("<iiHH", data, 18) == (960, -540, 1, 32), "Falsches Bildformat")
    pixels = data[54::4]
    check(len(set(pixels)) > 25 and max(pixels)-min(pixels) >= 30, "Leeres Bild")
    check(max(Counter(pixels).values()) < len(pixels)*0.98, "Einfarbiges Bild")


def verify_sound(path, ticks):
    with wave.open(str(path)) as sound:
        check(sound.getnframes() == ticks*800 and sound.getnchannels() == 2, "Tonlänge")
        check(sound.getframerate() == 48000 and sound.getsampwidth() == 2, "PCM-Format")
        samples = sound.readframes(sound.getnframes())
        check(len(samples) == ticks*3200 and len(set(samples[:96000])) > 8, "Stille oder kurzer Ton")


def verify_path(rows, flag):
    check(rows and rows[0][0] > 0 and all(a[0]<b[0] for a,b in zip(rows,rows[1:])), "Unstetiger Takt")
    check(all(-2330 <= r[2] <= 2330 and -200 <= r[3] <= 4770 for r in rows), "Welt verlassen")
    if flag in WINGS:
        x,y = WINGS[flag]
        check(abs(rows[-1][2]-x)<5 and abs(rows[-1][3]-y)<5, "Ziel im Seitenflügel verfehlt")
    if flag in {"-hall","-screen"}:
        x,y,hits = rows[-1][2:5]
        # Nearest point on the corner of the bench. Logs round to centimetres.
        gap = (max(0,351-x)**2 + max(0,y-910)**2)**0.5
        check(hits > 0 and 23 <= gap <= 28 and 920 <= y < 934, "Kollision an der Bank fehlt")
    check(any(r[2:4] != rows[0][2:4] for r in rows), "Keine Bewegung")


def verify_run(work, flag):
    us, n, init, faces, polys, hits, moves, w, h, device, stopped = struct.unpack(
        "<11I", (work/"stats.bin").read_bytes())
    print(f"{w}x{h} {'sichtbar' if flag=='-screen' else 'DIB'}, {device} Audiopuffer")
    check(not stopped, "Eingabe beim sichtbaren Lauf")
    check(w*h>0 and faces>=polys>0 and us>0 and n>0, "Ungültige Laufmessung")
    names = ["stand","walk","close"]
    if flag in WINGS:
        names += ["door","room","near","far"]
    if flag in {"-hall","-screen"}:
        names += ["basin","tower","bay"]
    captures = [(work / (name+".bmp")).read_bytes() for name in names]
    for cap in captures:
        verify_bmp(cap)
    must_fail(verify_bmp, captures[0][:54]+bytes(len(captures[0])-54))
    check(len(set(captures)) == len(captures), "Identische Aufnahme")
    path = list(struct.iter_unpack("<8i",(work/"path.bin").read_bytes()))
    print(" | ".join(f"{r[0]} ({r[2]},{r[3]})/{r[5]}°" for r in path))
    verify_path(path, flag)
    if flag in {"-hall","-screen"}:
        inside = path[:-1] + [(path[-1][0],8,410,905,28,90,4,0)]
        must_fail(lambda bad: verify_path(bad,flag),inside)
    must_fail(lambda bad: verify_path(bad,flag),path+path[:1])
    verify_sound(work/"sound.wav",path[-1][0])
    must_fail(lambda ticks: verify_sound(work/"sound.wav",ticks),path[-1][0]+1)
    if flag == "-loss":
        print("Spielzustände", [r[7] for r in path])
    if flag not in WINGS and flag != "-loss":
        check(n==path[-1][0], "Ausgelassene Bilder")
        check(n*1000000 >= 60*us, "Unter 60 Bildern/s")
        print(f"{n} Bilder in {us} µs, {n*1e6/us:.1f} fps")
    else:
        print(f"{n} ausgewählte Bilder aus {path[-1][0]} Schritten, keine Bildratenmessung")
    print(f"Start {init} µs, {faces} Flächen, {polys} projiziert, {hits} Kontakte, {moves} Bewegungsschritte")


def main():
    raw, parts = measure()
    print("Bild / Welt / Ton / Gegner / Rest", *parts.values())
    print(f"PE32  {len(raw):,} / {LIMIT:,} B  {hashlib.sha256(raw).hexdigest()[:16]}",flush=True)
    flags = sys.argv[1:] or ["-test"]
    check(set(flags) <= ROUTES,"Unbekannter Schalter")
    for flag in flags:
        tag = datetime.datetime.now().strftime("%Y%m%d-%H%M%S-%f")
        work = PROJECT / "Build" / tag
        work.mkdir()
        print(flag, work.name,flush=True)
        result = subprocess.run([EXE, flag], cwd=work)
        check(result.returncode == 0, f"Abbruch {result.returncode:#x}")
        verify_run(work, flag)


if __name__ == "__main__":
    main()
