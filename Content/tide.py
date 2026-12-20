"""Water level card mounted at the first salvage catwalk."""
import math
from printshop import Press,palette


def print_plate():
    p=Press(8075,palette(("040f18","143442","1c7278","6ab29f","fbfbe5"),
                         ("280a15","7b1920","ef4029","fb923b","fff2be")))
    p.v[:]=.13
    for i in range(10,379,11):
        p.line(i,10,i,246,.41,.31)
    for i in range(10,247,11):
        p.line(8,i,376,i,.44,.28)
    p.rect(9,8,376,39,.92)
    p.rect(12,10,49,37,.55,True)
    p.word("05",18,16,2.4,2.4,.02)
    p.word("SCHWALLBECKEN",60,16,2.35,2.24,.12,False,1.42)
    p.word("03:15",302,17,2,2,.29,True)
    p.rect(12,49,196,209,.07)
    for k in range(22):
        curve=[]
        for i in range(176):
            t=i/175
            a=k/21
            wave=math.sin(t*9+2.01)+.61*math.cos(17*t)
            crest=math.exp(-((t-.53-a*.083)*6)**2)
            y=143+a*59+(4-3*a)*wave-77*crest*(1-a)**1.37
            curve.append((15+i,y))
        p.path(curve,1.46,.75-.41*a)
    p.arc(128,97,28,-2.8,.54,4,.86)
    p.arc(130,100,26,-2.84,.77,2,.93)
    p.arc(129,103,19,-2.5,-.05,2,.76)
    p.poly([(76,181),(99,135),(115,113),(127,117),(118,150),(105,187)],.02)
    p.oval(120,119,13,16,.03)
    for x,y in [(107,101),(117,90),(127,90),(137,97),(144,115)]:
        p.line(120,122,x,y,4.65,.03)
        p.line(121,118,x+1,y,1.1,.56,True)
    for j in range(122):
        x,y=p.rng.normal((112,73),(31,11))
        if 19<x<191 and 52<y<94:
            p.oval(x,y,p.rng.uniform(.25,1.1),p.rng.uniform(.4,2.3),p.rng.uniform(.55,1))
    p.rect(17,54,72,81,.47,True)
    p.word("17",25,58,3.54,2.78,1)
    for i,(tag,caption,color) in enumerate([("BLAU","JETZT QUEREN",False),
                                             ("GELB","WELLE KOMMT",True),
                                             ("ROT","AUF DEM STEG BLEIBEN",True)]):
        y=51+i*54
        p.rect(204,y,374,y+49,.02)
        p.rect(209,y+5,216,y+26,[.71,.89,.52][i],color)
        p.word(tag,224,y+7,2.46,2.22,[.85,.88,.59][i],color)
        p.word(caption,210,y+32,1.25,1.52,.91)
        if i==0:
            p.line(331,y+13,345,y+21,3,.84)
            p.line(345,y+21,361,y+8,3,.84)
        if i==1:
            p.word("!",341,y+6,3,2.3,.86,True)
        if i==2:
            p.line(335,y+6,351,y+21,3,.64,True)
            p.line(335,y+21,351,y+6,3,.64,True)
    p.rect(10,215,375,247,.51,True)
    p.word("SHIFT",19,223,2.28,2.25,.04)
    p.word("ZUM N[CHSTEN STEG RENNEN",101,224,1.72,1.89,.94)
    p.develop()
    return p
