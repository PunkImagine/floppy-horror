"""Original rescue notice. A linen sling and its occupant in the pool."""
import math
from printshop import Press,palette


def print_plate():
    p=Press(8076,palette(("060d18","12323b","196361","8eae8d","fff1c8"),
                         ("210816","691822","cd3529","ee7c3b","fff0af")))
    p.v[:]=.86
    p.rect(5,6,379,250,.16)
    p.rect(7,8,377,248,.81)
    p.rect(11,11,373,42,.49,True)
    p.word("06",18,18,2.38,2.4,.09)
    p.line(57,15,57,38,1.3,1)
    p.word("RETTUNG / BAHN 17",68,18,2.18,2.38,.98,False,1.25)
    p.line(304,15,304,38,1.3,1)
    p.word("03:15",313,21,1.54,1.6,.02)
    p.rect(11,47,208,206,.13)
    for i in range(24):
        y=51+i*6.44
        p.path([(12+x,y+1.25*math.sin(x/6+i)+1.4*math.cos(x/10+1.6*i))
                for x in range(0,196,2)],p.rng.uniform(.8,2.1),p.rng.uniform(.31,.67))
    # Wet black hair, bandage, and a single eye looking sideways.
    for i in range(42):
        x=111+(-1 if i%2 else 1)*p.rng.uniform(17,34)
        p.path([(x+(i%2-.5)*t*2+3.1*math.sin(t*.56+i*.97),
                 94+t*3.1+p.rng.uniform(-1,1)) for t in range(26)],2.9,.05)
    p.oval(110,90,35,39,.04)
    p.oval(112,94,29,34,.76)
    p.oval(124,92,11,6,.04)
    p.oval(123,91,5,4,.98)
    p.oval(120,91,2.6,3,.14)
    p.path([(112,92),(107,102),(115,105)],2.5,.27)
    p.oval(113,116,7.5,8,.04)
    for y,m in ((68,-.16),(77,-.06),(87,-.33),(99,.28)):
        p.line(81,y,140,y+58*m,9,.94)
        for j in range(2,59,3):
            p.line(80+j,y+m*j-3,82+j,y+m*j+2,.85,p.rng.uniform(.32,.68))
    for j in range(16):
        for i in range(6):
            a=i*math.pi/3
            angle=a+.015*j
            # Foreshortened buoy.
            pts=[(111+(65+j)*math.cos(t/60+angle),145+(29+.45*j)*math.sin(t/60+angle))
                 for t in range(64)]
            p.path(pts,1.85,.51+.22*math.sin(j*.24) if i%2 else .97,i%2)
    for side in (-1,1):
        x=111+side*47
        p.path([(x,111),(x+side*11,132),(x,160)],18,.04)
        p.path([(x,112),(x+side*11,132),(x,160)],14,.84)
        for i in range(4):
            p.line(x-6+i*4,158,x-9+i*5,172-abs(i-2)*3,2.7,.9)
    p.line(110,181,80,205,5,.05)
    p.line(110,181,80,205,2.4,.84)
    p.rect(15,51,58,77,.53,True)
    p.word("17",22,55,2.6,2.46,1)
    for i,(tag,note) in enumerate([("WEST","LEINE HOLEN"),("OST","WINDE SICHERN"),
                                    ("MITTE","RING WERFEN"),("ZIEHEN","R]CKW[RTS GEHEN")]):
        y=47+41*i
        p.rect(214,y,373,y+36,.22)
        p.oval(230,y+18,11,11,.59,True)
        p.word(str(i+1),226,y+12,1.63,1.77,.04)
        p.word(tag,249,y+4,1.74,1.77,.97,True)
        p.word(note,249,y+21,1.28,1.43,.93)
    p.rect(11,212,373,244,.1)
    p.word("BEIM ZIEHEN ZUM RING SEHEN",24,221,1.98,2.09,.98)
    p.develop()
    return p
