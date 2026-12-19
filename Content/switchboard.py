"""A linen-backed maintenance chart. The missing operator's earpiece."""
import math
from printshop import Press,palette


def receiver(p):
    # A cutaway of the horn. Contour hatching follows a logarithmic flare.
    p.poly([(69,117),(90,110),(116,100),(154,72),(154,182),(112,153),(83,146),(69,145)],.06)
    for i in range(50):
        u=i/49
        curve=[]
        for j in range(18):
            r=j/17
            curve.append((72+78*r,130+(2*u-1)*(11+44*r*r)-4*r))
        v=.47+.37*math.cos(4*math.pi*u)+.1*math.sin(11*i)
        p.path(curve,1.9,v,i<12 or i>38)
    p.oval(151,126,37,62,.02)
    p.oval(151,126,33,60,.85,True)
    p.oval(151,126,31,57,.09,True)
    p.oval(152,126,27,54,.43,True)
    for i in range(30):
        u=(i+1)/31
        x=152-11*u
        p.oval(x,126,27*(1-u),54*(1-u),.48*(1-u)**1.4+.04+.09*math.cos(1.7*i),True)
    for a in range(0,360,18):
        t=a*math.pi/180
        p.line(142,126,151+25*math.cos(t),126+53*math.sin(t),.67,.1,True)
    p.oval(144,126,8,15,.01)
    p.oval(140,126,3,7,.54)
    p.oval(141,126,2,6,.12)
    for i in range(5):
        p.line(83+i,117,83+i,142,.9,.16*i)
    p.rect(40,109,78,149,.08)
    p.oval(40,129,12,20,.14)
    for x in range(41,77,4):
        p.line(x,111,x,147,2,.75)
        p.line(x,121,x,140,1.8,.4)
    for y in (111,146):
        p.rect(35,y,79,y+2,.16)
    p.poly([(45,148),(70,148),(65,153),(66,185),(37,185),(37,179),(54,174),(54,157)],.1)
    p.line(60,153,60,178,4,.65)
    p.oval(59,157,6,6,.31)
    p.oval(59,157,3,3,.07)
    p.rect(26,185,91,190,.11)
    p.rect(31,185,89,187,.79)
    for x in (34,82):
        p.oval(x,182,2,3,.24)
    for a in (0,1,2):
        p.arc(160,126,24+a*9,-.85,.85,2,.55,True)


def print_plate():
    p=Press(1941,palette(("071c29","2a4850","888575","ceb990","f7e7b5"),
                         ("241621","681823","ac2524","e47342","ffd679")))
    p.v[:]=.86
    for x in range(14,376,9):
        p.line(x,39,x,220,.45,.69)
    for y in range(40,219,9):
        p.line(10,y,374,y,.45,.63)
    p.rect(6,5,378,35,.07)
    p.rect(8,7,48,33,.52,True)
    p.word("03",18,11,2.38,2.35,.97)
    p.word("RUFANLAGE",57,12,2.45,2.17,.92,False,1.5)
    p.word("STADTBAD   OST",240,14,1.39,1.57,.79)
    p.word("EIN PFIFF JE HORN",17,47,1.54,1.49,.21)
    p.line(18,60,168,60,1,.41,True)
    receiver(p)
    p.path([(36,151),(25,160),(24,194),(111,194),(122,184),(192,184),(208,168)],2,.16)
    p.path([(28,135),(18,136),(18,203),(119,203),(129,193),(199,193),(224,168)],1.2,.41,True)
    # Three instrument stations linked by a single unbroken red trace.
    p.rect(205,42,373,209,.94)
    p.rect(205,42,373,59,.13)
    p.word("SCHALTFOLGE",225,47,1.63,1.16,.93,False,1.8)
    for i,(side,word) in enumerate([("WEST","WECKRUF"),("OST","ANTWORT"),("NORD","R]CKRUF")]):
        y=82+i*46
        if i:
            p.line(228,y-29,228,y-19,2,.47,True)
            p.poly([(224,y-24),(232,y-24),(228,y-18)],.26,True)
        p.oval(228,y,16,16,.21)
        p.oval(228,y,14,14,.91)
        p.oval(228,y,12,12,.44,True)
        p.word(str(i+1),223,y-8,2,2,.99)
        p.word(side,254,y-14,2.16,2.16,.18,False,2)
        p.word(word,255,y+6,1.36,1.34,.4,True,2)
        x=333
        for j in range(i+1):
            for l in range(6):
                h=1+math.sin(l*math.pi/6)*9
                p.line(x+l,y-h,x+l,y+h,1,.19)
            x+=11
        p.line(249,y+20,367,y+20,.8,.41)
    p.rect(8,220,376,249,.1)
    p.rect(10,222,42,247,.47,True)
    p.word("!",21,225,2.1,2.6,.94)
    p.word("ER H\\RT DURCH DIE WAND.",51,229,1.59,1.84,.89)
    p.word("STRG",298,229,1.86,1.84,.84,True,1.8)
    for x,y in [(12,10),(373,10),(15,235),(367,235)]:
        p.oval(x,y,3.8,4,.15)
        p.oval(x-.4,y-.6,2.4,2.8,.39)
        p.line(x-1,y-2,x+1,y+2,.93,.01)
    # Old wax running down from the junction box.
    for i in range(22):
        x=p.rng.uniform(268,341)
        y=p.rng.uniform(58,62)
        p.path([(x,y),(x+1,y+4),(x+.7,y+6),(x+1,y+p.rng.uniform(6,16))],.46,.49,True)
    p.develop()
    return p
