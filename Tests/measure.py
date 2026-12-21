"""Check linked x86 image and apportion bytes by the marked link ranges."""
from pathlib import Path
import struct
import re

PROJECT = Path(__file__).resolve().parents[1]
EXE = PROJECT / "Release" / "FloppyHorror.exe"
LIMIT = 1457664
MIN_GAME = 1384781
DLLS = {"kernel32.dll", "user32.dll", "gdi32.dll", "winmm.dll", "dwmapi.dll"}


def check(ok, issue):
    if not ok:
        raise ValueError(issue)


def verify_pe(raw, content=False):
    check(len(raw) <= LIMIT, "FAT12-Kapazität überschritten")
    check(raw[:2] == b"MZ", "DOS-Kopf fehlt")
    pe = struct.unpack_from("<I", raw, 60)[0]
    check(raw[pe:pe+6] == b"PE\0\0L\x01", "Kein x86-PE")
    check(struct.unpack_from("<H", raw, pe+24)[0] == 267, "Kein PE32")
    check(struct.unpack_from("<H", raw, pe+92)[0] == 2, "Kein GUI-Programm")
    count = struct.unpack_from("<H", raw, pe+6)[0]
    start = pe+24+struct.unpack_from("<H", raw, pe+20)[0]
    sections = [struct.unpack_from("<8sIIII12xI",raw,start+i*40) for i in range(count)]
    check([s[0].rstrip(b"\0") for s in sections if s[-1] & 0x20000000] == [b".text"], "Ausführbare Bereiche")
    check(max(s[3]+s[4] for s in sections) == len(raw), "Daten hinter PE")
    def file_offset(rva):
        for _, _, base, size, offset, _ in sections:
            if base <= rva < base+size:
                return rva-base+offset
        raise ValueError("RVA ohne Dateibereich")
    at = file_offset(struct.unpack_from("<I", raw, pe+128)[0])
    imports = set()
    while any(raw[at:at+20]):
        name = file_offset(struct.unpack_from("<I",raw,at+12)[0])
        imports.add(raw[name:raw.index(b"\0",name)].decode("ascii").lower())
        at += 20
    check(imports == (DLLS-{"dwmapi.dll"} if content else DLLS), "Unerwartete Imports")
    if content:
        for marker in (b"-test\0",b"-finish\0",b"GetCommandLineA\0",b"WriteFile\0",
                       b"CreateFileMappingA\0",b"CreateDIBSection\0",b"motion.bin\0"):
            check(marker not in raw,"Prüffunktion im reinen Spiel")
    return imports


def ranges(text):
    marks = {name:int(value,16) for value,name in re.findall(
        r"^\s*000[13]:(\w+)\s+_(\w+(?:Code|Data))\s",text,re.M)}
    areas = ("Framework","Shared","Target","Rules","Prints","Tracks","Skins","Fields",
             "Artwork","Image","Geometry","Light","World","Movement","Sound","Enemy",
             "Actors","Journey","Play","Overlay","Host","Diagnostics","Entry","Last")
    result = {}
    for before, after in zip(areas, areas[1:]):
        result[before] = tuple(marks[after+t]-marks[before+t] for t in ("Code","Data"))
        check(min(result[before])>=0, "Rückläufige Bereichsmarken bei "+before)
    return result


def sizes(raw, text):
    parts = {key:sum(value) for key,value in ranges(text).items()}
    parts["Rest"] = len(raw)-sum(parts.values())
    check(min(parts.values()) >= 0, "Ungültige Bereichsmarken")
    return parts


def must_fail(test, value):
    try:
        test(value)
    except ValueError:
        return
    raise AssertionError("Ungültige Eingabe akzeptiert")


def game_bytes(raw, text):
    verify_pe(raw,content=True)
    parts = sizes(raw,text)
    check(parts["Diagnostics"]==0 and all(n>0 for k,n in parts.items() if k!="Diagnostics"),
          "Nichtleerer Prüfbereich oder leerer Spielbereich")
    return parts


def capacity(game,release):
    check(MIN_GAME<=game<=release<=LIMIT,"Spiel ohne Prüfer zu klein oder FAT12 überfüllt")


def measure():
    capacity(MIN_GAME,LIMIT)
    for pair in ((MIN_GAME-1,LIMIT),(LIMIT,LIMIT+1),(LIMIT,MIN_GAME)):
        must_fail(lambda bad:capacity(*bad),pair)
    raw = EXE.read_bytes()
    verify_pe(raw)
    must_fail(verify_pe,raw.ljust(LIMIT+1,b"0"))
    must_fail(verify_pe,b"XX"+raw[2:])
    must_fail(verify_pe,raw.replace(b"KERNEL32.dll",b"EXTERNAL.dll"))
    text = (PROJECT / "Build" / "game.map").read_text(encoding="ascii")
    parts = sizes(raw,text)
    must_fail(lambda bad: sizes(raw,bad),re.sub(r"0001:\w+(\s+_SoundCode)",r"0001:ffffffff\1",text))
    content = (PROJECT/"Build/content.exe").read_bytes()
    content_map = (PROJECT/"Build/content.map").read_text(encoding="ascii")
    capacity(len(content),len(raw))
    regions = game_bytes(content,content_map)
    must_fail(lambda bad:game_bytes(content,bad),text)
    must_fail(lambda bad:game_bytes(bad,content_map),raw)
    check(0 < parts["Diagnostics"] <= len(raw)-len(content),"Ungültige Prüfgröße")
    for k in ("Target","Rules","Prints","Tracks","Skins","Fields","Artwork","Image","Geometry","Light","World"):
        check(parts[k]==regions[k], "Abweichung im Spielbereich "+k)
    print(f"Spiel ohne Prüfer {len(content)} B, Prüfer einschließlich PE-Differenz {len(raw)-len(content)} B")
    return raw, parts
