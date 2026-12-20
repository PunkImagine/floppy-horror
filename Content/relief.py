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


def mosaic():
    # Individually bedded tesserae form a two-colour wave. Missing pieces
    # reveal the porous concrete below, not another tile.
    rng=np.random.default_rng(16777)
    cloud=noise(rng,18)
    chip=noise(rng,2)
    pits=noise(rng,.45)
    lime,scale=oxide(rng,cloud+.36*chip-2.08,.38+.13*chip,98)
    x=X+.20*chip+.62*noise(rng,21)
    y=Y+.19*chip+.47*noise(rng,29)
    tx=np.floor(x/16).astype('i')%16
    ty=np.floor(y/16).astype('i')%16
    def tile():
        return rng.random((16,16)).astype('f')[ty,tx]
    u=x%16-8
    v=y%16-8
    tilt=(tile()-.5)*.11
    a,b=abs(u+v*tilt),abs(v-u*tilt)
    dist=np.maximum(np.maximum(a,b),.72*(a+b)-2.5)
    active=tile()>.037
    gap=sat((7.45-dist+.11*pits-.74*lime)*2)*active
    z=.19*chip+.17*pits+.43*cloud
    bed=1.94+tile()*.8-.0042*(u*u+v*v)+.16*chip+.021*pits+cloud*.45
    h=z*(1-gap)+gap*(bed-.14*lime)
    # A wave crests twice on each band.
    curve=(ty+np.rint(np.sin((tx+.5)*TAU/8)*1.5))%8
    light=(curve<=1)|(curve==5)
    gleam=.061+tile()*.11
    ink=.52+.19*tile()+.047*cloud+.13*(curve==3)+gleam*sat(1-abs(u+v+6))
    value=(1-gap)*(.42+.16*pits+.095*chip)+gap*(ink-.4*lime-.14*scale)
    return finish(h,value,(light*gap+1-gap)*sat(2.5-2*lime),18,
                  ("03172a","083754","177c95","48bdb1","adf9d1"),
                  ("161925","2f484b","818b7d","d7d4a9","ffefbb"))


def silver():
    # Mercury has separated along several impact rays. The reflected
    # scene will show through the dark centre, clouded below the crust.
    rng=np.random.default_rng(6735)
    stain=noise(rng,18)
    flow=noise(rng,4,50)
    craze=noise(rng,2)
    dust=noise(rng,.47)
    y=Y+.36*craze+.16*dust
    x=X+.65*craze+.12*dust
    seam=np.minimum(abs((x+128)%256-128),abs((y+128)%256-128))
    pit=.48*stain+1.93*sat((40-seam)/40)+.26*flow+.22*craze+.07*dust-1.86
    salt,bleed=oxide(rng,pit,.16+.39*sat(1-seam/58)+.063*flow,163)
    broken=sat(3.1*salt-.44+.2*dust)
    arcs=np.zeros_like(Y)
    for ox,oy in ((32,39),(207,241)):
        u,v=x-ox,y-oy
        for a in range(13):
            phi=TAU*(a+rng.random()*.54)/13
            d=u*np.cos(phi)+v*np.sin(phi)
            offset=abs(u*np.sin(phi)-v*np.cos(phi)+np.sin(d/12)*1.71)
            ray=sat(1.13-1.75*offset)*sat(d)*sat(rng.uniform(32,112)-d)
            arcs=np.maximum(arcs,ray)
    h=.059*stain+.043*flow+.024*dust+broken*(.4*craze+.18*dust)+.3*arcs
    value=.19+.048*stain+.019*craze+.021*flow+.17*bleed+.51*arcs
    value+=broken*(.39+.08*craze-.06*flow)
    return finish(h,value,broken,17,("06090e","132329","2d454c","627b7b","c7ddcd"),
                  ("241719","55362c","908570","d6c6a9","ffe3bb"))

def ferric():
    # Water blisters under a flaking engine casing with one welded seam
    # and a circular inspection plate. Pitting propagates towards the seam.
    rng=np.random.default_rng(5150)
    grit=noise(rng,.49)
    stain=noise(rng,5,12)
    red=noise(rng,27,34)
    drip=noise(rng,2.4,48)
    seal=np.hypot(X-128,Y-128)
    rivets=np.full_like(X,255)
    for phi in np.arange(10)*TAU/10:
        rivets=np.minimum(rivets,np.hypot(X-128-92*np.cos(phi),Y-128-92*np.sin(phi)))
    joint=np.minimum(abs(seal-107),abs((Y+128)%256-128))
    weld=sat(1.37-abs(joint-3)*.51)
    source=.68*red+.53*drip+.56*stain+.54*grit-2.29+.87*weld+1.24*sat(8-rivets)
    water=.3+.1*stain+.17*drip+.3*sat(15-rivets)+.05*grit
    pit,salt=oxide(rng,source,water,152)
    orange=sat(6*(pit-.51)+.38*grit)
    film=noise(rng,2,1.3)
    bolt=sat(6-rivets)
    slit=sat(1.7-abs((X+Y+2)%8-4))*bolt
    height=(.031*grit+.07*stain+.14*red-.48*orange+.27*orange*film
            +1.4*sat(109-seal)+2.32*bolt-.43*slit+.83*weld+.21*weld*np.cos(X*.42))
    scale=.56+.056*stain+.052*film+.075*grit+.075*red-.11*salt
    enamel=.45+.036*film+.023*drip+.09*bolt-.17*slit+.04*red-.21*sat(3-joint)
    return finish(height,enamel*(1-orange)+scale*orange,orange,15,
                  ("0a0c11","1f282e","524844","ad9d7f","efce93"),
                  ("21100d","5b2115","af4717","e68128","f9c470"))

def matting():
    # Split, riveted rubber with diagonal foot grips and safety paint.
    rng=np.random.default_rng(6254)
    tide=noise(rng,5,39)
    dust=noise(rng,.95)
    tar=noise(rng,27)
    salt=noise(rng,4)
    x=X+.27*salt+.21*dust
    y=Y+.35*tar
    dx=abs((x+16)%32-16)
    dy=abs((y+16+16*(x%64>32))%32-16)
    gap=np.minimum(abs((x+128)%256-128),abs((y+128)%256-128))
    d=np.hypot(abs((x+128)%256-128)-9,abs((y+128)%256-128)-9)
    tread=sat((10-dx*.81-dy)*.73)*sat(gap-4)
    seam=sat(2.6-gap)
    craze=sat(.97-7.9*abs(tar-.11*tide))*sat(1.6*salt+.79)
    bloom,powder=oxide(rng,1.12*salt+.27*dust+seam-2.46,.06+.48*tide,82)
    brass=sat(5.71-d)
    pigment=sat(3.2*(10-abs((X-Y+7)%64-32)))*sat(2.5*(tread-.3))
    pigment*=sat(1.7-.58*tide-.26*dust-.16*salt-bloom-1.6*craze)
    height=(1.03*tread-.11*powder+.06*dust+.19*salt-.36*craze-1.59*seam
            +1.25*brass-.49*sat(2-d))
    colour=.31+.23*tread+.033*tar+.034*dust+.06*tide+.19*bloom+.41*brass
    return finish(height,colour-.17*seam,np.maximum(brass,pigment),20,
                  ("03070b","131c1c","314143","86989c","c9d4c7"),
                  ("391b19","936627","dab04c","ffeb97"))

def sinter():
    # The overflow lip. Lime creeps over a glazed blue base and hardens
    # into curtains of scallops. The flow is circular in both directions.
    rng=np.random.default_rng(411)
    grit=noise(rng,.82)
    vein=noise(rng,5.1,21)
    air=noise(rng,4.7,3)
    blue=noise(rng,48)
    stain=noise(rng,3,33)
    rim=.47*blue+.24*vein+.3*air+.04*grit
    water=sat(.27+.25*stain+.16*blue)
    height=np.zeros_like(water)
    hard=np.zeros_like(water)
    for k in range(165):
        up=np.roll(water,1,axis=0)
        flow=(up*.51+.27*np.roll(up,1,axis=1)+.22*np.roll(up,-1,axis=1))
        deposit=np.maximum(flow-.106,0)*sat(.49+rim+.51*height-.86*hard)
        height+=deposit*.017
        hard=.978*hard+.022*deposit
        drift=np.roll(height,1,axis=1)+np.roll(height,-1,axis=1)-2*height
        water=sat(water*.38+flow*.589+.032*sat(.28+.26*stain)+.044*drift)
    ripple=np.sin(113*height+rim*3.1)
    lip=np.maximum(.02,height-.36)
    wash=sat(8*(height-.37)+.23*grit+.29*air)
    h=height*3.5+.08*grit+.15*rim+lip*.48*ripple+.05*vein
    enamel=.45+.036*air+.07*vein+.04*grit+.041*stain
    white=.69+.09*blue+.05*vein+.08*ripple-.12*hard+.076*grit
    return finish(h,enamel*(1-wash)+white*wash,wash,16,
                  ("040e15","183241","1c6b7b","50abb2","b9d1c9"),
                  ("251b14","82765c","b7a485","d3c7a6","fff6d0"))

def dressing():
    # Long fibres float across the irregular gaps between doubled cotton
    # threads. Blood spreads along warp and weft first, then into the lint.
    rng=np.random.default_rng(8156)
    oil=noise(rng,5,4)
    torn=noise(rng,4,22)
    ridge=noise(rng,11,45)
    thread=noise(rng,1.3,9)
    weft=noise(rng,9,1.3)
    fuzz=noise(rng,.45)
    folds=np.sin(X*TAU/64+.24*torn+.47*ridge)
    u=X+1.23*torn+2.01*ridge+.3*thread
    v=Y+.89*noise(rng,31,9)+.35*weft
    warp=np.cos(u*TAU/5.3333333333)
    fill=np.cos(v*TAU/6.4)
    loop=np.sin(u*TAU/10.6666666666)*np.sin(v*TAU/12.8)
    x=sat(.49+warp*.96+.14*thread+.08*fuzz)
    y=sat(.49+fill*.93+.17*weft+.05*fuzz)
    yarn=np.maximum(x,y)
    tears=1-sat(1.38*(torn-1.6)+.39*oil)
    tuft=sat(.13*fuzz+.12*oil+.14*thread)
    nap=sat((.86*yarn+tuft)*tears)
    surface=(2.65*folds+.65*ridge+nap*(.46+.33*loop*(x-y))+.09*fuzz)
    stain=noise(rng,23,36)*.56+.25*oil+.28*noise(rng,3,3)
    dye=sat((stain-.69)*3+.27)
    for k in range(35):
        across=np.roll(dye,1,1)+np.roll(dye,-1,1)
        down=np.roll(dye,1,0)+np.roll(dye,-1,0)
        dye=sat(dye+.091*(y*(across-2*dye)+x*(down-2*dye))+.003*oil)
    dye=sat(dye+.12*thread+.09*weft)
    white=.21+.57*nap+.055*ridge+.052*fuzz+.055*folds
    return finish(surface,white-.28*dye,dye,21,
                  ("0d141a","4d5550","898c74","d6c498","fff6d8"),
                  ("17090f","722426","c85132","e4ae76"))
