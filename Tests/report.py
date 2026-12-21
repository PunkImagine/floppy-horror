"""Check the published release and byte ledger against both actual links.

Optionally pass the four contrast directories printed by budget.py. Rebuild
the excerpts from those runs and reconcile every measurement in the tables.
"""
import json
import re
import subprocess
import sys

from budget import IMAGES, SOUNDS, ab_size
from evidence import export, run
from measure import check, must_fail, measure, ranges, EXE, PROJECT, MIN_GAME
from read_disk import extract
from works import records

BUILD = PROJECT/"Build"
STATUS = PROJECT/"Status"


def number(value):
    return f"{value:,}".replace(",",".")


def disk():
    for suffix in ("","-v1"):
        exe=EXE.with_name("FloppyHorror"+suffix+".exe")
        image=exe.with_suffix(".img")
        check(extract(image.read_bytes())==("FloppyHorror.exe",exe.read_bytes()),
              "Abbild weicht ab "+image.name)
        if suffix:
            for path in (exe,image):
                original=subprocess.check_output(
                    ["git","show","v1-95kb:Release/FloppyHorror"+path.suffix],cwd=PROJECT)
                check(path.read_bytes()==original,"Abweichung von v1-95kb "+path.name)


def ledger(doc,release):
    code=data=0
    game=ranges((BUILD/"content.map").read_text(encoding="ascii"))
    for name,(instructions,content) in game.items():
        total=instructions+content
        cells=(instructions,content,total,release[name]-total)
        row="| "+name+" | "+" | ".join(map(number,cells))+" |"
        check(doc.count(row)==1,"Größenbilanz weicht ab bei "+name)
        code+=instructions
        data+=content
    raw=code+data
    rest=(BUILD/"content.exe").stat().st_size-raw
    check(raw>=MIN_GAME,"Mindestgröße ohne Dateistruktur verfehlt")
    extra=sum(release.values())-raw-rest
    marked=(code,data,raw,extra-release["Rest"]+rest)
    check("| **Markierte Bereiche** | "+" | ".join("**"+number(n)+"**" for n in marked)+" |" in doc
          and f'| Rest der PE-Datei | | | {number(rest)} | {number(release["Rest"]-rest)} |' in doc
          and f"| **Gesamtsumme** | | | **{number(raw+rest)}** | **{number(extra)}** |" in doc,
          "Gesamtsummen stimmen nicht")
    return game


def breakdown(game,doc,plan):
    groups=("World","Rules Movement Enemy Actors Journey Play","Target Artwork Image Geometry Light",
            "Overlay","Sound","Framework Shared Host Entry","Prints","Tracks","Skins","Fields")
    def total(group):
        return sum(sum(game[key]) for key in group.split())
    body=plan.split("Gebaut in Bytes |")[1].split("\n\n")[0]
    amounts=[int(v.replace(".","")) for v in re.findall(r"\| (?:\*\*)?([\d.]+)(?:\*\*)? \|$",body,re.M)]
    size=(BUILD/"content.exe").stat().st_size
    split=[total(group) for group in groups]
    check(amounts==split+[sum(split),size-sum(split),size],"Verteilung im Ausbauplan weicht ab")
    core=total("Target Image Light Fields")
    check(f"Kern umfasst {number(core)} Bytes" in doc
          and f"Gruppe sind es {number(core+total('Artwork'))} Bytes" in doc,
          "Angabe zum CPU-Bildaufbau weicht ab")


def media(game):
    groups=(*IMAGES,("trackdata",SOUNDS))
    sizes={}
    for group,names,*_ in groups:
        parts=records(BUILD/(group+".inc"))
        label="Tracks" if group=="trackdata" else group.title()
        check((0,sum(map(len,parts)))==game[label],"Datensumme falsch "+label)
        for key,part in zip(names,parts,strict=True):
            sizes[key]=len(part)
    return sizes


def rows(doc,sizes):
    cells={}
    for line in doc.splitlines():
        link=re.match(r"^\| \[.+?\]\(Belege/([\w-]+)\.(png|wav)\) \|",line)
        if not link:
            continue
        key,kind=link.groups()
        check(key in sizes and key not in cells and kind==("wav" if key in SOUNDS else "png"),
              "Falscher Beleg "+key)
        fields=[s.strip() for s in line.split("|")[2:-1]]
        check(len(fields)==5 and fields[0]==number(sizes[key]) and fields[-1],"Eintrag fehlt "+key)
        ab_size(sizes[key],int(fields[1].replace(".","")))
        cells[key]=fields
    check(cells.keys()==sizes.keys(),"Unvollständige Vergleichstabelle")
    links=set(re.findall(r"\(Belege/([^()]+\.(?:png|wav))\)",doc))
    files={p.name for p in (STATUS/"Belege").iterdir() if p.suffix in (".png",".wav")}
    check(links==files,"Verwaister oder fehlender Beleg")
    return cells


def scores(cells,measurements,changes):
    check(len(measurements)==len(cells) and {m["name"] for m in measurements}==cells.keys(),
          "Ungültige Vergleichsreihe")
    for item in measurements:
        name=item["name"]
        expected=[number(item["bytes"]),number(item["half"])]
        if name in SOUNDS:
            expected.extend([f'{item["seconds"]:.2f}'.replace(".",","),
                             f'{item["snr"]:.2f} / {item["trial_snr"]:.2f}'.replace(".",",")])
        else:
            expected.extend([f'{item["width"]} × {item["height"]} · {item["colors"]}',
                             number(changes[name])])
        check(cells[name][:4]==expected,"Abweichende Messwerte bei "+name)


def comparisons(tags,cells):
    folders=[run(tag) for tag in tags]
    out=export(folders,False)
    changes={}
    for folder in folders:
        trial=json.loads((folder/"compare.json").read_text(encoding="utf-8"))
        changes.update({k:v["changed"] for k,v in trial["frames"].items()})
    data=json.loads((run(trial["trial"])/"sizes.json").read_text(encoding="utf-8"))
    scores(cells,data,changes)
    for field in ("half","snr","colors"):
        wrong=[dict(row) for row in data]
        next(row for row in wrong if field in row)[field]=0
        must_fail(lambda bad:scores(cells,bad,changes),wrong)
    must_fail(lambda bad:scores(cells,data,bad),dict.fromkeys(changes,0))
    for file in out.iterdir():
        check(file.read_bytes()==(STATUS/"Belege"/file.name).read_bytes(),
              "Anderer Ausschnitt "+file.name)
    print(len(list(out.iterdir())),"Bild- und Tonausschnitte bytegleich")


def main(tags):
    check(len(tags) in (0,4),"Entweder keine oder alle vier Vergleichsordner angeben")
    _,release=measure()
    disk()
    doc=(STATUS/"GROESSE.md").read_text(encoding="utf-8").split("### Linkerkarten")[1]
    game=ledger(doc,release)
    plan=(STATUS/"AUSBAU.md").read_text(encoding="utf-8")
    breakdown(game,doc,plan)
    must_fail(lambda bad:breakdown(game,bad,plan),doc.replace("Kern umfasst","Kern"))
    must_fail(lambda bad:breakdown(game,doc,bad),plan.replace("| "+number(sum(game["World"]))+" |","| 0 |"))
    sizes=media(game)
    must_fail(lambda bad:ledger(bad,release),doc.replace("| World |","| Other |"))
    cells=rows(doc,sizes)
    for wrong in (doc.replace("Belege/tow.png","Belege/tow.wav"),
                  doc.replace("Belege/flight.png","Belege/missing.png")):
        must_fail(lambda bad:rows(bad,sizes),wrong)
    print("Beide Disketten, Linkerkarten, Ausbauplan und",len(cells),"Datensätze geprüft")
    if tags:
        comparisons(tags,cells)


if __name__=="__main__":
    main(sys.argv[1:])
