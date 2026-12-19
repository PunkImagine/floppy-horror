"""Build the game's source artwork and physical sound tracks as MASM data."""
from pathlib import Path
import hashlib
import importlib
import os
import struct
import time
import wave
import zlib

import numpy as np
from codec import encode_print,decode_print,encode_sound,decode_sound,self_test
from printshop import ROOT,OUT

PRINTS=("negative","switchboard")
SOUNDS=("claim","ringer")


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
    if not np.array_equal(ix,p.indices) or not np.array_equal(pal,p.pal):
        raise ValueError("Bild weicht nach dem Rücklesen ab")
    png(folder/"proof.png",p.rgb())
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
        h.update((ROOT/src).read_bytes())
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


def main():
    self_test()
    prints=[item(p,draw,("Content/printshop.py","Source/type.inc",f"Content/{p}.py")) for p in PRINTS]
    cues=[item(p,sound,("Content/resonance.py",)) for p in SOUNDS]
    print("Bilddaten",emit("prints.inc",prints),"Klangdaten",emit("trackdata.inc",cues))


if __name__=="__main__":
    main()
