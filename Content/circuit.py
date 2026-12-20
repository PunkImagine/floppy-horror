"""Faded safety poster. A lineman has overwritten the pump order in grease pencil."""
import math
from printshop import Press,palette


def fuse(p,x,y,live):
    p.rect(x-11,y-20,x+11,y+20,.08)
    for i in range(-9,10):
        p.line(x+i,y-18,x+i,y+18,1.4,.51+.35*math.cos(.23*i+1.23),live)
    for v in (-21,14):
        p.rect(x-11,y+v,x+11,y+v+8,.12)
        for u in (-8,-4,0,4,8):
            p.line(x+u,y+v+1,x+u,y+v+7,2,.61,True)
    p.rect(x-8,y-6,x+8,y+7,.15)
    p.word("R" if live else "W",x-3.5,y-3.5,1.3,1,.97,live)


def motor(p,x,y):
    # Axonometric cut through the winding and commutator.
    p.poly([(x-26,y+16),(x+34,y+19),(x+41,y+24),(x-22,y+24)],.21)
    for a in range(22):
        v=.08+.49*math.sin(math.pi*a/21)
        p.line(x-25,y-18+1.7*a,x+25,y-22+1.7*a,2,v)
    for i in range(8):
        k=x-22+i*5
        p.line(k,y-18-i*.5,k+2,y+17-i*.5,2,.07)
        p.line(k+2,y-19-i*.5,k+4,y-15-i*.5,1,.94)
    p.oval(x+21,y-4,17,20,.14)
    p.oval(x+21,y-4,15,18,.69)
    for i in range(20):
        a=math.pi*i*.1
        p.line(x+21+14*math.cos(a),y-4+17*math.sin(a),
               x+21+7*math.cos(a),y-4+8*math.sin(a),1.9,.26,True)
    p.oval(x+21,y-4,6,8,.01)
    p.rect(x+22,y-8,x+48,y+1,.32)
    p.line(x+22,y-7,x+47,y-7,1,.95)
    p.oval(x+48,y-3,4,5,.11)


def print_plate():
    p=Press(648,palette(("080d12","2c3b39","709286","bbd4b8","f6ffe9"),
                        ("300e15","85211b","e45021","f7973d","ffdda1")))
    p.v[:]=.12
    p.rect(5,5,379,250,.49)
    p.rect(7,7,377,248,.09)
    p.rect(9,9,375,37,.62,True)
    p.rect(10,10,47,36,.12)
    p.word("04",16,15,2.4,2.2,.95)
    p.word("MASCHINENHAUS",55,15,2.15,2.2,.02,False,1.6)
    p.word("BAHN  17",281,16,1.74,2,.06)
    p.word("NUR EINE SICHERUNG TRAGEN",18,46,1.62,1.53,.81)
    p.word("E",281,46,1.45,1.6,.93,True)
    p.word("EIN / AUS",298,47,1.22,1.35,.8)
    for k,color in enumerate(("ROT","WEISS")):
        y=99+k*70
        p.rect(11,y-33,371,y+32,.84)
        p.rect(14,y-30,44,y+29,.42,k==0)
        p.word(str(1+k),21,y-9,3,2.6,.05)
        fuse(p,64,y,k==0)
        p.word(color,86,y-16,2.07,1.93,.11)
        p.word("WEST" if k==0 else "NORDWEST",86,y+7,1.24,1.4,.18)
        for dy in (-9,0,9):
            p.path([(157,y+dy),(178,y+dy),(179,y),(193,y)],1.35,.23,k==0)
        p.poly([(190,y-8),(202,y),(190,y+8)],.17,k==0)
        if k:
            p.oval(236,y,24,24,.14)
            p.oval(236,y,21,21,.57)
            for i in range(6):
                a=i*math.pi/3
                p.path([(236+u*math.cos(a+u*.046),y+u*math.sin(a+u*.046))
                        for u in range(4,21)],3,.12)
            p.oval(236,y,5,5,.29,True)
            p.rect(246,y-24,268,y-16,.1)
            p.line(266,y-26,266,y-13,3,.12)
        else:
            motor(p,227,y)
        p.word("PUMPE" if k else "MOTOR",282,y-17,2.43,2.2,.05)
        p.word("NORDOST" if k else "OST",282,y+9,1.52,1.32,.19)
    p.word("TOR IN DER MITTE",15,211,1.53,1.38,.88)
    p.word("MIT MOTORSTROM OFFEN",15,228,1.32,1.29,.84)
    p.rect(185,205,370,244,.15,True)
    p.word("SIE WAR NOCH",201,211,1.8,1.51,.94,True)
    p.word("IM WASSER.",201,227,1.94,1.65,.91,True)
    p.path([(187,237),(223,243),(307,241),(366,238)],1.48,.69,True)
    # Screw heads with a failed insulator at the lower right.
    for x,y in [(11,11),(372,11),(12,245),(370,244)]:
        p.oval(x,y,3.8,3.8,.01)
        p.oval(x,y,2.7,2.7,.67)
        p.line(x-2,y+1.5,x+2,y-1.6,1,.03)
    for j in range(23):
        x=p.rng.uniform(355,377)
        p.line(x,243,x-1,243-p.rng.uniform(4,19),.6,.46,True)
    p.develop()
    return p
