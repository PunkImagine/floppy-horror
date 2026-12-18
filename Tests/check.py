"""Build gate and isolated, deterministic in-game capture."""
from pathlib import Path
import struct
import subprocess
import datetime
import sys
import wave
import hashlib

from measure import PROJECT, EXE, LIMIT, measure, must_fail, check


def verify_bmp(data):
    check(data[:2] == b"BM" and len(data) == 54+960*540*4, "Falsches BMP")
    check(struct.unpack_from("<ii", data, 18) == (960, -540), "Falsche Auflösung")
    check(len(set(data[54::4])) > 8, "Leeres Bild")


def main():
    raw, parts = measure()
    print("Bild / Welt / Ton / Gegner / Rest", *parts.values())
    print(f"PE32  {len(raw):,} / {LIMIT:,} B  {hashlib.sha256(raw).hexdigest()[:16]}",flush=True)
    tag = datetime.datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    work = PROJECT / "Build" / tag
    work.mkdir()
    print(work.name,flush=True)
    flag = sys.argv[1] if len(sys.argv)>1 else "-test"
    result = subprocess.run([EXE, flag], cwd=work)
    check(result.returncode == 0, f"Abbruch {result.returncode:#x}")
    us, n, init, faces, polys, hits, moves, w, h, device, stopped = struct.unpack("<11I", (work/"stats.bin").read_bytes())
    print(f"{w}x{h} {'sichtbar' if flag=='-screen' else 'DIB'}, {device} Audiopuffer")
    check(not stopped, "Eingabe beim sichtbaren Lauf")
    captures = [(work / (name+".bmp")).read_bytes() for name in ("stand","walk","close")]
    for cap in captures:
        verify_bmp(cap)
    must_fail(verify_bmp, captures[0][:54]+bytes(len(captures[0])-54))
    check(len(set(captures)) == len(captures), "Identische Aufnahme")
    path = list(struct.iter_unpack("<8i",(work/"path.bin").read_bytes()))
    print(" | ".join(f"{r[0]} ({r[2]},{r[3]})/{r[5]}°" for r in path))
    with wave.open(str(work/"sound.wav")) as sound:
        check(sound.getnframes() == path[-1][0]*800 and sound.getnchannels() == 2, "Tonlänge")
        check(len(set(sound.readframes(sound.getnframes()))) > 8, "Stille")
    print(f"{n} Bilder in {us} µs, {n*1e6/us:.1f} fps, Start {init} µs, {faces} Flächen, {polys} sichtbar, {hits} Kontakte, {moves} Schritte")


if __name__ == "__main__":
    main()
