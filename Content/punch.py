"""Two linked drum tickets. One number punched through both halves."""
import math
from printshop import Press,palette


def print_plate():
    p=Press(8078,palette(("030c13","1f3535","517970","b2b497","f8ecd0"),
                        ("20030f","812022","ed5135","f09745","ffedb5")))
    p.v[:]=.07
    # Tarnished brass sunburst, two perforated tickets.
    for i in range(75):
        ang=i*math.tau/75
        p.line(193,124,193+241*math.cos(ang),124+181*math.sin(ang),1.25,.27,True)
    p.rect(10,9,375,243,.08)
    p.rect(13,11,372,241,.77)
    p.rect(17,15,368,51,.24)
    p.word("LETZTE AUSGABE",27,24,2.4,2.48,.93,False,1.56)
    p.word("08",318,21,3.55,3.34,.74,True)
    for i in range(2):
        x=17+i*178
        p.rect(x,54,x+172,184,.93)
        p.rect(x+3,57,x+169,180,.55,not i)
        p.rect(x+5,59,x+167,178,.93)
        p.word(("ICH GEHE","SIE GEHT")[i],x+12,65,2.42,2.39,.14)
        p.word(("SIE BLEIBT","ICH BLEIBE")[i],x+13,162,1.45,1.69,.13)
        p.oval(x+61,107,15,18,.24)
        p.poly([(x+42,155),(x+50,127),(x+75,121),(x+86,155)],.22)
        p.rect(x+34,108,x+86,112,.93)
        p.line(x+39,144,x+79,149,3,.67,True)
        p.oval(x+121,107,15,18,.23)
        p.poly([(x+99,155),(x+107,128),(x+135,123),(x+144,155)],.23)
        p.path([(x+101,121),(x+106,97),(x+118,91),(x+134,99),(x+142,120)],5,.14)
        p.line(x+102,111,x+138,101,6,.93)
        p.line(x+107,112,x+134,115,3,.93)
        # One swimmer is behind bars. The other passes through a cut
        # in the iron turnstile.
        for j in range(6):
            a=x+97-60*i+j*10
            p.line(a,88,a,156,3.9,.45,True)
            p.line(a+1,88,a+1,156,.7,.84,True)
        p.line(x+25,86,x+154,86,1.2,.27)
        p.line(x+25,156,x+154,156,1.2,.27)
    for cy in range(57,186,8):
        p.oval(192,cy,1.7,2.4,.16)
    p.oval(192,122,37,37,.1)
    p.oval(192,122,34,34,.76,True)
    p.oval(192,122,31,31,.38,True)
    p.oval(192,122,28,28,.64,True)
    p.oval(192,103,4.7,4.7,.1)
    p.word("17",172,111,3.6,3.5,.1)
    p.line(172,139,210,139,2.2,.88,True)
    p.rect(17,189,367,237,.18)
    p.word("EINE MARKE. EIN AUSGANG.",28,195,2.07,1.9,.98)
    p.word("UHR AUF DEN LETZTEN HILFERUF STELLEN",28,216,1.44,1.69,.91,True)
    for x in (11,374):
        for y in range(22,241,20):
            p.oval(x,y,4.7,4.7,.1)
    p.develop()
    return p
