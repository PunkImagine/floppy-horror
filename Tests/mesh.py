"""Vertex and extent checks before the light baker sees any constructed room."""
import struct
import numpy as np
from lab import Walk
from measure import check,must_fail


def validate(faces):
    origin=faces[:,0:3]
    u,v=faces[:,4:7],faces[:,8:11]
    points=np.vstack([origin,origin+u,origin+v,origin+u+v+faces[:,29:32]])
    check(np.isfinite(points).all(),"Nicht endliche Ecke")
    check(np.all(np.abs(points)<[3400,5800,1920]),"Ecke außerhalb des Bauplans")
    check(np.all(faces[:,16:18]>.015),"Entartete Fläche")
    check(np.allclose(faces[:,16],np.linalg.norm(u,axis=1),rtol=2e-5,atol=.002)
          and np.allclose(faces[:,17],np.linalg.norm(v,axis=1),rtol=2e-5,atol=.002),
          "Widerspruch zwischen Kanten und Abmessungen")


def boards(level,raw):
    if not level:
        return
    # Notice uses the underside of an up-facing texture row as its origin.
    # Row seven begins at zero. Inspect generated faces, not the source labels.
    slots=raw[raw[:,18]==46+level,23]
    check(set(slots)==set(range(0,256,32)),f"Ungenutzte Beschilderung auf Etage {level}")
    check(37+level in raw[:,18],f"Beleg fehlt auf Etage {level}")
    if level==8:
        check(46 in raw[:,18],"Wachbild fehlt")


def inventory(folder):
    example=np.zeros((1,32),dtype="<f")
    example[0,[4,9,16,17]]=1
    validate(example)
    for i,val in [(9,15_802_044),(5,float("nan")),(17,0),(16,25)]:
        bad=example.copy()
        bad[0,i]=val
        must_fail(validate,bad)
    signs=np.zeros((9,32),dtype="<u4")
    signs[:8,18]=47
    signs[:8,23]=np.arange(0,256,32)
    signs[8,18]=38
    boards(1,signs)
    must_fail(lambda bad:boards(1,bad),signs[1:])
    must_fail(lambda bad:boards(1,bad),signs[:-1])
    counts=[]
    with Walk(False) as w, (folder/"geometry.bin").open("xb") as out:
        w.p.stdin.write(struct.pack("<4i",-1,0,0,0))
        w.p.stdin.flush()
        while True:
            size=w.p.stdout.read(4)
            check(len(size)==4,"Fehlende Flächenzahl")
            n=int.from_bytes(size,"little")
            out.write(size)
            if not n:
                break
            data=w.p.stdout.read(16+128*n)
            out.write(data)
            check(len(data)==16+128*n,"Fehlende Flächen")
            faces=np.frombuffer(data,"<f",offset=16).reshape(n,32)
            validate(faces)
            boards(len(counts),faces.view("<u4"))
            counts.append(n)
    check(len(counts)==9,"Fehlende Räume")
    print("64 Schildtexte und neun Belege platziert")
    print("Geprüfte Raumflächen",sum(counts),counts)
