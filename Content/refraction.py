"""Forward-trace ceiling lights through the rippled covers of the surge tanks.

The ray footprint wraps in both directions. Each screen is between the lamp
and the water, so it casts a refracted shadow instead of darkening the hit.
Inputs are procedural surfaces and drawings in this file, in texel units.
"""
from math import pi
import numpy as np
from printshop import ramp

SIDE=128
PHASES=12
FIELDS=("ripples","louvres","glass","undertow")


def cover(i,x,y,phase):
    if i==0:
        # Caustics from the open surface at the mouth of the return.
        return 1
    if i==1:
        # A gantry of oblique louvres and support battens.
        slit=(x+y*.5)%32
        shadow=np.minimum(1,np.maximum(.08,(slit-9)*.69))
        return shadow*np.where((y+5)%64<4,.24,1)
    if i==2:
        # Reinforced panes. A single impact has opened one side of the
        # wire grid. Its missing triangular shards throw sharp green slivers.
        u,v=np.abs(x%32-16),np.abs(y%32-16)
        frame=np.maximum(u,v)+.065*np.minimum(u,v)**1.39
        bars=np.clip(.09+(14-frame)*1.48,.018,1.)
        wire=np.minimum(abs((x+y)%16-8),abs((x-y)%16-8))
        glass=bars*np.clip(.27+wire*.66,.27,1.)
        a,b=x-48,y-49
        r=np.hypot(a,b)
        direction=np.arctan2(b,a)
        cracks=np.sin(direction*4.5+.05*r+.24*np.sin(3*direction))
        shard=np.clip(1.05-np.abs(cracks)*r*.072,0,1)
        return np.where(r<28+8*np.sin(5*direction),.015+.97*shard,glass)
    # There is a hand spread against the other side of the final inlet.
    x=x-64-4*np.sin(phase)
    y=y-79-3*np.cos(phase)
    d=np.hypot(x*.97,y*1.1)-23
    for x0,y0,x1,y1,w in [(-14,-3,-42,-22,5),(-13,-12,-29,-52,4.6),
                          (-4,-17,-9,-66,4.5),(7,-11,15,-58,4.2),
                          (15,-4,36,-38,3.8),(0,14,-4,54,13)]:
        dx,dy=x1-x0,y1-y0
        s=np.clip(((x-x0)*dx+(y-y0)*dy)/(dx*dx+dy*dy),0.,1.)
        d=np.minimum(d,np.hypot(x-x0-dx*s,y-y0-dy*s)-w)
    return np.clip(.54+.5*d,.035,1.)


def normals(i,x,y,phase):
    rng=np.random.default_rng(814+71*i)
    sx,sy=np.zeros_like(x),np.zeros_like(y)
    for k in range(19):
        # Sum travelling, periodic components of the inlet flow. Two
        # counter-propagating swells make the bifurcating bright arcs.
        while True:
            u,v=rng.integers(-7,8,2).tolist()
            if 1<u*u+v*v<54:
                break
        if i==1:
            v=int(v*.55)+1
        length=max(1.,np.hypot(u,v))
        energy=(.142,.127,.106,.106)[i]*rng.uniform(.5,1.4)/length**.90
        speed=(1 if k%4 else -1)*(1 if length<6.1 else 2)
        slope=np.cos((x*u+y*v)*(2*pi/SIDE)+rng.uniform(-pi,pi)+phase*speed)
        sx+=slope*np.float32(u*energy/length)
        sy+=slope*np.float32(v*energy/length)
    iz=1/np.sqrt(1+sx*sx+sy*sy)
    return -sx*iz,-sy*iz,iz


def transport(i,frame,samples=6):
    n=SIDE*samples
    y,x=(np.mgrid[:n,:n].astype("f")+.5)/samples
    phase=2*pi*frame/PHASES
    nx,ny,nz=normals(i,x,y,phase)
    total=np.zeros((SIDE,SIDE))
    eta=1/1.334
    dist=(182,162,144,119)[i]
    # A finite rectangular emitter removes the singularities at ray folds.
    for a,b in [(-.007,-.004),(.007,-.004),(-.007,.004),(.007,.004)]:
        a+=.023*i
        b-=.045
        c=-np.sqrt(1-a*a-b*b)
        cos_i=-nx*a-ny*b-nz*c
        cos_t=np.sqrt(1-eta*eta*(1-cos_i*cos_i))
        swing=eta*cos_i-cos_t
        flight=-dist/(eta*c+swing*nz)
        px=x+flight*(eta*a+swing*nx)-.5
        py=y+flight*(eta*b+swing*ny)-.5
        ix=np.floor(px).astype(np.int32)
        iy=np.floor(py).astype(np.int32)
        ux=px-ix
        uy=py-iy
        incoming=cover(i,x-46*a,y-46*b,phase)*np.clip(cos_i,0,1)
        for sx,fx in ((0,1-ux),(1,ux)):
            for sy,fy in ((0,1-uy),(1,uy)):
                target=((iy+sy)%SIDE)*SIDE+(ix+sx)%SIDE
                total+=np.bincount(target.ravel(),weights=(fx*fy*incoming).ravel(),
                                   minlength=SIDE*SIDE).reshape(SIDE,SIDE)
    return total/(4*samples*samples)


def caustic(name):
    i=FIELDS.index(name)
    hits=np.vstack([transport(i,t) for t in range(PHASES)])
    if not .25<float(hits.mean())<1.035 or hits.max()<2:
        raise ValueError("Invalid flux")
    # The peak of a caustic receives more flux than the light source sends
    # to an unobstructed flat patch. Use a compressive exposure curve.
    v=1-np.exp(-np.power(hits,1.37)*.42)
    stops=(("010203","0a2737","20899c","6ae0fc"),
           ("020204","0c1a39","294992","b1b8ff"),
           ("020503","124439","46ab6c","bafaa8"),
           ("020103","342016","a84b23","ffc97a"))[i]
    return np.rint(v*31).astype(np.uint8),ramp(stops,32)
