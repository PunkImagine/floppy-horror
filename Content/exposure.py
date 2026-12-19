"""Patient 17, fluoroscopy on a blue plate with three grease-pencil marks."""
import math
from printshop import Press,palette


def anatomy(p):
    for x in range(10,218,10):
        p.line(x,34,x,220,.45,.31)
    for y in range(34,220,10):
        p.line(9,y,215,y,.45,.31)
    p.oval(107,121,94,93,.22)
    p.oval(107,121,85,85,.12)
    p.oval(107,121,80,81,.24)
    p.oval(107,121,78.6,79.7,.04)
    p.oval(110,121,65,68,.13)
    for k in range(64):
        t=k*math.pi/32
        a=82
        b=84 if k%4 else 87
        p.line(107+a*math.cos(t),121+a*math.sin(t),107+b*math.cos(t),121+b*math.sin(t),.82,.64)
    for i in range(21):
        y=106+i*5.2
        x=107+5*math.sin(i*.22)
        p.oval(x,y,7.4,3.8,.22)
        p.oval(x,y,5.3,1.9,.61)
        p.rect(x-1,y-2,x+2,y+2,.84)
    for s in (-1,1):
        p.oval(108+s*27,168,22,44,.27)
        p.oval(109+s*26,167,19,41,.16)
        p.path([(107,132),(113+s*29,117),(111+s*53,120),(109+s*64,137)],5,.54)
        p.path([(107,130),(113+s*29,115),(111+s*53,118),(109+s*64,136)],1,.84)
        p.oval(112+s*55,127,7,9,.65)
        p.line(112+s*55,131,112+s*77,198,7,.35)
        p.line(112+s*55,131,112+s*77,198,4,.72)
        p.line(111+s*55,132,111+s*76,198,1,.21)
        for i in range(11):
            w=29+20*math.sin(math.pi*i/13)
            y=124+7*i
            rib=[(111+s*4,y),(110+s*w*.64,y-3),(110+s*w,y+5),
                 (108+s*w*.78,y+11),(110+s*13,y+15)]
            p.path(rib,3.4,.51)
            p.path(rib,1.4,.79-i*.017)
    # A head slightly off the line of the vertebrae.
    p.oval(98,78,33,40,.76)
    p.oval(98,79,31,37,.34)
    p.poly([(76,82),(123,79),(119,114),(108,124),(92,122),(80,107)],.69)
    for i in range(8):
        y=90+i*4
        p.line(80+i,y+1,114,y-5,.74,.3)
    p.oval(99,101,12,19,.07)
    p.oval(102,106,7.6,11,.16)
    for s in (-1,1):
        x=97+s*14
        p.oval(x,77-s*3,11,14,.91)
        p.oval(x,77-s*3,9,12,.02)
        p.oval(x-2,76-s*3,1.9,1.9,.83)
        for i in range(5):
            p.line(99+s*(9-i*.93),90+i*5,99+s*6,92+i*4,1.3,.81)
    p.poly([(96,75),(91,89),(101,87)],.15)
    for i in range(9):
        x=65+i*7
        p.line(x,51-i*.72,x+4,65-i*.65,2.1,.71)
    p.path([(97,38),(91,45),(102,52),(95,59),(101,69)],1.26,.14)
    # The radiographer circled a second, smaller outline in the chest.
    p.oval(129,164,9,11,.46)
    p.oval(126,161,3,3,.04)
    p.oval(132,161,3,3,.04)
    p.oval(129,168,2,4,.07)
    for k in range(2):
        p.arc(128+k,163-k,19+k,-1.7,4.14,1.25,.84,True)
    p.path([(147,166),(173,166),(187,149),(209,149)],1.5,.9,True)
    p.word("17",185,134,1.85,1.71,.9,True)
    p.line(25,107,208,107,.8,.87,True)
    p.line(155,35,155,216,.7,.76,True)
    p.word("L",15,41,2,2,.81)
    p.word("R",185,41,2,2,.81)


def print_plate():
    p=Press(2163,palette(("01050c","0c1e39","345676","6ca3bf","d5fffa"),
                         ("260e1e","702124","d64426","ff8a43","fff5bb")))
    p.v[:]=.048
    anatomy(p)
    p.rect(211,30,383,226,.061)
    p.rect(6,4,50,27,.88)
    p.word("17",16,8,2.09,2.03,.04)
    p.word("LICHTTHERAPIE",61,9,1.83,1.87,.91,False,2)
    p.word("03:15",303,9,2,1.87,.91,True,2)
    p.rect(211,37,371,60,.72,True)
    p.word("DREI BLITZE",220,44,1.86,1.29,.04,False,2)
    for i,(tag,direction) in enumerate([("A","DIREKT"),("B","SPIEGEL"),("C","DIREKT")]):
        y=77+i*32
        p.rect(215,y-8,238,y+14,.73)
        p.word(tag,220,y-3,2.22,1.86,.11)
        p.word(direction,252,y-3,1.94,1.86,.94,i==1,2)
        p.line(215,y+19,365,y+19,.71,.46)
    p.word("AN DER MARKE",220,171,1.72,1.36,.86)
    p.word("SIE ANLEUCHTEN",220,189,1.58,1.39,.86)
    p.word("E   AUSL\\SEN",220,207,1.77,1.33,.86,True)
    p.rect(8,227,376,250,.79)
    p.word("IM DUNKELN KOMMT SIE N[HER.",21,232,1.94,1.67,.07,False,1.5)
    for i in range(15):
        x=p.rng.uniform(3,204)
        y=p.rng.uniform(28,186)
        p.line(x,y,x+.38,y+p.rng.uniform(11,54),.44,.86)
    p.develop()
    return p
