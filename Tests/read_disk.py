"""Strict independent FAT12 reader for the release disk."""
from measure import check


def extract(image):
    def number(pos, length=2):
        return int.from_bytes(image[pos:pos+length], "little")
    check(len(image)==1474560 and number(510)==0xaa55, "Format oder Bootsignatur")
    sector, per_cluster, reserved = number(11),image[13],number(14)
    copies, slots, sectors, fat_length = image[16],number(17),number(19),number(22)
    check((sector,per_cluster,reserved,copies,slots,sectors,fat_length)==(512,1,1,2,224,2880,9),"Geometrie")
    check(number(24)==18 and number(26)==2 and number(28,4)==0 and number(32,4)==0,"Falsches Medium")
    check(image[21] == 0xf0 and image[38] == 0x29 and image[54:62] == b"FAT12   ", "Medium oder Dateisystem")
    first = reserved*sector
    size = fat_length*sector
    fat = image[first:first+size]
    check(fat==image[first+size:first+2*size] and fat[:3]==b"\xf0\xff\xff","FAT-Kopien")
    root = first+copies*size
    start = root+((slots*32+sector-1)//sector)*sector
    clusters = (len(image)-start)//(per_cluster*sector)
    check(clusters == 2847, "Falsche Kapazität")
    def link(cluster):
        idx = cluster + cluster//2
        value = int.from_bytes(fat[idx:idx+2],"little")
        return (value >> (4*(cluster&1))) & 4095
    contents = []
    fragments = {}
    expected = checksum = None
    label = None
    for at in range(root,root+slots*32,32):
        entry = image[at:at+32]
        if entry[0]==0:
            break
        check(entry[0] != 229, "Gelöschter Eintrag")
        if entry[11]==8:
            check(label is None and not fragments and not contents and not any(entry[26:]),
                  "Ungültige Datenträgerbezeichnung")
            label = entry[0:11]
            continue
        if entry[11]==15:
            n = entry[0]&63
            check(not contents and not entry[0]&128 and entry[12] == 0 and number(at+26) == 0,
                  "Ungültiger Langnameneintrag")
            if entry[0]&64:
                check(expected is None and n == 2, "Ungültiger Langnamenanfang")
                expected=n
                checksum=entry[13]
            check(n>0 and expected==n and entry[13]==checksum, "Langname ungültig")
            fragments[n]=entry[1:11]+entry[14:26]+entry[28:32]
            expected -= 1
            continue
        check(expected==0 and entry[11]==32 and entry[:11]==b"FLOPPY~1EXE", "Unerwarteter Dateieintrag")
        value=0
        for c in entry[:11]:
            value=((value*128 | value//2)+c)%256
        check(value==checksum, "Prüfsumme des Kurznamens")
        name, end, padding = b"".join(fragments[k] for k in sorted(fragments)).decode("utf-16le").partition("\0")
        check(end and not padding.strip("\uffff") and number(at+20) == 0, "Ungültiger Verzeichniseintrag")
        check(name=="FloppyHorror.exe","Falscher Langname")
        length=number(at+28,4)
        cluster=number(at+26)
        used=set()
        buf=bytearray()
        while cluster<0xff8:
            check(2<=cluster<clusters+2 and cluster not in used, "Defekte Clusterkette")
            used.add(cluster)
            pos=start+(cluster-2)*sector*per_cluster
            buf.extend(image[pos:pos+sector*per_cluster])
            cluster=link(cluster)
        check(0 < length <= len(buf) and len(buf)-length < sector*per_cluster, "Kettenlänge")
        check(used=={c for c in range(2,clusters+2) if link(c)!=0},"Verwaiste Cluster")
        contents.append((name,bytes(buf[:length])))
    check(label==image[43:54]==b"FLOPPY HORR" and len(contents)==1,"Gewünschte Einzeldatei fehlt")
    return contents[0]
