"""Design short diegetic sounds at 96 kHz. No microphones or sample files."""
from math import pi
import numpy as np

RATE=96000


def seconds(length):
    return np.arange(round(length*RATE),dtype=np.float64)/RATE


def unit(x):
    return x/max(1e-10,np.max(np.abs(x)))


def smooth(t,start,rise,stop,fall):
    a=np.clip((t-start)/rise,0,1)*np.clip((stop-t)/fall,0,1)
    return a*a*(3-2*a)


def convolve(x,h):
    n=1<<(len(x)+len(h)-2).bit_length()
    return np.fft.irfft(np.fft.rfft(x,n)*np.fft.rfft(h,n),n)[:len(x)]


def band(x,lo,hi):
    f=np.fft.rfftfreq(len(x),1/RATE)
    w=1/(1+(f/hi)**12)
    if lo:
        w *= 1-1/(1+(f/lo)**10)
    return np.fft.irfft(np.fft.rfft(x)*w,len(x))


def articulate(x,formants):
    """Time-varying filters, with overlapping windows at phoneme boundaries."""
    y=np.zeros_like(x)
    n=4096
    frame=np.hanning(n)**.5
    f=np.fft.rfftfreq(n,1/RATE)
    x=np.pad(x,n)
    for k in range(n//2,len(y)+n,n//2):
        chunk=x[k:k+n]
        spectrum=np.fft.rfft(chunk*frame)
        weights=np.zeros_like(f)
        for centre,bandwidth,amp in formants(k/RATE):
            weights+=amp/(1+((f-centre)/bandwidth)**2)
        filtered=np.fft.irfft(spectrum*weights)*frame
        s,e=max(0,k-n),min(k,len(y))
        y[s:e]+=filtered[s+n-k:e+n-k]
    return unit(y)


class Room:
    def __init__(self,length,seed):
        self.rng=np.random.default_rng(seed)
        self.t=seconds(length)
        self.mix=np.zeros_like(self.t)

    def air(self,t,lo,hi):
        return unit(band(self.rng.normal(size=len(t)),lo,hi))

    def put(self,when,x):
        start=round(when*RATE)
        part=self.mix[start:start+len(x)]
        part+=x[:len(part)]

    def strike(self,start,base,partials,gain,decay=1.2,drift=-.002,material=.3):
        t=seconds(decay*1.6)
        body=np.zeros_like(t)
        for j,ratio in enumerate(partials):
            speed=base*ratio*(1+self.rng.uniform(-.011,.011))
            freq=speed*(t+drift*t*t)
            phase=2*pi*freq+self.rng.uniform(0,pi)
            loss=(3.8+j*.66)*self.rng.uniform(.8,1.3)/decay
            body+=np.sin(phase)*np.exp(-loss*t)/(1+j*.29)
        body=unit(body)
        body+=material*self.air(t,2500,13700)*np.exp(-162*t)
        self.put(start,gain*body*(1-np.exp(-2900*t)))

    def vocal(self,duration,curve,phonemes,breath=.34,wobble=1):
        # Asymmetric glottal cycle with aspiration and an unstable subharmonic.
        t=seconds(duration)
        rate=np.interp(t,np.linspace(0,duration,len(curve)),curve)
        rate *= 1+wobble*(.014*np.sin(29*t)+.007*np.sin(42.4*t))
        rate += wobble*2.7*self.air(t,10,26)
        phase=np.cumsum(rate/RATE)
        x=phase%1
        g=np.where(x<.55,np.sin(x*pi/.55)**2,0)
        g=np.gradient(g)
        g=unit(g)*(1+.23*np.sin(phase*pi))
        source=(1-breath)*g+breath*self.air(t,90,11000)
        def spec(s):
            pos=s*(len(phonemes)-1)/duration
            i=min(int(pos),len(phonemes)-2)
            a,b=phonemes[i:i+2]
            return [(c+(d-c)*(pos-i),bw,gain)
                    for c,d,bw,gain in zip(a,b,(72,112,150,214,320),(1,.57,.45,.21,.08))]
        return articulate(source,spec)

    def hall(self,dimensions,listener,source,wall=.68,wet=.33):
        # Deterministic image-source room. Changes of path length decorrelate
        # the metal grille's high modes and the tiled room's diffuse return.
        length=round(1.7*RATE)
        ir=np.zeros(length)
        direct=np.linalg.norm(np.array(source)-listener)
        for i in range(-9,10):
            for j in range(-9,10):
                for k in range(-7,8):
                    order=abs(i)+abs(j)+abs(k)
                    if not order:
                        continue
                    a=np.array([i,j,k])
                    pt=a*dimensions+np.where(a%2,np.array(dimensions)-source,source)
                    d=max(.3,np.linalg.norm(pt-listener))
                    tap=round(RATE*(d-direct)/343)
                    if 0<=tap<length:
                        ir[tap]+=wall**order*direct/d
        pulse=np.arange(length)/RATE
        tail=self.air(pulse,230,6200)
        tail*=np.exp(-pulse*5)*np.minimum(1,pulse*9)
        ir+=tail*.096
        ir=band(ir,115,6800)
        reflected=convolve(self.mix,ir)
        self.mix+=reflected*wet

    def finish(self):
        # Soft saturation followed by an anti-alias low pass and 4:1 conversion.
        w=np.tanh(unit(self.mix)*1.44)
        w=band(w,42,9700)
        f=np.fft.rfftfreq(len(w),1/RATE)
        roll=np.clip((11800-f)/1710,0,1)
        w=np.fft.irfft(np.fft.rfft(w)*roll,len(w))
        w*=smooth(self.t,0,.005,self.t[-1],.13)
        return np.rint(unit(w[::4])*29000).astype("<i2")


I=(265,2240,3050,3440,4900)
E=(426,1980,2638,3490,4810)
A=(723,1182,2620,3451,4570)
N=(256,1120,2210,3020,3720)
O=(430,811,2460,3240,3960)
U=(286,773,2240,3301,4310)
STEEL=(1,1.41,2.52,3.98,5.54,8.17,11.63,13.21,17.4)
GLASS=(1,1.87,2.36,3.19,3.92,4.87,6.1,7.63,8.23)
BRASS=(1,1.93,2.25,2.76,3.61,4.74,5.27,6.12,8.53)


def claim():
    r=Room(5.36,17)
    # The turnstile tries to release. Two slips, one solid latch.
    for j in range(10):
        r.strike(.04+.046*j+.0018*j*j,218-4*j,STEEL,.19,.158,-.19,1.52)
    r.strike(.627,96,STEEL,.84,1.92,-.041,.59)
    r.strike(.634,231,BRASS,.37,.84,-.023,.36)
    r.strike(.719,813,GLASS,.25,1.68,.012,.51)
    t=r.t
    r.mix+=.27*r.air(t,2500,10740)*smooth(t,1.03,.22,1.77,.25)
    voice=r.vocal(.62,[164,191,172,140],[I,I,I,I,E],.62)
    r.put(1.49,voice*.59*smooth(seconds(.62),0,.085,.62,.126))
    r.strike(2.117,297,STEEL,.13,.09,-.13,.91)
    r.mix+=.36*r.air(t,3900,10820)*smooth(t,2.208,.029,2.51,.081)
    word=r.vocal(.99,[189,183,170,157,150,131],[E,E,E,E,N,N,N],.53)
    r.put(2.385,.65*word*smooth(seconds(.99),0,.069,.99,.24))
    # A distant second voice, slowed by the plumbing, then a token on stone.
    t2=seconds(2.06)
    r.put(1.83,r.vocal(2.06,[85,99,77,54],[U,I,E,O,N],.36,1.8)*.21*smooth(t2,0,.35,2.06,.38))
    for j,at in enumerate([3.52,3.731,3.902,4.022,4.105,4.158,4.2]):
        r.strike(at,764-14*j,BRASS,.22*.74**j,.92-.09*j,.008,1.29)
        r.strike(at+.009,147,STEEL,.14*.68**j,.41,-.09,.64)
    r.hall([7.5,10.8,3.5],[1.5,3.4,1.6],[5.3,1.7,1.2])
    return r.finish()


def ringer():
    # A pulse dial unwinds, line voltage sags and a distant caller
    # coughs water into a carbon microphone. The relay repeats the call.
    r=Room(6.08,317)
    t=r.t
    for j in range(13):
        at=.042+j*.068-.00154*j*j
        r.strike(at,433+j*6,BRASS,.31,.114,-.106,1.43)
        r.strike(at+.009,149,STEEL,.26,.085,.023,.8)
    r.strike(.75,176,STEEL,.73,1.52,-.08,.78)
    r.strike(.816,620,GLASS,.24,.89,.018,.5)
    line=Room(6.08,734)
    line.mix+=.061*np.sin(t*2*pi*99.54+np.cos(t*2*pi*4.9))
    line.mix+=.081*line.air(t,550,8764)
    for j in range(35):
        at=r.rng.uniform(.94,4.87)
        line.mix+=line.air(t,1700,6330)*smooth(t,at,.0007,at+.013,.009)*r.rng.uniform(.06,.38)
    # A broken, nearly whispered "hier" ending in a rising whistle.
    line.mix+=line.air(t,1160,9460)*smooth(t,1.12,.15,1.63,.19)*.36
    line.put(1.34,.73*line.vocal(1.06,[163,206,191,148,174],[I,I,I,E,A,N],.64,1.65)
             *smooth(seconds(1.06),0,.072,1.06,.21))
    for j,(at,duration) in enumerate([(2.56,.375),(3.04,.581)]):
        breath=seconds(duration)
        throat=line.vocal(duration,[102,217,129,76],[A,A,O,U],.57,2.1)
        flow=line.air(breath,703,7752)
        line.put(at,(throat*.67+flow*.67)*smooth(breath,0,.019,duration,.176))
        for _ in range(22):
            off=r.rng.uniform(.046,duration)
            shape=seconds(.046)
            line.put(at+off,np.sin(2*pi*r.rng.uniform(320,1250)*shape*(1+11*shape))
                     *.28*np.exp(-119*shape))
    broken=1-.96*smooth(t,1.97,.012,2.022,.028)-.93*smooth(t,3.126,.007,3.216,.025)
    line.mix=np.tanh(line.mix*2.9)*broken
    line.mix=band(line.mix,249,3543)*.51+band(line.mix,1160,1510)*.35
    r.mix+=line.mix*smooth(t,.818,.013,5.08,.009)
    for j in range(3):
        at=3.671+j*.44
        v=seconds(.387)
        relay=260+103*j
        phase=relay*v+4.4*np.sin(v*17)*v
        b=np.sin(2*pi*phase)+.42*np.sin(4*pi*phase)+.15*np.sin(6*pi*phase)
        r.put(at,.221*b*smooth(v,0,.031,.387,.132))
        r.strike(at,363,STEEL,.18,.23,-.27,.64)
    r.strike(5.064,86,STEEL,.77,.91,-.044,.48)
    r.strike(5.111,621,GLASS,.23,.49,.018,.96)
    # Charred contacts snap locally each time the remote voice cuts out.
    # The clatter of the contact spring bypasses the telephone bandwidth.
    for at,span in ((.805,.13),(1.957,.082),(3.112,.104),(5.045,.24)):
        v=seconds(span)
        contact=r.air(v,2650,11180)*(.15+.85*np.maximum(0,np.cos(917*v+410*v*v))**4)
        r.put(at,.84*contact*smooth(v,0,.001,span,span*.7))
        r.put(at+.008,.12*np.sin(2*pi*v*(7260-2170*v))*np.exp(-68*v))
    r.hall([6.7,14.4,4.2],[1.7,5.6,1.7],[3.6,7.9,1.9],.74,.32)
    return r.finish()


def radiograph():
    # The contactor closes a tuning fork circuit. A second pair of
    # heart sounds drifts out of sync underneath the patient's breath.
    r=Room(5.92,217)
    r.strike(.033,126,BRASS,.71,.67,-.13,.97)
    r.strike(.19,201,STEEL,.42,1.3,-.03,.54)
    r.strike(.48,436,(1,1.004,2.1,4.7),.18,3.8,-.012,.12)
    t=r.t
    f=156+np.sin(t*7.1)*12-22*t
    r.mix+=.224*np.sin(2*pi*t*f)*smooth(t,.21,.38,3.4,1.25)
    r.mix+=r.air(t,648,9076)*(.031+.134*np.clip(t-1.6,0,1))*smooth(t,.54,1.15,4.78,.57)
    for k in range(7):
        a=.37+.87*k-.025*k*k
        for offset,root,volume in ((0,64,.55),(.41-.027*k,102,.27)):
            r.strike(a+offset,root,(1,1.17,2.31),volume,.28,-.85,.012)
            r.strike(a+offset+.137,root*.83,(1,1.6,1.84),volume*.83,.23,-.27,.016)
    r.put(.96,r.vocal(2.23,[80,91,93,119,124,170,174],[N,U,U,O,A,I],.55,1.85)
          *.59*smooth(seconds(2.23),0,.41,2.23,.37))
    s=seconds(1.43)
    breath=r.vocal(1.43,[276,241,158,196,307,323,406],[I,E,O,A,E,I],.67,2.82)
    r.put(3.21,breath*.63*smooth(s,0,.26,1.43,.17)*(1+.27*np.sin(44*s)))
    r.strike(4.761,711,GLASS,.37,.77,-.05,1.46)
    r.strike(4.777,110,STEEL,.55,.88,-.28,1.42)
    for i in range(8):
        r.strike(4.81+.043*i,533+46*i,GLASS,.18*(.84**i),.24,-.05,1.4)
    r.hall([9.5,15,4.5],[1.3,1.5,1.6],[2,4.6,2.1],.76,.41)
    return r.finish()

def dynamo():
    """The clutch chatters, drops into gear and accelerates. Something
    knocks on the far side of the ventilation duct in groups of three."""
    r=Room(6.76,783)
    for i in range(7):
        r.strike(.02+.032*i,398-29*i,BRASS,.19+.027*i,.41,-.034,1.8)
    r.strike(.262,82,STEEL,.94,1.6,-.032,1.28)
    r.strike(.294,226,GLASS,.37,.71,-.037,.98)
    t=r.t
    rotor=27.8*(1-np.exp(-1.22*np.maximum(0,t-.24)))
    rotor*=1-.076*np.exp(-((t-2.27)*6)**2)
    rotor*=1+.017*np.sin(t*7.1)
    phase=2*pi*np.cumsum(rotor)/RATE
    air=r.air(t,237,4800)
    motor=.25*np.sin(phase*3)+.21*np.cos(phase*6+.24)+.067*np.cos(phase*15)
    motor+=.22*air+.059*np.cos(phase*31+.21*np.sin(phase))
    motor*=.85+.11*np.sin(phase)+.36*np.sin(phase*.5)
    r.mix+=motor*smooth(t,.23,.74,6.52,2.77)
    # Gear teeth lift the rolling grille.
    clicks=np.where(np.diff(np.floor(phase/(5*pi)))>.5)[0]
    for i,start in enumerate(clicks):
        if start/RATE>2.41:
            break
        r.strike(start/RATE,319-13*(i%4),BRASS,.21,.23,-.27,1.21)
    r.mix+=.32*r.air(t,35,630)*smooth(t,1.9,.26,2.79,.31)
    r.strike(2.536,72,STEEL,.81,2.08,.007,.41)
    r.strike(2.675,51,BRASS,.56,1.96,.008,.42)
    for i,dt in enumerate((3.47,3.8,4.14,4.83,5.08,5.29)):
        r.strike(dt,158+i*3,(1,1.74,2.5,4.37,5.12),.46+.085*(i%3),.65,.03,1.18)
        r.strike(dt+.021,68,STEEL,.4,.92,-.17,.46)
    # A bent grille scrapes once a revolution, then shears off. A
    # compressed-air leak whistles through the break between the knocks.
    rasp=r.air(t,2170,10740)*np.maximum(0,np.sin(phase+.7))**5
    r.mix+=.40*rasp*smooth(t,.31,.89,2.526,.035)
    v=seconds(1.5)
    jet=.27*r.air(v,3200,11050)+.082*np.sin(2*pi*(3940*v+490*v*v))
    r.put(2.548,jet*smooth(v,0,.021,1.46,1.27))
    r.hall([16.4,22,6], [9,7,1.5],[6.3,17.4,3.4],.72,.35)
    return r.finish()

def intake():
    """Backwash under the boards. Trapped bubbles slide up, an interrupted
    cry passes through a dry pipe and a surge shuts the pressure trap."""
    r=Room(7.23,5417)
    t=r.t
    for start,peak,gain in ((.04,1.43,.62),(2.18,2.7,.34),(4.34,5.07,.75)):
        floor=r.air(t,41,553)
        spray=r.air(t,370,7500)
        breath=1+.64*r.air(t,2,47)
        env=smooth(t,start,(peak-start)*.92,peak+1.6,1.58)
        r.mix+=gain*env*breath*(floor+.74*spray)
        r.strike(peak,63,STEEL,.72,1.7,-.052,.58)
        r.strike(peak+.023,133,BRASS,.28,.84,-.062,.45)
        for k in range(188):
            when=r.rng.uniform(start,peak+1.7)
            f=95*2**r.rng.uniform(.1,5.7)
            u=seconds(r.rng.uniform(.045,.126))
            bubble=np.sin(2*pi*u*f*(1+u*r.rng.uniform(.09,3.8)))
            burst=np.exp((-47-.056*f)*u)*(1-np.exp(-1700*u))
            r.put(when,bubble*burst*gain*r.rng.uniform(.016,.14))
    for k in range(3):
        base=(164,198,147)[k]
        r.strike(.19+k*.29,base,(1,1.32,2.8,3.57,5.8),.25,.78,.024,.52)
    whisper=r.vocal(1.75,[197,259,232,189,292,388,259],[N,I,E,I,A,A,A,U,N],.42,2.1)
    r.put(2.85,.58*whisper*smooth(seconds(1.75),0,.22,1.75,.21))
    r.strike(5.83,134,BRASS,.49,1.23,-.063,.74)
    r.strike(5.94,58,STEEL,.77,1.72,.025,.39)
    r.hall([9.52,18.3,5.1],[2.5,3.2,1.63],[7,8,.29],.74,.34)
    return r.finish()

def lifeline():
    """The first breath is under the surface. The next one comes up close."""
    r=Room(7.06,1617)
    t=r.t
    for start,length,lo,hi,volume in ((0,.8,100,890,.47),(.19,1.96,1600,5400,.27),
                                      (1.72,.91,230,3800,.26),(3.48,1.46,85,2200,.38),
                                      (4.72,.86,530,8700,.21),(6.15,.85,63,490,.41)):
        r.mix+=volume*r.air(t,lo,hi)*smooth(t,start,.09,start+length,.66*length)
    for k in range(183):
        s=r.rng.uniform(.09,3.8)
        f=r.rng.uniform(386,2780)
        v=seconds(.123)
        phase=2*pi*f*v*(.80+.42*np.tanh(18*v))
        gain=r.rng.uniform(.018,.087)*(1.2+.65*np.sin(4*s))
        r.put(s,gain*np.sin(phase)*(1-np.exp(-420*v))*np.exp(-46*v))
    for k in range(13):
        s=.42+.245*k-.0051*k*k
        r.strike(s,189+k*2,BRASS,.10+.03*(k%3),.15,.012,1.21)
    # A sodden strap creaks gradually higher and then slips on the drum.
    v=seconds(2.6)
    freq=110+121*v+37*np.sin(v*5.2)+12*np.sin(v*35.2)+27*r.air(v,6,36)
    phase=2*pi*np.cumsum(freq/RATE)
    r.put(.59,.17*np.tanh(.94*np.sin(phase)+.15*np.sin(3.9*phase))*smooth(v,.09,.55,2.52,.045))
    r.strike(3.11,104,STEEL,.39,1.5,-.06,.77)
    for s,secs,notes,sounds,breath,gain in (
        (.21,1.27,(126,144,177,150,78),(N,U,O,N),.31,.32),
        (1.86,1.17,(172,197,135,97),(N,A,O,N),.21,.43),
        (3.22,.69,(118,209,220),(U,E,I),.91,.54),
        (3.94,.39,(233,201,125),(A,O,N),.32,.73),
        (4.43,.57,(103,240,198,172),(U,E,A,O),.39,.66),
        (5.17,1.59,(184,178,119,124,94),(N,E,A,I,N),.24,.71)):
        v=seconds(secs)
        x=r.vocal(secs,notes,sounds,breath,1.26)
        if s<3:
            x=band(x,100,1120)*(1+.36*np.sin(63*v))
        r.put(s,gain*x*smooth(v,0,secs*.21,secs,secs*.41))
    # Droplets hit bare tile, with a bright splash as the head breaks
    # the surface. The little after-spurts now follow the inhalations.
    for at,span,gain in ((3.124,.69,.79),(3.948,.24,.31),(4.536,.34,.42)):
        v=seconds(span)
        spray=r.air(v,970,11420)*(.7+.4*r.air(v,34,136))
        r.put(at,gain*spray*smooth(v,0,.012,span,.913*span))
        for _ in range(24):
            d=seconds(.037)
            f=r.rng.uniform(3270,7020)
            r.put(at+r.rng.uniform(.016,span),.062*np.sin(2*pi*f*d*(1+7*d))*np.exp(-105*d))
    r.hall(np.array([18.8,27.1,5.63]),[8.1,3.1,1.1],[9.3,9.3,.96],.78,.42)
    return r.finish()

def impression():
    """Pressure latch, vacuum bed, relay chatter and the recording head."""
    r=Room(7.46,1711)
    t=r.t
    r.strike(.01,54,STEEL,.93,2.4,-.01,.71)
    r.strike(.12,378,GLASS,.46,.96,-.007,.67)
    r.strike(.43,185,BRASS,.31,.37,-.011,1.73)
    r.mix+=.42*r.air(t,250,4600)*smooth(t,.07,.07,1.22,.65)
    v=seconds(4.29)
    f=np.interp(v,[0,.36,1.21,2.32,2.39,3.54,4.21],
                [37,80,89,82,58,125,18])
    f*=1+.012*np.sin(29*v)+.033*r.air(v,6,36)
    phase=2*pi*np.cumsum(f/RATE)
    teeth=np.maximum(0,np.cos(phase-1.6))**6
    rollers=(.37*np.sin(phase)+.31*np.sin(2.02*phase+.3*np.sin(phase))+
             .32*teeth*r.air(v,450,10300)+.06*np.sin(9*phase))
    r.put(.53,.53*rollers*smooth(v,0,.11,4.24,.47))
    # The stamp head rattles against a line of type. Different rows have
    # their own pitch; the carriage return strikes at the left margin.
    for j in range(3):
        at=.67+j*1.14
        for k in range(18):
            when=at+.048*k+.004*np.sin(k)
            r.strike(when,425+18*j-5*k,BRASS,.19+.067*(k%4==0),.067,-.12,1.83)
        r.strike(at+.88,124,STEEL,.48,.41,.13,1.07)
        x=seconds(.24)
        r.put(at+.86,.078*np.sin(2*pi*(1210*x-2065*x*x))*smooth(x,0,.04,.22,.077))
    r.strike(4.86,681,GLASS,.28,2.5,-.001,.51)
    for s,length,pitches,formants,amount in (
        (3.05,2.52,(96,127,148,128,168,173,124,80),(N,U,O,O,U,N),.20),
        (4.15,1.58,(207,241,281,283,259,258),(I,I,E,E,I,N),.32),
        (5.66,1.12,(107,134,124,71),(N,A,A,O,N),.78)):
        v=seconds(length)
        rasp=r.vocal(length,pitches,formants,amount,1.81)
        r.put(s,.50*rasp*smooth(v,.01,.34,length,.29))
    r.strike(6.51,209,BRASS,.42,.52,-.003,.94)
    r.strike(6.73,108,STEEL,.57,.84,-.017,.83)
    # A perforated strip tears free at the carriage return.
    for s in (1.55,2.69,3.83):
        v=seconds(.33)
        edges=np.maximum(0,np.cos(2*pi*(40*v+196*v**2)))**4
        r.put(s,.73*(.28+edges)*r.air(v,1800,10900)*smooth(v,0,.025,.32,.11))
    r.hall(np.array([7.4,19.1,3.8]),[3.5,2.9,1.31],[2.67,7.99,.64],.72,.23)
    return r.finish()

def curfew():
    """Twin cases behind the cashier. Three strokes, a freewheeling
    escapement and a coin which lands on its edge inside the steel gate."""
    r=Room(7.64,317)
    t=r.t
    bell=(1,1.506,2.127,2.808,3.985,4.432,5.603,6.809,8.118,10.22)
    for k,start in enumerate((.015,1.218,2.42)):
        r.strike(start,231.7,bell,.60+.08*k,3.9,-.00059,.44)
        r.strike(start+.006,230.1,bell,.43,3.6,.00051,.12)
        r.strike(start+.010,82.1,STEEL,.34,.45,-.04,1.17)
        v=seconds(.66)
        r.put(start,.23*r.air(v,2420,8900)*np.exp(-15*v))
    # Driven teeth catch one at a time until the counterweight drops.
    s=.61
    for k in range(32):
        r.strike(s,420+153*(k%2),STEEL,.14+.042*(k%2),.097,-.08,1.51)
        s+=.253/(1+k*.115)
    r.strike(4.29,67,BRASS,.58,1.9,-.033,.81)
    r.strike(4.55,144,STEEL,.35,.97,.014,.77)
    for k in range(14):
        s=4.96+.93*(1-.69**k)
        r.strike(s,1713-k*12,GLASS,.37*.85**k,.41,-.035,.10)
    r.mix+=.095*r.air(t,850,5900)*smooth(t,2.07,1.49,7.44,1.33)
    # Distant locker-room call descends from a child's music box into
    # the pitch of the worn whistle around the attendant's neck.
    for k,(s,f) in enumerate(((3.79,932),(4.62,698),(5.15,622),(5.72,466))):
        v=seconds(1.46)
        tone=2*pi*f*(v+.00039*np.sin(v*29)-.0037*v*v)
        call=(np.sin(tone)+.25*np.sin(tone*2.013)+.08*np.sin(tone*3.026))
        shape=smooth(v,.015,.25,1.42,.84)
        r.put(s,.17*call*shape*(.72+.28*np.cos(21.3*v)))
        r.strike(s+.117,f*.25,GLASS,.23+.03*k,2.1,-.002,.073)
    v=seconds(1.72)
    r.put(5.77,.51*r.vocal(1.72,(116,130,148,133,95,84),(I,E,N,U,N),.65,.71)
          *smooth(v,0,.32,1.72,.43))
    r.strike(7.09,71,STEEL,.43,.65,-.08,1.86)
    # The hammer rebounds against the rim, then the loose token scrapes
    # a tightening circle on the counter. Only the metal still moves.
    for s in (.018,1.221,2.423):
        v=seconds(.32)
        r.put(s,.63*r.air(v,5270,11520)*np.exp(-27*v))
    v=seconds(1.19)
    wobble=.08+np.maximum(0,np.cos(2*pi*(3*v+8*v*v)))**3
    r.put(4.99,.43*wobble*r.air(v,2900,11300)*smooth(v,0,.031,1.12,.68))
    r.hall(np.array([14.9,18.3,6.2]),[6.1,6.9,1.42],[8.58,10,2.38],.74,.34)
    return r.finish()

def recognition():
    """The two clicks of the viewer, a whistle drawn inwards and the
    attendant's breath. The last note passes into the chest register."""
    r=Room(2.34,9417)
    r.strike(.012,124,STEEL,.73,.61,-.032,2.1)
    r.strike(.09,284,BRASS,.52,.52,-.003,.94)
    t=seconds(.93)
    f=np.interp(t,[0,.09,.16,.51,.73,.87],[685,1498,1469,1368,734,202])
    phi=2*pi*np.cumsum(f*(1+.009*np.sin(52*t)+.014*r.air(t,24,380))/RATE)
    sharp=(np.sin(phi)+.3*np.sin(phi*2.013)+.09*np.sin(phi*4.006))
    hiss=r.air(t,2400,10740)
    r.put(.066,(.28*sharp+.35*hiss)*smooth(t,0,.32,.92,.39)*(.79+.21*np.sin(t*143)))
    t=seconds(1.38)
    call=r.vocal(1.38,(245,217,186,112,106,82,73),(I,E,A,O,U,N),.31,1.42)
    echo=r.vocal(1.38,(177,169,114,98,72,61),(I,A,E,A,U),.48,.65)
    r.put(.521,(.83*call+.43*echo)*smooth(t,.01,.088,1.37,.31))
    for dt,f in ((.687,85),(.801,109),(1.524,66),(1.646,98)):
        r.strike(dt,f,(1,1.125,1.53,2.37,3.8,4.6),.42,.42,-.082,.27)
    r.strike(1.762,1137,GLASS,.25,.81,-.008,.3)
    r.hall(np.array([4.75,5.84,3.7]),[1.45,3.18,1.51],[1.37,2.81,1.59],.59,.41)
    return r.finish()
