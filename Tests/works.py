"""Compare the actual 32-bit print and sound readers with their source material."""
from functools import lru_cache
import sys
import struct
import numpy as np
from measure import check, must_fail, PROJECT
from endurance import ZONE, POSE

sys.path.insert(0,str(PROJECT/"Content"))
from codec import decode_print, decode_sound
from make import PRINTS, SOUNDS, SKINS
from refraction import FIELDS,SIDE,PHASES


def records(path):
    blocks=[]
    for line in path.read_bytes().splitlines():
        if line.startswith(b"; Record "):
            blocks.append(bytearray())
        else:
            check(line.startswith(b"db "),"Unerwartete Anweisung in Inhaltsdaten")
            blocks[-1].extend(map(int,line[3:].split(b",")))
    return blocks


def checksum(audio):
    total=0
    for v in audio.tolist():
        total=((total<<5 | total>>27)^v)&0xffffffff
    return total


@lru_cache(maxsize=1)
def source():
    sheets=[]
    for data in records(PROJECT/"Build/prints.inc"):
        ix,palette=decode_print(data,384,256)
        sheets.append(palette[ix][:,:,::-1])
    tracks=[checksum(decode_sound(block)) for block in records(PROJECT/"Build/trackdata.inc")]
    check(len(sheets)==len(PRINTS) and len(tracks)==len(SOUNDS),"Fehlende Quellinhalte")
    return sheets,tracks


def printed(sheet,visible):
    check(visible.shape==(512,768,3),"Ungültige Bildgröße")
    for x in range(2):
        for y in range(2):
            check(np.array_equal(visible[y::2,x::2],sheet),"Abweichung im Abzug")


def heard(expected,hashes):
    check(expected==hashes,"Ton nicht vollständig abgespielt oder falsch gelesen")


def coverage(counts):
    check(len(counts) and min(max(col) for col in zip(*counts))>6600,
          "Eine Oberfläche ist auf keinem Bild deutlich sichtbar")


def phase_check(pages,actual,step):
    i,k=divmod(step,8)
    base=pages[:,i].astype(np.int16)
    nxt=pages[:,(i+1)%PHASES].astype(np.int16)
    target=base+(nxt-base)*k//8
    padded=np.pad(target,((0,0),(0,1),(0,4),(0,0)),mode="wrap")
    check(np.array_equal(padded,actual),f"Fehler in Lichtphase {step} oder am Kachelrand")


def light_maps(work):
    raw=(work/"waves.bin").read_bytes()
    pixels=np.frombuffer(raw,np.uint8).reshape(len(FIELDS),PHASES*SIDE,SIDE,4)
    for i,block in enumerate(records(PROJECT/"Build/fields.inc")):
        ix,pal=decode_print(block,SIDE,PHASES*SIDE)
        check(np.array_equal(pal[ix],pixels[i,:,:,2::-1]),"Lichtfeld falsch gelesen")
    pages=pixels.reshape(len(FIELDS),PHASES,SIDE,SIDE,4)
    phases=np.memmap(work/"phases.bin",dtype=np.uint8,mode="r").reshape(PHASES*8,len(FIELDS),SIDE+1,SIDE+4,4)
    for step,actual in enumerate(phases):
        phase_check(pages,actual,step)
    print(f"{pixels.size//4} Lichtwerte, {len(phases)} Zwischenstände samt Kachelrändern geprüft")


def exposures(work):
    raw=(work/"visible.bin").read_bytes()
    item=struct.Struct("<2I32s"+str(len(SKINS)+len(FIELDS))+"I")
    shots=list(item.iter_unpack(raw))
    coverage([row[3:] for row in shots])
    for i,skin in enumerate(SKINS+FIELDS,3):
        best=max(shots,key=lambda r:r[i])
        name=best[2].split(b"\0")[0].decode("ascii")
        check((work/name).is_file(),"Unbekannte Aufnahme")
        print(f"{skin} in {name}, {best[i]} sichtbare Pixel")


def shutters(rows):
    check(rows==[(1,1,3),(2,2,7),(3,1,15)],"Blitzfolge oder Lichtweg falsch")


def self_test():
    pair=np.zeros((1,PHASES,8,8,4),np.uint8)
    pair[:,-1,0,0]=253
    wrapped=np.zeros((1,9,12,4),np.uint8)
    wrapped[:,::8,::8]=31
    phase_check(pair,wrapped,PHASES*8-1)
    must_fail(lambda bad:phase_check(pair,wrapped,bad),PHASES*8-2)
    wrapped[0,8,8,0]=0
    must_fail(lambda bad:phase_check(pair,bad,PHASES*8-1),wrapped)
    shutters([(1,1,3),(2,2,7),(3,1,15)])
    must_fail(shutters,[(1,1,3),(2,1,7),(3,1,15)])
    coverage([(7100,0),(0,9920)])
    must_fail(coverage,[(6642,0),(96223,42)])
    sheet=np.arange(256*384*3,dtype=np.uint8).reshape(256,384,3)
    visible=sheet.repeat(2,axis=0).repeat(2,axis=1)
    printed(sheet,visible)
    visible[123,241,1]^=1
    must_fail(lambda bad:printed(sheet,bad),visible)
    samples=np.array([-2,3,7],dtype=np.int16)
    check(checksum(samples)==0xfffffb98,"Falsche Tonprüfsumme")
    heard([7,42],[7,42])
    must_fail(lambda bad:heard([7,42],bad),[7,43])


def inspect(work,relief=False):
    zones=list(ZONE.iter_unpack((work/"zones.bin").read_bytes()))
    motion=list(POSE.iter_unpack((work/"motion.bin").read_bytes()))
    sheets,tracks=source()
    exposures(work)
    for name,picture in zip(PRINTS,sheets):
        buf=(work/(name+".bmp")).read_bytes()
        visible=np.frombuffer(buf,np.uint8,offset=54).reshape(540,960,4)[14:526,96:864,:3]
        printed(picture,visible)
    hashes=[None]*len(tracks)
    for i,z in enumerate(zones):
        if z[10]&(1<<z[12]):
            hashes[z[12]]=z[11]
        if z[4]:
            check(motion[i][2]&16 and z[6] & (1<<(z[4]-1)),"Abzug ohne Betätigung")
    heard(tracks,hashes)
    office=[z for z in zones if z[0]==1]
    check(list(dict.fromkeys(z[2] for z in office))==[0,1,3] and office[-1][8]&21==21,
          "Dunkelkammer, Fach oder Dienstgang fehlt")
    check(any(not z[4] and z[3]==0 for z in office) and any(z[4]==1 for z in office),
          "Rotlichtprobe fehlt")
    relay=[z for z in zones if z[0]==2]
    check(list(dict.fromkeys(z[2] for z in relay))==[0,1,3,7,15] and relay[-1][8]==31,
          "Unvollständige Schaltfolge der Rufanlage")
    check(any(m[8] and m[10] and m[11] for m,z in zip(motion,zones) if z[0]==2),
          "Sucher folgt keinem Geräusch")
    ward=[z for z in zones if z[0]==3]
    check(ward[-1][8]==31 and ward[-1][2]==15,"Fehlender Therapieraum")
    shutters([(z[3],z[13],z[2]) for a,z in zip(ward,ward[1:]) if z[2]>1 and z[2]!=a[2]])
    engine=[z for z in zones if z[0]==4]
    check(list(dict.fromkeys(z[2] for z in engine))==[0,1,3,5,13,21] and engine[-1][8]==63,
          "Sicherungen oder Ausgang fehlen")
    check(any(abs(m[4])<30 and 2100<m[5]<2510 and z[2]&4 for m,z in zip(motion,zones) if z[0]==4),
          "Motor hält die Verbindung geschlossen")
    tide=[z for z in zones if z[0]==5]
    check(tide[-1][2]==31 and tide[-1][8]==63,"Ein Steg fehlt")
    check(all(z[1]%348<224 for z,m in zip(zones,motion) if z[0]==5
              and any(y<round(m[5])<y+512 for y in (785,1635,2485,3335))),
          "Prüfweg läuft bei Hochwasser im Becken")
    rescue=[z for z in zones if z[0]==6]
    check(list(dict.fromkeys(z[2] for z in rescue))==[0,1,3,7,15,31,63] and rescue[-1][8]==31,
          "Rettung oder Abtransport unvollständig")
    check(any(z[0]==6 and z[2]==31 and m[2]&2 and m[5]<695 for z,m in zip(zones,motion)),
          "Leine nicht bis zur Marke gezogen")
    cases=[z for z in zones if z[0]==7]
    check(list(dict.fromkeys(z[2] for z in cases))==[0,1,3,7,15] and cases[-1][8]==31,
          "Akte, Abdruck, Kopie oder Ausgang fehlt")
    press=next(i for i,z in enumerate(zones) if z[0]==7 and z[2]==7)
    foot=motion[press]
    check(abs(foot[6])<=245 and 2138<=foot[7]<=2602 and foot[15]==224
          and foot[5]<2138 and any(m[2]&1024 and z[0]==7 and z[3]==2
                                  for z,m in zip(zones[:press],motion)),
          "Presse ohne Pfiff, ohne Wache oder vom falschen Körper ausgelöst")
    cash=[z for z in zones if z[0]==8]
    gate=3 if relief else 2
    check(list(dict.fromkeys(z[2] for z in cash))==[0,1,3,7] and cash[-1][3]==gate
          and cash[-1][8]==(19|1<<gate) and cash[-1][9]==0,"Fehler am Zifferblatt oder falsche Wahl")
    viewer=[m for z,m in zip(zones,motion) if z[4]==9]
    check(len(viewer)>=14 and len({m[4:6] for m in viewer})==1 and {m[2]&15 for m in viewer}>={1,2,8},
          "Streifen fehlen oder der Spieler bewegt sich am Wachbild")
    check(zones[-2][6]==(1<<len(sheets))-1 and zones[-2][10]==(1<<len(tracks))-1,
          "Unvollständige Quellen im Spiel")
    print(f"{len(sheets)} Abzüge pixelgenau, {len(tracks)} vollständige Klangfolgen mit korrekter Prüfsumme")
