"""Build the game's source artwork and physical sound tracks as MASM data."""
from pathlib import Path
import hashlib
import ast
import importlib
import os
import struct
import time
import wave
import zlib

import numpy as np
from codec import encode_print,decode_print,encode_sound,decode_sound,self_test
from printshop import ROOT,OUT,Press
from refraction import FIELDS,caustic,PHASES,SIDE

PRINTS=("negative","switchboard","exposure","circuit","tide","tow","ledger","punch","watch")
SOUNDS=("claim","ringer","radiograph","dynamo","intake","lifeline","impression","curfew","recognition")
SKINS=("vitreous","baffle","mosaic","silver","ferric","matting","sinter","dressing")


def write_wave(dest,data,rate=24000):
    with wave.open(str(dest),"wb") as w:
        w.setparams((1,2,rate,0,"NONE","not compressed"))
        w.writeframes(data.astype("<i2").tobytes())


def png(path,image):
    def chunk(name,data):
        return struct.pack(">I",len(data))+name+data+struct.pack(">I",zlib.crc32(name+data))
    h,w,_=image.shape
    header=struct.pack(">2I5B",w,h,8,2,0,0,0)
    scan=b"".join(b"\0"+row.tobytes() for row in image)
    path.write_bytes(b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",header)
                     +chunk(b"IDAT",zlib.compress(scan,9))+chunk(b"IEND",b""))


def draw(name,folder):
    p=importlib.import_module(name).print_plate()
    data=encode_print(p.indices,p.pal)
    ix,pal=decode_print(data,384,256)
    if not np.array_equal(pal[ix],p.rgb()):
        raise ValueError("Bild weicht nach dem Rücklesen ab")
    png(folder/"proof.png",p.rgb())
    return data


def skin(name,folder):
    indices,colors=getattr(importlib.import_module("relief"),name)()
    data=encode_print(indices,colors)
    ix,pal=decode_print(data,256,256)
    if not np.array_equal(colors[indices],pal[ix]):
        raise ValueError("Oberfläche weicht nach dem Rücklesen ab")
    png(folder/"proof.png",pal[ix])
    return data


def light(name,folder):
    values,palette=caustic(name)
    data=encode_print(values,palette)
    ix,pal=decode_print(data,SIDE,PHASES*SIDE)
    if not np.array_equal(palette[values],pal[ix]):
        raise ValueError("Lichtfeld weicht nach dem Rücklesen ab")
    atlas=pal[ix].reshape(4,3,SIDE,SIDE,3).transpose(0,2,1,3,4)
    png(folder/"proof.png",atlas.reshape(4*SIDE,3*SIDE,3))
    return data


def sound(name,folder):
    x=getattr(importlib.import_module("resonance"),name)()
    data=encode_sound(x)
    y=decode_sound(data)
    if len(y)!=len(x) or np.any(abs(y.astype(np.int32))>=32767) or not y.any():
        raise ValueError("Ton ist leer, übersteuert oder abgeschnitten")
    write_wave(folder/"source.wav",x)
    write_wave(folder/"proof.wav",y)
    return data


def item(name,make,sources):
    h=hashlib.sha256(np.__version__.encode())
    for src in ("Content/make.py","Content/codec.py",*sources):
        data=(ROOT/src).read_bytes()
        if src in ("Content/make.py","Content/resonance.py","Content/relief.py"):
            # A new item should not invalidate the other expensive simulations.
            # Include shared code, each item's own body and every dependency.
            code=data.decode("utf-8")
            for node in ast.parse(code).body:
                if isinstance(node,ast.FunctionDef) and node.name in SOUNDS+SKINS and node.name!=name:
                    continue
                if isinstance(node,ast.Assign) and getattr(node.targets[0],"id","") in ("PRINTS","SOUNDS","SKINS"):
                    continue
                h.update(ast.get_source_segment(code,node).encode())
        else:
            h.update(data)
    folder=OUT/name/h.hexdigest()[:16]
    folder.mkdir(exist_ok=True,parents=True)
    file=folder/"asset.bin"
    receipt=folder/"sha256.txt"
    if file.exists() and receipt.exists() and not os.getenv("FH_REMAKE"):
        result=file.read_bytes()
        if hashlib.sha256(result).hexdigest()==receipt.read_text().strip():
            return result
    t=time.perf_counter()
    result=make(name,folder)
    file.write_bytes(result)
    receipt.write_bytes((hashlib.sha256(result).hexdigest()+"\n").encode())
    print(name,len(result),"Bytes",round(time.perf_counter()-t,3),"s",flush=True)
    return result


def emit(dest,blocks):
    with (ROOT/"Build"/dest).open("w",encoding="ascii",newline="\n") as f:
        for i,blob in enumerate(blocks):
            print("; Record",i,len(blob),"bytes",file=f)
            for k in range(0,len(blob),48):
                print("db "+",".join(str(x) for x in blob[k:k+48]),file=f)
    return sum(map(len,blocks))


def check_captions():
    p=Press(0,scale=1)
    p.word("RETTUNG / BAHN 17",68,18,2.18,2.38,.98,False,1.25)
    p.word("03:15",313,21,1.54,1.6,.02)
    for x in (296,355):
        other=Press(1,scale=1)
        other.word("RETTUNG / BAHN 17",68,18,2.18,2.38,.98,False,1.25)
        try:
            other.word("03:15",x,21,1.54,1.6,.02)
        except ValueError:
            continue
        raise AssertionError("Ungültige Beschriftung angenommen")


def main():
    self_test()
    check_captions()
    prints=[item(p,draw,("Content/printshop.py","Source/type.inc",f"Content/{p}.py")) for p in PRINTS]
    cues=[item(p,sound,("Content/resonance.py",)) for p in SOUNDS]
    skins=[item(p,skin,("Content/relief.py","Content/printshop.py")) for p in SKINS]
    fields=[item(p,light,("Content/refraction.py","Content/printshop.py")) for p in FIELDS]
    print("Wasserlicht",emit("fields.inc",fields))
    print("Oberflächen",emit("skins.inc",skins))
    print("Bilddaten",emit("prints.inc",prints),"Klangdaten",emit("trackdata.inc",cues))


if __name__=="__main__":
    main()
