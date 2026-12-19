"""Source formats for printed clues and mechanical voices."""
from collections import Counter
import heapq
import struct
import numpy as np


def residuals(data,stride):
    # Median edge prediction. The left sample continues across scanlines.
    out=bytearray()
    for i,c in enumerate(data):
        left=data[i-1] if i else 0
        if i>=stride+1:
            above=data[i-stride]
            gradient=above+left-data[i-stride-1]
            pred=max(min(left,above),min(max(left,above),gradient))
        else:
            pred=left
        out.append((c-pred)&31)
    return bytes(out)


def encode_print(indices,palette):
    if palette.shape!=(32,3) or indices.max()>=32 or indices.dtype!=np.uint8:
        raise ValueError("Invalid print palette")
    used,index_map=np.unique(indices,return_inverse=True)
    symbols=residuals(index_map.astype(np.uint8).tobytes(),indices.shape[1])
    palette=palette[used]
    freq=Counter(symbols)
    queue=[(n,i,i) for i,n in freq.items()]
    if len(queue)<2:
        raise ValueError("Empty artwork")
    heapq.heapify(queue)
    serial=32
    while len(queue)>1:
        a,_,left=heapq.heappop(queue)
        b,_,right=heapq.heappop(queue)
        heapq.heappush(queue,(a+b,serial,(left,right)))
        serial+=1
    codes={}
    tree=bytearray()

    def node(item,code,bits):
        if isinstance(item,int):
            codes[item]=(code,bits)
            return 128+item
        p=len(tree)
        tree.extend(b"\0\0")
        tree[p]=node(item[0],code,bits+1)
        tree[p+1]=node(item[1],code|(1<<bits),bits+1)
        return p

    node(queue[0][2],0,0)
    payload=bytearray()
    acc=count=0
    for v in symbols:
        code,n=codes[v]
        acc |= code<<count
        count+=n
        while count>=8:
            payload.append(acc&255)
            acc >>= 8
            count-=8
    if count:
        payload.append(acc)
    return bytes([len(palette)])+palette[:,::-1].tobytes()+bytes([len(tree)])+tree+payload


def decode_print(blob,width,height):
    if not blob or not 1<=blob[0]<=32 or len(blob)<2+3*blob[0]:
        raise ValueError("Missing palette")
    end=1+3*blob[0]
    pal=np.frombuffer(blob,np.uint8,offset=1,count=end-1).reshape(-1,3)[:,::-1]
    tree=blob[end+1:end+1+blob[end]]
    payload=blob[end+1+len(tree):]
    if len(tree)%2 or not (2<=len(tree)<=62):
        raise ValueError("Bad code tree")
    image=bytearray()
    ptr=0
    for i in range(width*height):
        code=0
        while code<128:
            if code>=len(tree) or ptr>=len(payload)*8:
                raise ValueError("Truncated picture")
            v=(payload[ptr//8]>>(ptr&7))&1
            code=tree[code+v]
            ptr+=1
        a=image[-1] if i else 0
        if i>width:
            b,c=image[-width],image[-width-1]
            a=sorted((a,b,a+b-c))[1]
        image.append((code+a)&31)
    if set(image)!=set(range(len(pal))):
        raise ValueError("Unused or missing colours")
    if (ptr+7)//8!=len(payload):
        raise ValueError("Unused bytes in picture")
    return np.frombuffer(image,np.uint8).reshape(height,width),pal


# One mono pair per byte. Fractional step adaptation allows a quiet tail
# after a high-energy impact without an additional gain envelope.
GAINS=(52,56,60,65,75,87,104,144)


def advance(level,step,code):
    magnitude=code&7
    delta=((2*magnitude+1)*step)>>3
    level=max(-32768,min(32767,level+(-delta if code&8 else delta)))
    step=max(8,min(24576,(step*GAINS[magnitude]+32)>>6))
    return level,step


def encode_sound(signal):
    if len(signal)%2 or len(signal)==0:
        raise ValueError("Expected pairs of mono samples")
    out=bytearray()
    level,step=0,64
    for i,target in enumerate(signal.tolist()):
        error=target-level
        code=min(7,(abs(error)*4)//step) | (8 if error<0 else 0)
        level,step=advance(level,step,code)
        if i&1:
            out.append(first|(code<<4))
        else:
            first=code
    return struct.pack("<I",len(out))+out


def decode_sound(blob):
    if len(blob)<5 or len(blob)-4!=struct.unpack_from("<I",blob)[0]:
        raise ValueError("Bad sound length")
    level,step=0,64
    samples=[]
    for pair in blob[4:]:
        for code in (pair&15,pair>>4):
            level,step=advance(level,step,code)
            samples.append(level)
    return np.array(samples,dtype="<i2")


def self_test():
    sample = np.arange(256,dtype=np.uint8).reshape((16,16))%32
    pal=np.arange(96,dtype=np.uint8).reshape((32,3))
    packed=encode_print(sample,pal)
    ix,colors=decode_print(packed,16,16)
    if not np.array_equal(ix,sample) or not np.array_equal(colors,pal):
        raise AssertionError("Print codec")
    short=sample.copy()
    short[short<20]=23
    ix,colors=decode_print(encode_print(short,pal),16,16)
    if len(colors)!=12 or not np.array_equal(colors[ix],pal[short]):
        raise AssertionError("Compact palette")
    tone=encode_sound(np.array([8,27,-10,31],dtype=np.int16))
    # Steps 64, 52, 46, 47 give deltas +8, +19, -40, +41.
    if tone[4:]!=bytes([0x10,0x3b]) or not np.array_equal(decode_sound(tone),[8,27,-13,28]):
        raise AssertionError(("Sound codec",decode_sound(tone)))
    for fn in (lambda:decode_print(packed[:-1],16,16),lambda:decode_print(packed+b"\0",16,16),
               lambda:decode_sound(tone[:-1]),lambda:encode_sound(np.zeros(7))):
        try:
            fn()
        except ValueError:
            continue
        raise AssertionError("Malformed input accepted")
