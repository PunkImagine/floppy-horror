"""Copy the real CPU framebuffer to a lossless, true-colour PNG."""
from datetime import datetime
import hashlib
from pathlib import Path
import struct
import subprocess
import sys
import zlib

from check import verify_bmp
from measure import check, must_fail, PROJECT, EXE, verify_pe

PAIRS = PROJECT/"Status"/"Bildpaare"


def chunk(label, data):
    return struct.pack(">I",len(data))+label+data+struct.pack(">I",zlib.crc32(label+data))


def png(raw):
    verify_bmp(raw)
    width, height = 960,540
    scan = bytearray(height*(width*3+1))
    for y in range(height):
        row = 54 + y*width*4
        start = 1+y*(width*3+1)
        for k in range(3):
            scan[start+k:start+3*width:3] = raw[row+2-k:row+4*width:4]
    hdr = struct.pack(">2I5B",width,height,8,2,0,0,0)
    data = zlib.compress(scan,9)
    check(zlib.decompress(data)==scan, "Bilddaten beschädigt")
    return b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",hdr)+chunk(b"IDAT",data)+chunk(b"IEND",b"")


def capture(path, name, dest):
    raw = (path/(name+".bmp")).read_bytes()
    dest.write_bytes(png(raw))
    mean = sum(sum(raw[54+i::4])*v for i,v in enumerate((.0722,.7152,.2126)))/(960*540)
    return round(mean,2)


def proof(folder,flag,program):
    check((folder/"run.txt").read_text().splitlines() ==
          [flag,hashlib.sha256(program.read_bytes()).hexdigest()], "Falsche Fassung")
    rows = list(struct.iter_unpack("<8i",(folder/"path.bin").read_bytes()))
    return [(t,x,y,yaw,state) for t,_,x,y,_,yaw,_,state in rows]


def compare(ref, test):
    check(ref==test and len(test)==4, "Aufnahmen nicht am selben Ort oder Takt")


def pairs(on, off):
    v1 = EXE.with_name("FloppyHorror-v1.exe")
    raw = v1.read_bytes()
    verify_pe(raw)
    check(raw==subprocess.check_output(["git","show","v1-95kb:Release/FloppyHorror.exe"],cwd=PROJECT),
          "Original stimmt nicht mit v1-95kb überein")
    ref = PROJECT/"Build"/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    ref.mkdir()
    (ref/"run.txt").write_bytes(f"-test\n{hashlib.sha256(raw).hexdigest()}\n".encode())
    subprocess.run([v1,"-test"],cwd=ref,check=True)
    old = proof(ref,"-test",v1)
    compare(old,old)
    must_fail(lambda bad:compare(old,bad),old[::-1])
    compare(old,proof(on,"-test",EXE))
    compare(old,proof(off,"-off",EXE))
    PAIRS.mkdir(exist_ok=True)
    print("v1, Licht an, aus",ref.name,on.name,off.name)
    for name in ("stand","walk","close"):
        values = [capture(work,name,PAIRS/f"{name}-{suffix}.png")
                  for work,suffix in ((ref,"v1"),(on,"on"),(off,"off"))]
        print(name,*values)
        check(values[2]<min(values[:2]),"Kein Helligkeitsunterschied")


if __name__=="__main__":
    pairs(*(PROJECT/"Build"/p for p in sys.argv[1:]))
