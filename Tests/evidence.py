"""Create portable A/B excerpts from matching in-game views and stereo mixes.

Top: original view. Bottom: 480 by 224 native pixels at the same coordinates
in the original (left) and reduced trial (right). Audio plays the original
interval, a short break, then the same interval from the reduced build.
"""
from datetime import datetime
import hashlib
import json
import sys
import wave
import numpy as np
from budget import bitmap, png, PRINTS, SKINS, FIELDS, SOUNDS
from check import verify_bmp
from measure import check, must_fail, PROJECT, EXE
from works import ZONE

BUILD=PROJECT/"Build"
RATE=48000
GAP=RATE//4


def run(tag):
    folder=(BUILD/tag).resolve()
    check(folder.parent==BUILD and folder.is_dir(),"Ungültiger Messordner")
    return folder


def pair(a,b,band):
    check(a.shape==b.shape==(540,960,3),"Ungleiche Bildmaße")
    difference=np.abs(a.astype(np.int16)-b).max(axis=-1)
    check(int(difference.max())>=12,"Kein sichtbarer Unterschied")
    # Maximize the sum of absolute differences over all possible crops.
    # Stay inside the region with independently measured depth hits.
    d=np.pad(difference[band],((1,0),(1,0))).cumsum(0).cumsum(1)
    bins=d[224:,480:]+d[:-224,:-480]-d[224:,:-480]-d[:-224,480:]
    y,x=np.unravel_index(bins.argmax(),bins.shape)
    y+=band.start or 0
    check(int(bins.max())>0,"Vergleichsausschnitt unverändert")
    def crop(rgb):
        return rgb[y:y+224,x:x+480]
    return np.vstack([a,np.hstack([crop(a),crop(b)])]),int(x),int(y)


def read_clip(path,start,count):
    with wave.open(str(path/"sound.wav"),"rb") as f:
        check(f.getparams()[:3]==(2,2,RATE),"Unerwartetes Mischformat")
        f.setpos(start)
        raw=f.readframes(count)
    check(len(raw)==4*count,"Zu kurzer Tonausschnitt")
    return raw


def compose(left,right):
    check(len(left)==len(right)>0 and left!=right and any(left) and any(right),
          "Unbrauchbares Tonpaar")
    return left+bytes(GAP*4)+right


def self_test():
    sample=np.zeros((540,960,3),np.uint8)
    altered=sample.copy()
    altered[416,959]=128
    band=slice(82,417)
    pixels,x,y=pair(sample,altered,band)
    check((x,y)==(480,193) and pixels[-1,-1,0]==128,"Falscher Bildausschnitt")
    must_fail(lambda bad:pair(sample,bad,band),sample)
    must_fail(lambda bad:pair(sample,bad,band),altered[:539])
    check(compose(b"12",b"24")==b"12"+bytes(GAP*4)+b"24","Falsche Tonanordnung")
    for value in (b"12",b"2",bytes(2)):
        must_fail(lambda bad:compose(b"12",bad),value)


# At 60 Hz. Keep each event in context, without gain or time changes.
CLIP=132
OFFSETS=(39,17,137,68,17,169,74,241,0)


def export(folders,pilot):
    self_test()
    frames={}
    trials=set()
    original=None
    for folder in folders:
        data=json.loads((folder/"compare.json").read_text(encoding="utf-8"))
        trials.add(data["trial"])
        if original:
            check(original==data["original"],"Unterschiedliche Bezugsfassung")
        original=data["original"]
        for key,row in data["frames"].items():
            check(key not in frames,"Doppeltes Vergleichsbild")
            frames[key]=(folder,row)
    check(set(frames)==set(PRINTS+SKINS+FIELDS) and len(trials)==1,"Fehlende Gegenversuche")
    a=run(original)
    b=frames[PRINTS[0]][0]
    check((a/"run.txt").read_text().splitlines()==["-finish",hashlib.sha256(EXE.read_bytes()).hexdigest()],
          "Abweichende EXE der Aufnahme")
    out=BUILD/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    out.mkdir()
    print("Belegordner",out.name,flush=True)
    for name in PRINTS+SKINS+FIELDS:
        small,row=frames[name]
        shot=row["image"]
        band=slice(None) if name in PRINTS else slice(82,417)
        both,x,y=pair(bitmap(a,shot),bitmap(small,shot),band)
        verify_bmp((a/(shot+".bmp")).read_bytes())
        png(out/(name+".png"),both)
        print(name,shot,x,y)
        if pilot:
            break
    zones=list(ZONE.iter_unpack((a/"zones.bin").read_bytes()))
    for i,(name,offset) in enumerate(zip(SOUNDS,OFFSETS,strict=True)):
        start=next(k for k,z in enumerate(zones) if z[7]>>i&1)
        end=next(k for k,z in enumerate(zones) if z[10]>>i&1)+1
        check(start<end and start+offset+CLIP<=end,"Klang außerhalb des Ausschnitts")
        skip=(start+offset)*800
        both=compose(*(read_clip(folder,skip,CLIP*800) for folder in (a,b)))
        path=out/(name+".wav")
        with wave.open(str(path),"wb") as w:
            w.setparams((2,2,RATE,0,"NONE","not compressed"))
            w.writeframes(both)
        with wave.open(str(path),"rb") as w:
            check(w.readframes(w.getnframes())==both,"Tondatei beschädigt")
        print(name,round(skip/RATE,3))
        if pilot:
            break
    if not pilot:
        for shot in ("boiler","valve-a","cut","won","title","ward-map","ward-close","flight"):
            raw=(a/(shot+".bmp")).read_bytes()
            if shot.endswith("-map"):
                from check import verify_plan
                verify_plan(raw)
            else:
                verify_bmp(raw)
            png(out/(shot+".png"),bitmap(a,shot))
    return out


if __name__=="__main__":
    pilot="--pilot" in sys.argv
    export([run(name) for name in sys.argv[1:] if name!="--pilot"],pilot)
