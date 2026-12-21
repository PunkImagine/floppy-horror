"""Spend half the bytes on actual, decodable versions of the same cues.

Reads the same source records as the assembly game. A trial never touches the
release, its import files or the source cache. The audio comparison starts
with the synthesizer output, before the production differential codec.
"""
from datetime import datetime
import json
from pathlib import Path
import sys
import wave
import numpy as np
from measure import check, must_fail, PROJECT
from works import records, PRINTS, SOUNDS, SKINS, FIELDS, SIDE, PHASES
from codec import encode_sound, decode_sound, encode_print, decode_print
from make import write_wave, png


def ab_size(budget,used):
    check(0<used*2<=budget,"Halbes Budget überschritten")


def pixels(reference,trial):
    check(reference.shape==trial.shape and reference.dtype==trial.dtype==np.uint8,
          "Ungleiche Bildmaße oder Farbtiefen")
    error=np.abs(reference.astype(np.int16)-trial)
    return dict(changed=int(np.count_nonzero(error.max(axis=-1)>=12)),
                total=error.size//3,rms=round(float(np.mean(error.astype(float)**2)**.5),2))


def db(energy):
    return round(float(10*np.log10(energy+1e-20)),2)


def originals(name,payload):
    # Match the input to the installed differential record. Never take the
    # most recent directory, as other designs can have the same cue name.
    for p in (PROJECT/"Build/press"/name).glob("*/asset.bin"):
        if p.read_bytes()==payload:
            with wave.open(str(p.with_name("source.wav")),"rb") as f:
                check(f.getparams()[:3]==(1,2,24000),"Unerwartetes Ausgangsformat")
                return np.frombuffer(f.readframes(f.getnframes()),dtype="<i2")
    raise FileNotFoundError(name)


def resample_half(original):
    # The low pass ends at 6 kHz. A short raised cosine transition avoids
    # throwing ultrasonic aliases back into the new passband.
    hz=np.fft.rfftfreq(len(original),1/24000)
    gain=.5+.5*np.cos(np.clip((hz-5500)/500,0,1)*np.pi)
    mono=np.fft.irfft(np.fft.rfft(original)*gain,n=len(original))[::2]
    packed=encode_sound(np.rint(mono).clip(-32768,32767).astype("<i2"))
    # Half a record fits a two-byte count. Check it when reading the sample.
    return (len(packed)-4).to_bytes(2,"little")+packed[4:]


def reconstruct(blob):
    # Ideal band-limited interpolation favours the smaller version.
    n=int.from_bytes(blob[:2],"little")
    samples=decode_sound(n.to_bytes(4,"little")+blob[2:])
    bins=np.fft.rfft(samples)
    bins[-1]*=.5
    restored=2*np.fft.irfft(bins,n=2*len(samples))
    return np.rint(restored).clip(-32768,32767).astype("<i2")


def sound(folder,name,record):
    x=originals(name,record)
    check(encode_sound(x)==record,"Klangquelle stimmt nicht mit der EXE überein")
    packed=resample_half(x)
    ab_size(len(record),len(packed))
    trial=reconstruct(packed)
    full=decode_sound(record)
    check(len(x)==len(full)==len(trial),"Dauer des Klangs geändert")
    (folder/(name+".bin")).write_bytes(packed)
    write_wave(folder/(name+"-a.wav"),full)
    write_wave(folder/(name+"-b.wav"),trial)
    e=x.astype(float)
    ref=np.sum(e*e)
    def snr(y):
        return db(ref/np.sum((e-y)**2))
    t=np.abs(np.fft.rfft(e))**2
    return dict(name=name,bytes=len(record),half=len(packed),seconds=len(x)/24000,
                snr=snr(full),trial_snr=snr(trial),upper=db(t[len(t)//2:].sum()/t.sum()))


def reduced(ix,pal,width,height):
    # Area filter each plane separately so no phase leaks into another.
    def shrink(src,target,axis):
        values=src.swapaxes(0,axis)
        if len(values)==target:
            return src
        edges=np.linspace(0,len(values),target+1)
        whole=edges.astype(int)
        frac=(edges-whole).reshape((-1,)+(1,)*(src.ndim-1))
        summed=np.zeros((len(values)+1,)+values.shape[1:],dtype=np.float32)
        np.cumsum(values,axis=0,out=summed[1:])
        sampled=summed[whole]+frac*values[whole.clip(max=len(values)-1)]
        return (np.diff(sampled,axis=0)*(target/len(values))).swapaxes(0,axis)
    blurred=shrink(shrink(pal[ix],width,2),height,1).astype(np.float32)
    return match(blurred,pal)


def match(blurred,pal):
    result=np.empty(blurred.shape[:-1],dtype=np.uint8)
    distance=np.full(result.shape,np.inf,dtype=np.float32)
    for i,rgb in enumerate(pal):
        delta=((blurred-rgb)**2).sum(axis=-1)
        result[delta<distance]=i
        np.minimum(distance,delta,out=distance)
    return result


def expand(rgb,w,h):
    def linear(data,n,axis):
        src=data.swapaxes(0,axis)
        pos=np.clip((np.arange(n)+.5)*len(src)/n-.5,0,len(src)-1)
        low=pos.astype(int)
        frac=(pos-low).reshape((-1,)+(1,)*(src.ndim-1))
        return (src[low]*(1-frac)+src[np.ceil(pos).astype(int)]*frac).swapaxes(0,axis)
    return linear(linear(rgb,w,2),h,1).astype(np.float32)


def pack(values,pal):
    full=np.zeros((32,3),np.uint8)
    full[:len(pal)]=pal
    return encode_print(values.reshape(-1,values.shape[2]),full)


def alternatives(record,w,h,planes):
    ix,pal=decode_print(record,w,h*planes)
    ix=ix.reshape(planes,h,w)
    original=pal[ix]
    # Compare sacrificing resolution with sacrificing colours. The same
    # prediction and tree format is used in both cases. Prefer lower error.
    start,end=2,w
    candidates=[]
    tested=set()
    while start<=end:
        width=(start+end)//2
        tested.add(width)
        height=round(width*h/w)
        reduced_ix=reduced(ix,pal,width,height)
        trial=pack(reduced_ix,pal)
        if len(trial)*2<=len(record):
            candidates.append((trial,width,height))
            start=width+1
        else:
            end=width-1
    # The encoded length is not strictly monotone near sample-grid alignments.
    # Inspect the adjacent sizes when there is still room in the budget.
    trial,width,height=candidates[-1]
    if len(trial)*2<len(record)*.97:
        for i in range(width+1,min(w,round(width*1.08))+1):
            if i in tested:
                continue
            j=round(i*h/w)
            trial=pack(reduced(ix,pal,i,j),pal)
            if len(trial)*2<=len(record):
                candidates.append((trial,i,j))
    # Merge colours with the smallest increase in weighted squared error.
    hist=np.bincount(ix.ravel(),minlength=len(pal)).astype(float)
    means=pal.astype(float)
    remap=np.arange(len(pal),dtype=np.uint8)
    variants={}
    while len(means)>2:
        delta=((means[:,None]-means)**2).sum(axis=-1)
        cost=delta/(1/hist[:,None]+1/hist)
        cost[np.tril_indices(len(means))]=np.inf
        a,b=np.unravel_index(cost.argmin(),cost.shape)
        means[a]=(means[a]*hist[a]+means[b]*hist[b])/(hist[a]+hist[b])
        hist[a]+=hist[b]
        means=np.delete(means,b,axis=0)
        hist=np.delete(hist,b)
        remap[remap==b]=a
        remap[remap>b]-=1
        variants[len(means)]=(remap.copy(),np.rint(means).astype(np.uint8))
    # One bit per point is the lower bound of this particular prefix code.
    if ix.size<=len(record)*4:
        start,end=2,len(pal)-1
        while start<=end:
            n=(start+end)//2
            lut,colors=variants[n]
            trial=pack(lut[ix],colors)
            if len(trial)*2<=len(record):
                candidates.append((trial,w,h))
                start=n+1
            else:
                end=n-1
    for packed,width,height in candidates:
        if width<w and width<max(c[1] for c in candidates if c[1]<w)*.975:
            continue
        ab_size(len(record),len(packed))
        decoded,colors=decode_print(packed,width,height*planes)
        decoded=decoded.reshape(planes,height,width)
        # Match the nearest-texel expansion in the renderer.
        u=(np.arange(w)*2+1)*width//(2*w)
        v=(np.arange(h)*2+1)*height//(2*h)
        enlarged=decoded[:,v[:,None],u]
        trial=colors[enlarged]
        score=pixels(original,trial)
        yield (score["rms"],-len(packed)),packed,width,height,original,trial,enlarged,colors,dict(score,filter="nearest")
        if width==w:
            continue
        smooth=match(expand(colors[decoded],w,h),colors)
        trial=colors[smooth]
        score=pixels(original,trial)
        yield (score["rms"],-len(packed)),packed,width,height,original,trial,smooth,colors,dict(score,filter="linear")


def compare_image(folder,name,record,w,h,planes):
    _,packed,width,height,full,trial,ix,colors,score=min(alternatives(record,w,h,planes),key=lambda c:c[0])
    (folder/(name+".bin")).write_bytes(packed)
    # A test build can load the same decoded points at native dimensions.
    # This transport copy is only used for the side-by-side renderer trial.
    expanded=pack(ix,colors)
    (folder/(name+".native")).write_bytes(expanded)
    decoded,pal=decode_print(expanded,w,h*planes)
    check(np.array_equal(pal[decoded].reshape(full.shape),trial),"Abweichung im Vergleichsbild")
    def tile(rgb):
        if planes==1:
            return rgb[0]
        return rgb.reshape(4,3,h,w,3).transpose(0,2,1,3,4).reshape(4*h,3*w,3)
    png(folder/(name+".png"),np.concatenate([tile(full),tile(trial)],axis=1))
    return dict(name=name,bytes=len(record),half=len(packed),width=width,height=height,
                colors=len(colors),planes=planes,**score)


IMAGES=(("prints",PRINTS,384,256,1),("skins",SKINS,256,256,1),
        ("fields",FIELDS,SIDE,SIDE,PHASES))


def self_test():
    ab_size(100,50)
    for n in (51,0):
        must_fail(lambda bad:ab_size(100,bad),n)
    sample=np.array([[[0,5,0],[10,10,10]]],dtype=np.uint8)
    check(pixels(sample,sample)["rms"]==0 and pixels(sample,255-sample)["changed"]==2,
          "Vergleich übersieht Farbwechsel")
    must_fail(lambda bad:pixels(sample,bad),sample[:,:1])
    layers=np.zeros((2,12,16),dtype=np.uint8)
    layers[1]=1
    small=reduced(layers,np.array([[7,70,70],[80,20,20]],np.uint8),7,5)
    check(not small[0].any() and small[1].all(),"Benachbarte Phasen vermischt")
    time=np.arange(24000)/24000
    tone=np.rint(5000*(np.sin(2*np.pi*440*time)+np.sin(2*np.pi*8000*time))).astype("<i2")
    blob=resample_half(tone)
    ab_size(len(encode_sound(tone)),len(blob))
    spectrum=np.abs(np.fft.rfft(reconstruct(blob)))
    check(spectrum[440]>1e7 and spectrum[8000]<1000,"Falscher Frequenzbereich")
    must_fail(reconstruct,blob[:-1])


SCENES=({"vitreous":"shaft","baffle":"chart-room","silver":"reflection","matting":"hauled",
         "louvres":"ford0","glass":"ford1","undertow":"ford2"},
        {"mosaic":"patient","ferric":"fuse","sinter":"ford0"},
        {"dressing":"curtain","ripples":"breaker"})


def isolate(seen,scene,target):
    active={n for n in scene if seen.get(n,0)}
    check(active=={target} and seen[target]>6600,"Überlagerte oder fehlende Vergleichsfläche "+target)


def renderer(folder,reference,scene):
    """Run the same input on the decoded B images and the 12 kHz tracks."""
    import subprocess
    from make import emit
    from measure import verify_pe
    from works import checksum, printed, heard, ZONE
    import struct
    chosen=scene or dict(zip(PRINTS,PRINTS))
    sample={"a":9000,"b":10000,"c":10423}
    isolate(sample,{"a","x"},"a")
    must_fail(lambda bad:isolate(sample,bad,"a"),{"a","c"})
    must_fail(lambda bad:isolate(sample,bad,"a"),{"x"})
    if scene:
        item=struct.Struct("<2I32s12I")
        coverage={row[2].split(b"\0")[0].decode("ascii")[:-4]:dict(zip(SKINS+FIELDS,row[3:]))
                  for row in item.iter_unpack((reference/"visible.bin").read_bytes())}
        for target,name in scene.items():
            isolate(coverage[name],scene,target)
    out=PROJECT/"Build"/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    out.mkdir()
    print("Zweiter Spielweg",out.name,flush=True)
    for group,names,*_ in IMAGES:
        blocks=records(PROJECT/"Build"/(group+".inc"))
        emit(out/(group+".inc"),[(folder/(n+".native")).read_bytes() if n in chosen else record
                                 for n,record in zip(names,blocks,strict=True)])
    tapes=[(folder/(name+".bin")).read_bytes() for name in SOUNDS]
    emit(out/"trackdata.inc",tapes)
    subprocess.run(["cmd.exe","/d","/c",r"..\..\Tests\contrast.bat"],cwd=out,check=True)
    verify_pe((out/"contrast.exe").read_bytes())
    subprocess.run([out/"contrast.exe","-finish"],cwd=out,check=True)
    for filename in ("motion.bin","path.bin","visible.bin","events.bin"):
        check((out/filename).read_bytes()==(reference/filename).read_bytes(),
              "Anderer Weg im zweiten Lauf bei "+filename)
    for name,block in zip(PRINTS,records(out/"prints.inc"),strict=True):
        indices,colors=decode_print(block,384,256)
        printed(colors[indices],bitmap(out,name)[14:526,96:864])
    expected=[checksum(decode_sound(int.from_bytes(tape[:2],"little").to_bytes(4,"little")
                                    +tape[2:])) for tape in tapes]
    hashes=[None]*len(tapes)
    for z in ZONE.iter_unpack((out/"zones.bin").read_bytes()):
        if z[10]&(1<<z[12]):
            hashes[z[12]]=z[11]
    heard(expected,hashes)
    capture=dict(original=reference.name,trial=folder.name,frames={})
    for target,name in chosen.items():
        band=slice(82,417) if scene else slice(None)
        left=bitmap(reference,name)[band]
        right=bitmap(out,name)[band]
        score=pixels(left,right)
        check(score["changed"],"Keine Änderung im Vergleichsbild "+name)
        capture["frames"][target]=dict(image=name,**score)
        print(target,name,score["changed"],"Bildpunkte",flush=True)
    (out/"compare.json").write_text(json.dumps(capture,indent=2)+"\n",encoding="utf-8",newline="\n")


def bitmap(folder,name):
    return np.frombuffer((folder/(name+".bmp")).read_bytes(),np.uint8,
                         offset=54).reshape(540,960,4)[:,:,2::-1]


def main(pilot):
    self_test()
    folder=PROJECT/"Build"/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    folder.mkdir()
    print("Vergleich",folder.name,flush=True)
    results=[]
    def save(row):
        print(row,flush=True)
        results.append(row)
        (folder/"sizes.json").write_text(json.dumps(results,indent=2)+"\n",encoding="utf-8",newline="\n")
    for group,names,w,h,n in IMAGES:
        blocks=records(PROJECT/"Build"/(group+".inc"))
        for name,record in zip(names,blocks,strict=True):
            save(compare_image(folder,name,record,w,h,n))
            if pilot:
                break
    for name,payload in zip(SOUNDS,records(PROJECT/"Build/trackdata.inc"),strict=True):
        save(sound(folder,name,payload))
        if pilot:
            break
    check(len(results)==(4 if pilot else 30),"Unvollständiger Vergleich")
    return folder


if __name__=="__main__":
    args=sys.argv[1:]
    if args and args[0]=="--render":
        check(len(args)==2,"Name des Referenzlaufs fehlt")
        ref=(PROJECT/"Build"/args[1]).resolve()
        check(ref.parent==PROJECT/"Build" and (ref/"run.txt").read_bytes().startswith(b"-finish\n"),
              "Kein vollständiger Referenzweg")
        folder=main(False)
        for scene in (*SCENES,None):
            renderer(folder,ref,scene)
    else:
        check(args in ([],["--pilot"]),"Unbekannter Vergleich")
        main(bool(args))
