"""Carbon-copy evacuation report signed before the distress call."""
import math
from printshop import Press,palette


def print_plate():
    p=Press(8077,palette(("061016","0d2737","466774","acada2","fcf2d8"),
                         ("24060e","6a1021","bb3227","e3783d","feedb4")))
    p.v[:]=.18
    p.rect(10,9,375,247,.76)
    p.rect(8,6,372,244,.94)
    # Two clamp holes and the blue edge of the carbon sheet behind it.
    p.rect(8,6,29,244,.79)
    for y in range(20,241,24):
        p.oval(18,y,5.1,5.2,.18)
        p.oval(19,y+1,3.8,3.8,.46)
    p.rect(34,12,365,45,.22)
    p.word("R[UMUNG",42,20,2.77,2.67,.97)
    p.word("DURCHSCHLAG  07",232,24,1.31,1.43,.97)
    p.word("ZEIT",38,54,1.22,1.24,.39)
    p.word("EINTRAG",112,54,1.22,1.24,.39)
    p.word("DIENST",290,54,1.22,1.24,.39)
    p.line(34,68,365,68,1.2,.29)
    for x in (100,279):
        p.line(x,50,x,153,.89,.26)
    for i,(time,words,by) in enumerate([("03:14","17 NOCH IM BAD","KASSE"),
                                       ("03:15","ALLE DRAUSSEN","WACHE"),
                                       ("03:17","HILFERUF  17","BAHN")]):
        y=76+i*29
        p.word(time,38,y,1.53,1.75,.12)
        p.word(words,112,y,1.54,1.7,.11)
        p.word(by,290,y+1,1.56,1.54,.12)
        p.line(34,y+19,365,y+19,.73,.45)
    p.path([(38,122),(79,118),(146,120),(262,118),(338,120)],1.9,.51,True)
    p.path([(109,104),(130,100),(210,99),(249,102),(267,116),(232,120),
            (168,118),(128,120),(106,116),(102,110),(113,105)],1.73,.45,True)
    p.rect(34,160,366,238,.18)
    # Fingerprint with a partial double loop and a bifurcation.
    for i in range(13):
        a=[]
        for t in range(84):
            ang=-2.58+.068*t
            x=79+(6+i*2.15)*math.sin(ang)
            y=197-(7+i*2.47)*math.cos(ang)
            x+=.24*(y-197)+1.62*math.sin(ang*3+.07*i)
            if 162<y<236:
                a.append((x,y))
        p.path(a,1.18,.75,True)
    p.line(124,166,124,232,1.35,.8)
    p.word("SEIN ABDRUCK FEHLT.",136,168,1.76,1.72,.91)
    p.word("AKTE IN DIE PRESSE.",136,187,1.39,1.36,.91)
    p.word("LOCK IHN MIT EINEM PFIFF",136,202,1.36,1.36,.91)
    p.word("AUF DAS ROTE FELD.",136,217,1.44,1.54,.88,True)
    p.develop()
    return p
