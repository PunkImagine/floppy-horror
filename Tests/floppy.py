"""Make a data-only 1.44 MB FAT12 disk. No OS mount or raw device access."""
from hashlib import sha256
import struct
from measure import check, must_fail, EXE, LIMIT, verify_pe
from read_disk import extract

BYTES = 1474560
VOLUME = b"FLOPPY HORR"
ALIAS = b"FLOPPY~1EXE"
LONG_NAME = "FloppyHorror.exe"
FS_DATE = (46 << 9) | (12 << 5) | 18


def directory_entry(name, attr, cluster, length):
    result = bytearray(32)
    result[:11] = name
    result[11] = attr
    struct.pack_into("<HH",result,16,FS_DATE,FS_DATE)
    struct.pack_into("<HHI",result,24,FS_DATE,cluster,length)
    return result


def long_entries():
    checksum = 0
    for b in ALIAS:
        checksum = ((checksum >> 1) + ((checksum & 1) << 7) + b) & 255
    data = (LONG_NAME+"\0").encode("utf-16le")
    data += b"\xff"*(-len(data) % 26)
    for i in reversed(range(len(data)//26)):
        part = data[i*26:(i+1)*26]
        slot = bytearray(32)
        slot[0] = (i+1) | (64 if i == len(data)//26-1 else 0)
        slot[11] = 15
        slot[13] = checksum
        slot[1:11],slot[14:26],slot[28:32] = part[:10],part[10:22],part[22:]
        yield slot


def make_disk(content):
    check(0 < len(content) <= LIMIT, "Datei passt nicht auf eine formatierte Diskette")
    out = bytearray(BYTES)
    out[:11] = b"\xeb\x3c\x90FHASM1.0"
    struct.pack_into("<HBHBHHBHHHII",out,11,512,1,1,2,224,2880,0xf0,9,18,2,0,0)
    out[38] = 0x29
    out[39:43] = sha256(content).digest()[:4]
    out[43:54] = VOLUME
    out[54:62] = b"FAT12   "
    out[62:64] = b"\xcd\x18"   # No operating system on this medium.
    out[510:512] = b"\x55\xaa"
    count = (len(content)+511)//512
    entries = [0xff0,0xfff]+list(range(3,count+2))+[0xfff]
    if len(entries) % 2:
        entries.append(0)
    fat = bytearray(4608)
    for i in range(0,len(entries),2):
        v = entries[i] | entries[i+1]<<12
        pos = (i//2)*3
        fat[pos:pos+3] = v.to_bytes(3,"little")
    out[512:5120] = fat
    out[5120:9728] = fat
    root = [directory_entry(VOLUME,8,0,0), *long_entries(),directory_entry(ALIAS,32,2,len(content))]
    out[9728:9728+32*len(root)] = b"".join(root)
    out[16896:16896+len(content)] = content
    return bytes(out)


def self_test():
    sample = b"FAT12"+bytes(range(256))*6
    disk = make_disk(sample)
    check(extract(disk) == (LONG_NAME,sample),"Testdiskette nicht lesbar")
    full = bytes(range(256))*(LIMIT//256)
    check(extract(make_disk(full))[1] == full, "Letzter Cluster fehlt")
    must_fail(make_disk,full+b"!")
    must_fail(extract,disk[:-1])
    for offset in (11,16,21,38,43,54,510,512,5120,9760,9772,9773,9786,9790,9824,9844,9850,9854):
        bad = bytearray(disk)
        bad[offset] ^= 1
        must_fail(extract,bad)
    cycle = bytearray(disk)
    cycle[515] = cycle[5123] = 2
    must_fail(extract,cycle)
    # A size change within the last cluster is valid FAT but changes the file.
    for offset in (9853, 16902):
        bad = bytearray(disk)
        bad[offset] ^= 1
        must_fail(lambda data: check(extract(data)[1] == sample,"Nutzdaten verändert"),bad)


def save():
    self_test()
    content = EXE.read_bytes()
    verify_pe(content)
    disk = make_disk(content)
    path = EXE.with_suffix(".img")
    path.write_bytes(disk)
    name, payload = extract(path.read_bytes())
    check(name == EXE.name and payload == content,"Rücklesen der EXE fehlgeschlagen")
    verify_pe(payload)
    print(f"{path.name}  {len(disk)} B  {sha256(disk).hexdigest()}")
    print(f"{name}  {len(payload)} B  {sha256(payload).hexdigest()}")


if __name__ == "__main__":
    save()
