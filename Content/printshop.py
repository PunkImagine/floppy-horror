"""Two-ink scratchboard drawing on a damp paper substrate. No source images."""
from pathlib import Path
import math
import numpy as np

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "Build" / "press"
W,H = 384,256
glyphs = [[int(v) for v in line[3:].split(";")[0].split(",")]
          for line in (ROOT/"Source/type.inc").read_text().split(".data?")[0].splitlines()
          if line.startswith("db ")]


def ramp(stops,n):
    stops = [bytes.fromhex(c) for c in stops]
    x = np.linspace(0,len(stops)-1,n)
    return np.array([np.interp(x,np.arange(len(stops)),v)
                     for v in zip(*stops)]).T.round().astype(np.uint8)


def palette(cool=("03080c","142d37","376f72","80b4a1","fff2c5"),
            warm=("1b1018","6f2522","cb4432","f09546","ffe590")):
    return np.vstack([ramp(cool,18),ramp(warm,14)])


def cloud(rng,sz,dx,dy):
    h,w=sz
    a = rng.standard_normal((h//dy+2,w//dx+2),dtype=np.float32)
    x,y = np.arange(w,dtype=np.float32)/dx, np.arange(h,dtype=np.float32)/dy
    u,v=x.astype(int),y.astype(int)
    s,t = (x-u).astype("f"),(y-v).astype("f")[:,None]
    s,t = s*s*(3-2*s),t*t*(3-2*t)
    b = a[:,u]+(a[:,u+1]-a[:,u])*s
    return b[v]+(b[v+1]-b[v])*t


class Press:
    def __init__(self,seed,colors=None,scale=4):
        self.rng = np.random.default_rng(seed)
        self.s = scale
        self.captions = []
        self.v = np.zeros((H*scale,W*scale),dtype=np.float32)
        self.hot = np.zeros_like(self.v)
        self.pal = palette() if colors is None else colors
        self.x = ((np.arange(W*scale,dtype="f")+.5)/scale)[None,:]
        self.y = ((np.arange(H*scale,dtype="f")+.5)/scale)[:,None]

    def paint(self,box,mask,value,warm):
        lo,hi,le,ri = box
        a=self.v[lo:hi,le:ri]
        b=self.hot[lo:hi,le:ri]
        if mask is None:
            a[:]=value
            b[:]=warm
        else:
            a[mask]=value
            b[mask]=warm

    def bounds(self,x0,y0,x1,y1):
        left=max(0,round(x0*self.s))
        right=max(left,min(round(x1*self.s),W*self.s))
        top=max(0,round(y0*self.s))
        bottom=max(top,min(round(y1*self.s),H*self.s))
        return top,bottom,left,right

    def rect(self,x0,y0,x1,y1,value,warm=False):
        self.paint(self.bounds(x0,y0,x1,y1),None,value,warm)

    def oval(self,x,y,rx,ry,value,warm=False):
        t,b,l,r=box=self.bounds(x-rx,y-ry,x+rx,y+ry)
        self.paint(box,((self.x[:,l:r]-x)/rx)**2+((self.y[t:b]-y)/ry)**2<=1,value,warm)

    def line(self,x0,y0,x1,y1,width,value,warm=False):
        w=width*.5
        a,b=x1-x0,y1-y0
        t,h,l,r=box=self.bounds(min(x0,x1)-w,min(y0,y1)-w,max(x0,x1)+w,max(y0,y1)+w)
        x,y=self.x[:,l:r]-x0,self.y[t:h]-y0
        u=np.clip((x*a+y*b)/max(.0001,a*a+b*b),0,1)
        self.paint(box,(x-a*u)**2+(y-b*u)**2<=w*w,value,warm)

    def path(self,points,width,value,warm=False):
        for a,b in zip(points,points[1:]):
            self.line(*a,*b,width,value,warm)

    def poly(self,points,value,warm=False):
        xs,ys=zip(*points)
        t,b,l,r=box=self.bounds(min(xs),min(ys),max(xs),max(ys))
        inside=np.zeros((b-t,r-l),bool)
        x,y=self.x[:,l:r],self.y[t:b]
        for (xa,ya),(xb,yb) in zip(points,points[1:]+points[:1]):
            if ya==yb:
                continue
            inside ^= ((y>=ya)!=(y>=yb)) & (x<xa+(y-ya)*((xb-xa)/(yb-ya)))
        self.paint(box,inside,value,warm)

    def word(self,caption,x,y,sx,sy,value,warm=False,space=1):
        right=x+((len(caption)-1)*(5+space)+5)*sx
        base=y+7*sy
        if not (0<=x<right<=W and 0<=y<base<=H):
            raise ValueError(f"Text außerhalb des Abzugs: {caption}")
        for old,a,b,c,d in self.captions:
            if max(a,x)<min(c,right) and max(b,y)<min(d,base):
                raise ValueError(f"Überlagerte Aufschrift: {old} / {caption}")
        self.captions.append((caption,x,y,right,base))
        for i,ch in enumerate(caption):
            px=x+i*(space+5)*sx
            for row,pattern in enumerate(glyphs[ord(ch)-32]):
                for col in range(5):
                    if pattern&(16>>col):
                        self.rect(px+col*sx,y+row*sy,px+(col+1)*sx,y+(row+1)*sy,value,warm)

    def arc(self,x,y,r,start,end,w,val,warm=False):
        self.path([(x+r*math.cos(a),y+r*math.sin(a))
                   for a in np.linspace(start,end,1+max(8,int(r*abs(end-start))))],w,val,warm)

    def develop(self):
        # Wet ink migrates preferentially along the paper fibres. Solve the
        # two plates at subpixel resolution before combining them on the page.
        rng,shape,s=self.rng,self.v.shape,self.s
        grain = cloud(rng,shape,7*s,13*s)
        fibre = cloud(rng,shape,3*s,2)
        paper = rng.standard_normal(shape,dtype=np.float32)
        pulp = cloud(rng,shape,2,7*s)
        resist = .65*paper+.6*fibre+.4*grain+.5*pulp
        stain = cloud(rng,shape,28*s,33*s)
        spread = np.clip(.093+.034*resist,0,.165)
        plates=[]
        for plate in (self.v,self.hot):
            layer=plate.copy()
            for step in range(18):
                delta = ((layer[:-2,1:-1]+layer[2:,1:-1])*.74+
                         (layer[1:-1,:-2]+layer[1:-1,2:])*1.26-4*layer[1:-1,1:-1])
                layer[1:-1,1:-1]+=delta*spread[1:-1,1:-1]
            plates.append(.67*layer+.33*plate)
        v,hot=plates
        patina=np.abs(grain+.7*stain)
        v += (.032*stain+.02*grain+.047*fibre+.021*pulp+.042*paper)*(.65+.4*v)
        v += np.where(resist>2.65,.37,-.012)*np.minimum(1,patina)
        v -= np.maximum(0,(patina-1.6)*.094)
        v = np.clip(v,0,1)
        # Etching screens follow the fibres, independent of the drawing.
        ribs=np.sin(self.x*3.1+self.y*.95+.42*grain)
        v += (np.abs(ribs)-.6366)*v*(1-v)*.43
        def reduce(a):
            return a.reshape(H,s,W,s).mean(axis=(1,3))
        v,hot=reduce(v),reduce(hot)
        is_red=hot>.5
        self.indices=np.where(is_red,18+np.rint(v*13),np.rint(v*17)).astype(np.uint8)
        return self.indices

    def rgb(self):
        return self.pal[self.indices]
