"""Seamless, eroded reliefs. Work in a periodic domain three times the
linear output size. Bake horizon shadows, diffuse bounce and two pigments.
The surfaces wrap at the edges, including during deposition and lighting."""
import numpy as np
from printshop import ramp

N=768
Y,X=np.mgrid[:N,:N].astype("f")/3
TAU=np.float32(np.pi*2)


def sat(x):
    return np.clip(x,0,1)


def noise(rng,dx,dy=None):
    """Band-limited toroidal height field with anisotropic correlation."""
    if dy is None:
        dy=dx
    white=rng.standard_normal((N,N),dtype="f")
    uv=np.fft.rfft2(white)
    b=np.fft.fftfreq(N)*3*dy
    a=np.fft.rfftfreq(N)*3*dx
    uv*=np.exp(-5.3*(a[None,:]**2+b[:,None]**2))
    image=np.fft.irfft2(uv,s=(N,N)).astype("f")
    return (image-image.mean())/image.std()


def sample(field,x,y):
    i,j=np.floor(x).astype(np.int32),np.floor(y).astype(np.int32)
    u,v=x-i,y-j
    return ((1-v)*((1-u)*field[j%N,i%N]+u*field[j%N,(i+1)%N])
            +v*((1-u)*field[(j+1)%N,i%N]+u*field[(j+1)%N,(i+1)%N])).astype("f")


def oxide(rng,source,water,cycles):
    """Water carries dissolved metal downwards through channels. A pit
    traps water and accelerates the advance of the corrosion front."""
    metal=sat(source)
    scale=np.zeros_like(metal)
    drops=sat(water)
    pores=noise(rng,1.3,1)
    grain=noise(rng,3,8)
    absorb=.0074+.011*sat(.41*grain+.51*pores+.35)
    for it in range(cycles):
        above=np.roll(drops,1,axis=0)
        flow=.58*above+.21*(np.roll(above,1,axis=1)+np.roll(above,-1,axis=1))
        drops=sat(.10*sat(water)+.38*flow+.50*drops+.038*metal)
        edge=(np.roll(metal,1,axis=0)+np.roll(metal,-1,axis=0)
              +np.roll(metal,1,axis=1)+np.roll(metal,-1,axis=1))*.25
        etch=drops*absorb*(.22+3.1*sat(edge+.047*pores))
        metal=sat(metal+etch*(1-metal)+.12*(edge-metal))
        scale=.962*scale+.038*drops*(1-metal)
    return metal,scale


def shade(height):
    """Fourteen azimuths, grazing to near-normal, with a much closer key."""
    h=height.astype("f")
    dx=1.5*(np.roll(h,1,axis=1)-np.roll(h,-1,axis=1))
    dy=1.5*(np.roll(h,1,axis=0)-np.roll(h,-1,axis=0))
    norm=1/np.sqrt(dx*dx+dy*dy+1)
    key=(-.31*dx-.74*dy+.6)*norm
    ao=np.zeros_like(h)
    for phi in np.arange(14)*TAU/14:
        vx,vy=np.cos(phi),np.sin(phi)
        top=np.zeros_like(h)
        for k in (1,2,4,7,10,15,22,33,49,74,111):
            dh=np.roll(h,(-round(vy*k),-round(vx*k)),axis=(0,1))-h
            np.maximum(top,(dh-.027)*np.float32(3/k),out=top)
        ao+=top/np.sqrt(1+top*top)
    ao=1-ao/14
    shine=np.maximum(0,(.96-.19*dx-.21*dy)*norm)**24
    return .58*ao+.73*key+.35*shine


def average(image):
    return image.reshape(256,3,256,3).mean(axis=(1,3))


def finish(height,albedo,red,mix,stops,warm):
    # Quantize by pigment, retaining the relative order of adjacent shades
    # for the same median predictor used by the contact sheets.
    lit=average(sat(shade(height)*albedo))
    wet=average(sat(red))
    alt=wet>.50
    lit=sat(lit+.075*(.5-abs(.5-wet)))
    ix=np.where(alt,mix+np.rint(lit*(31-mix)),np.rint(lit*(mix-1)))
    colors=np.vstack((ramp(stops,mix),ramp(warm,32-mix)))
    return ix.astype(np.uint8),colors


def vitreous():
    # Vitreous green enamel over rusted steel. Ring washers draw salt
    # from the metal below the glaze. The stamped ribs hold rainwater.
    rng=np.random.default_rng(8149)
    micro=noise(rng,.68)
    scale=noise(rng,5)
    patch=noise(rng,36)
    wash=noise(rng,5.7,64)
    x=X+.37*scale+.14*micro
    y=Y+.27*scale
    edge=np.minimum(abs((x+128)%256-128),abs((y+64)%128-64))
    d=np.hypot(abs((x+128)%256-128)-13,abs((y+64)%128-64)-13)
    rib=np.maximum(abs((x+128)%256-128)-25,0)
    box=np.minimum(rib,abs((y+64)%128-64)-23)
    pit=scale+.23*micro+.96*patch+.56*wash-2.67+2.6*sat((3-edge)*.52)+2*sat(8-d)
    rain=.21+wash*.19+.16*scale+sat(.7-.067*d)
    rust,deposits=oxide(rng,pit,rain,121)
    exposed=sat((rust+.052*micro-.56)*6.7)
    ridge=np.exp(-((box-4)*.50)**2)
    height=.25*patch+.054*scale+.066*micro+sat(edge/3)*1.3+.64*ridge
    height+=1.3*sat(8-d)+1.2*sat(5-d)+.41*sat(5-d)*np.cos(d*.59)
    height-=.72*exposed+.49*sat(5-d)*sat(1-abs((y+x+1)%13-6.5))
    height+=.14*deposits+.16*exposed*micro
    coat=.58+.049*patch+.017*wash+.022*scale+.067*ridge+.19*sat(8-d)
    coat-=.27*deposits+.31*sat(1.43-edge)
    coat=coat*(1-exposed)+exposed*(.52+.08*patch+.053*scale+.066*micro)
    return finish(height,coat,exposed,20,("08151a","154047","28656a","5fa49c","c2e8c1"),
                  ("221510","572616","b55726","f4be67"))


def baffle():
    # Honeycomb perforations pressed through compressed wood fibre.
    rng=np.random.default_rng(4501)
    crack=noise(rng,1.1,13)
    stain=noise(rng,12,42)
    fibre=noise(rng,.42,3.8)
    grit=noise(rng,.61)
    pit,salt=oxide(rng,.3*crack+.82*stain+grit*.31-1.6,.34*stain+.2,76)
    x=X+.26*noise(rng,10,18)+.05*grit
    y=Y+.13*noise(rng,23,11)
    row=np.floor((y+4)/8)
    dx=(x+4+4*(row%2))%8-4
    dy=(y+4)%8-4
    d=np.hypot(dx,dy)+.085*grit
    band=np.abs((x+64)%128-64)
    hole=sat((3.21-d)*1.6)*sat(band-7)
    recess=sat(1.52-band)
    h=.089*fibre+.08*grit+stain*.37-.6*salt
    h+=.36*np.exp(-((d-3.25)*2)**2)*sat(band-7)
    h-=1.75*hole+recess+.35*sat((pit-.4)*6)
    pin=np.hypot(band,(y+31)%64-32)
    h+=1.8*sat(4-pin)
    pigment=sat(.13+pit+.11*crack+.047*fibre)+sat(4.5-pin)
    value=.64+.044*crack+.038*grit+.035*fibre+.049*stain
    value*=1-.76*hole-.35*recess
    return finish(h,value,pigment,19,("110e12","43282a","803c31","bd6847","ffcd84"),
                  ("061413","344642","75948a","ebe8c2"))
