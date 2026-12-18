"""Build gate and isolated, deterministic in-game capture."""
from pathlib import Path
import struct
import subprocess
import datetime
import sys
import wave
import hashlib

PROJECT = Path(__file__).resolve().parents[1]
EXE = PROJECT / "Release" / "FloppyHorror.exe"
LIMIT = 1457664


def check(ok, issue):
    if not ok:
        raise ValueError(issue)


def verify_pe(raw):
    check(len(raw) <= LIMIT, "FAT12-Kapazität überschritten")
    check(raw[:2] == b"MZ", "DOS-Kopf fehlt")
    pe = struct.unpack_from("<I", raw, 60)[0]
    check(raw[pe:pe+6] == b"PE\0\0L\x01", "Kein x86-PE")
    check(struct.unpack_from("<H", raw, pe+24)[0] == 267, "Kein PE32")
    check(struct.unpack_from("<H", raw, pe+92)[0] == 2, "Kein GUI-Programm")


def verify_bmp(data):
    check(data[:2] == b"BM" and len(data) == 54+960*540*4, "Falsches BMP")
    check(struct.unpack_from("<ii", data, 18) == (960, -540), "Falsche Auflösung")
    check(len(set(data[54::4])) > 8, "Leeres Bild")


def must_fail(test, value):
    try:
        test(value)
    except ValueError:
        return
    raise AssertionError("Ungültige Eingabe akzeptiert")


def main():
    raw = EXE.read_bytes()
    verify_pe(raw)
    must_fail(verify_pe, raw.ljust(LIMIT+1,b"0"))
    must_fail(verify_pe, b"XX"+raw[2:])
    print(f"PE32  {len(raw):,} / {LIMIT:,} B  {hashlib.sha256(raw).hexdigest()[:16]}",flush=True)
    tag = datetime.datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    work = PROJECT / "Build" / tag
    work.mkdir()
    print(work.name,flush=True)
    result = subprocess.run([EXE, "-test"], cwd=work)
    check(result.returncode == 0, f"Abbruch {result.returncode:#x}")
    captures = [(work / (name+".bmp")).read_bytes() for name in ("stand","walk","close")]
    for cap in captures:
        verify_bmp(cap)
    must_fail(verify_bmp, captures[0][:54]+bytes(len(captures[0])-54))
    check(len(set(captures)) == len(captures), "Identische Aufnahme")
    with wave.open(str(work/"sound.wav")) as sound:
        check(sound.getnframes() == 3*48000 and sound.getnchannels() == 2, "Tonlänge")
        check(len(set(sound.readframes(sound.getnframes()))) > 8, "Stille")
    us, n, init, faces, polys, hits, moves = struct.unpack("<7I", (work/"stats.bin").read_bytes())
    print(f"{n} Bilder in {us} µs, {n*1e6/us:.1f} fps, Start {init} µs, {faces} Flächen, {polys} sichtbar, {hits} Kontakte, {moves} Schritte")


if __name__ == "__main__":
    main()
