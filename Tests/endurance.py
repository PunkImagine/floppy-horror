"""Recheck the recorded 60 Hz simulation independently of the game's Blocked routine."""
from collections import defaultdict
from math import floor, hypot
from struct import Struct

from measure import check, must_fail

POSE = Struct("<4I4f8I")
BOX = Struct("<8fI12x")
TOTALS = Struct("<16I")
ZONE = Struct("<3Ii11If")
FLOOR = Struct("<5I")
TITLE, PLAY, GRAB, LOSS, WIN = range(5)
START = (38, -119)
ROUND = [(WIN, (1, 3, 7)), (LOSS, ()), (WIN, (2, 6, 7)), (LOSS, ())]
OTHER_ORDERS = [(WIN, (2, 3, 7)), (LOSS, ()), (WIN, (1, 5, 7)), (LOSS, ()),
                (WIN, (4, 5, 7)), (LOSS, ()), (WIN, (4, 6, 7)), (LOSS, ())]
MARATHON = ROUND + OTHER_ORDERS + ROUND*2


def rectangles(raw):
    check(len(raw) and len(raw) % BOX.size == 0, "Ungültige Wandliste")
    for x, y, z, _, right, top, ceiling, _, flags in BOX.iter_unpack(raw):
        if flags & 1:
            check(x < right and y < top and z < ceiling, "Entarteter Kollisionskörper")
            yield x, y, right, top


def in_baths(x, y):
    return ((-320 <= x <= 320 and -200 <= y <= 840)
            or (-2330 <= x <= 2330 and 840 <= y <= 3040)
            or (-900 <= x <= 900 and 3040 <= y <= 4770))


def index_boxes(walls):
    bins = defaultdict(list)
    for box in walls:
        x, y, right, top = box
        for i in range(floor((x-24)/128), floor((right+24)/128)+1):
            for j in range(floor((y-24)/128), floor((top+24)/128)+1):
                bins[i, j].append(box)
    return bins


def within_floor(x,y):
    return -2200 <= x <= 2200 and 0 <= y <= 4500


def levels(data):
    found = []
    pos = 0
    while pos < len(data):
        check(len(data)-pos >= FLOOR.size, "Unvollständiger Grundriss")
        faces,count,lights,lux,free = FLOOR.unpack_from(data,pos)
        check(min(faces,count,lights,lux,free)>0 and lux<=4194304, "Ungültige Raumdaten")
        pos += FLOOR.size
        walls = list(rectangles(data[pos:pos+count*BOX.size]))
        pos += count*BOX.size
        grid = data[pos:pos+256*270]
        check(len(grid)==256*270 and grid.count(0)==free, "Fehlerhaftes Wegenetz")
        found.append((walls,grid))
        pos += len(grid)
    return found


def clearance(bins, point, radius, inside=in_baths):
    x, y = point
    if not inside(x, y):
        return False
    for left, bottom, right, top in bins[floor(x/128), floor(y/128)]:
        dx = max(left-x, 0, x-right)
        dy = max(bottom-y, 0, y-top)
        if dx*dx + dy*dy < radius*radius - 0.001:
            return False
    return True


def confirm_sequence(rounds, flag):
    expected = {"-finish": ROUND[:1], "-loss": ROUND[1:2], "-journey": ROUND[2:3],
                "-ambush": [(LOSS,(1,))], "-kiting": ROUND[1:2], "-interiors":[(WIN,(4,6,7))],
                "-bounds": ROUND[3:], "-corner": ROUND[3:], "-dive": ROUND[3:], "-marathon": MARATHON}
    check(rounds == expected.get(flag, []), f"Unerwartete Spielenden oder Ventilfolge in {flag}")


def confirm_gates(finishes, flag):
    # The route mirrors mouse motion at the fork, never the gate state.
    order = [2,3]*5 if flag=="-marathon" else [3] if flag=="-journey" else [2]
    check([f[0] for f in finishes] == order,"Falscher Ausgang oder Reihenfolge")
    for gate,areas,prints,started,stations,errors,heard in finishes:
        check(areas==prints==started==heard==511 and not errors
              and stations==(19 | 1<<gate), "Schluss ohne vollständige Belege oder Klänge")


def appearance(player, hunter):
    x, y = player
    expected_x = 219 if round(hypot(x+219, y-2738)) < 219 else -219
    check(hunter == (expected_x, 2738) and round(hypot(x-expected_x, y-2738)) >= 219,
          "Erscheinen zu nah an der Spielfigur oder auf der falschen Turmseite")


def breath_after(energy, locked, keys, age):
    # Recovery follows the current round, including after an odd-length run.
    walking = (keys & 3) in (1, 2) or (keys & 12) in (4, 8)
    if energy >= 95:
        locked = False
    if walking and keys & 32 and not locked and energy:
        return energy-1, energy == 1
    return min(300, energy + int(age % 2 == 0)), locked


def verify_breath(previous, locked, keys, age, measured):
    expected, locked = breath_after(previous, locked, keys, age)
    check(expected == measured, f"Ausdauer bei Rundenschritt {age}: {measured} statt {expected}")
    return locked


def self_test():
    check(verify_breath(1, False, 33, 1, 0), "Laufsperre fehlt")
    check(verify_breath(93, True, 33, 2, 94), "Erholung fehlt")
    check(not verify_breath(95, True, 33, 3, 94), "Sprint bleibt gesperrt")
    check(not verify_breath(96, False, 1, 235, 96), "Erholung verschoben")
    must_fail(lambda n: verify_breath(96, False, 1, 235, n), 97)
    bins = index_boxes([(0, 0, 80, 100)])

    def player(point):
        check(clearance(bins, point, 24), "Kollision")

    player((-24, 50))
    player((-18, -16))
    check(clearance(bins, (-18, 30), 18), "Gegnerradius")
    for point in [(-23.99, 50), (-18, -15), (10, 10), (2000, 0), (float("nan"), 0)]:
        must_fail(player, point)
    confirm_sequence(MARATHON, "-marathon")
    must_fail(lambda seq: confirm_sequence(seq, "-marathon"), ROUND*5)
    must_fail(lambda seq: confirm_sequence(seq, "-marathon"), MARATHON[:-1])
    must_fail(lambda seq: confirm_sequence(seq, "-marathon"), MARATHON[::-1])
    pair = [(2,511,511,511,23,0,511),(3,511,511,511,27,0,511)]
    confirm_gates(pair*5,"-marathon")
    must_fail(lambda bad: confirm_gates(bad,"-marathon"),pair[::-1]*5)
    must_fail(lambda bad: confirm_gates(bad,"-finish"),[pair[0][:-1]+(255,)])
    appearance((-217.5, 2738.94), (219, 2738))
    appearance((219, 2738), (-219, 2738))
    must_fail(lambda h: appearance((-217.5, 2738.94), h), (-219, 2738))


def audit(work, flag, path, game):
    walls = list(rectangles((work/"walls.bin").read_bytes()))
    rooms = levels((work/"floors.bin").read_bytes())
    check(len(rooms)==9 and rooms[0][0]==walls,"Grundrisse fehlen")
    bins = [index_boxes(b) for b,_ in rooms]
    zones = (work/"zones.bin").read_bytes()
    counts = TOTALS.unpack((work/"totals.bin").read_bytes())
    ticks, faults, first, stall, failures, steps, events, wins, losses, resets, whistles, turns, overflow, drops, free, lux = counts
    check(ticks == path[-1][0] and not (faults or first or stall or failures), "Kollision oder Wegsuche")
    grid = (work/"grid.bin").read_bytes()
    check(len(grid) == 256*270 and grid.count(0) == free > 0 and 0 < lux <= 4*4194304,
          "Ungültige Welt")
    check(not overflow and not drops, "Stimmen- oder Ausgabepuffer erschöpft")
    data = (work/"motion.bin").read_bytes()
    check(len(zones) == ticks*ZONE.size and len(data) == ticks * POSE.size, "Unvollständige Bewegungsdaten")
    segment = 0
    old_state = None
    locked = False
    last_mask = restarts = openings = pursuit_ticks = 0
    rounds, valves, finishes = [], [], []
    prior_hide = prev_level = 0
    details = (work/"events.bin").read_bytes()
    for i, record in enumerate(POSE.iter_unpack(data), 1):
        tick, state, keys, age, x, y, hx, hy, hunt, seen, heard, node, mask, errors, stamina, stun = record
        p, h = (x, y), (hx, hy)
        z = ZONE.unpack_from(zones,(i-1)*ZONE.size)
        level = z[0]
        check(level < len(rooms), "Ungültige Etage")
        inside = within_floor if level else in_baths
        check(tick == i and state <= WIN and keys == path[segment][1], f"Eingabe bei Schritt {i}")
        check(stamina <= 300 and stun <= 224 and not errors and hunt <= 2
              and seen <= 1 and heard <= 1 and node < 256*270, f"Zustand bei Schritt {i}")
        check(clearance(bins[level], p, 24, inside), f"Spieler bei Schritt {i} in Wand oder außerhalb der Welt")
        check((not hunt and level) or clearance(bins[level], h, 18, inside), f"Gegner bei Schritt {i} in Wand oder außerhalb der Welt")
        if hunt:
            check(hypot(x-hx, y-hy) >= 61.999, f"Figuren überlappen sich in Schritt {i}")
        if state == GRAB:
            check(62 <= hypot(x-hx, y-hy) < 98, f"Abstand beim Zugriff in Schritt {i}")
        if old_state is not None:
            if old_state != PLAY and state == PLAY:
                check(old_state in (TITLE, LOSS, WIN) and age == mask == hunt == stun == 0
                      and p == START and stamina == 300 and h == (-219, 2738), f"Start bei Schritt {i}")
                restarts += old_state != TITLE
                valves = []
                locked = False
            elif prev_level != level:
                check(old_state == PLAY and age == prior_age+1 and keys & 16 and mask == 7
                      and not hunt and not z[1] and stamina == 300 and not prior_hide,
                      f"Ungültiger Wechsel bei Schritt {i}")
                if level:
                    check(state==PLAY and level==prev_level+1 and p==(0,160) and not z[2]
                          and z[5]==(2<<level)-1, "Falsche Schleuse")
                else:
                    check(prev_level==len(rooms)-1 and state==WIN and p==START and prior_zone[2]==7, "Falscher Ausgang")
                    finishes.append((prior_zone[3], *prior_zone[5:11]))
                    rounds.append((state,tuple(valves)))
                locked = False
            else:
                check(hypot(x-px, y-py) <= 5.851, f"Positionssprung der Spielfigur bei Schritt {i}")
                if level and state==PLAY:
                    check(z[1]==prior_zone[1]+1,"Fehlerhafte Etagenzeit")
                if hunt and not prior_hunt:
                    if level==2:
                        check(h==(-551,1560) and keys&1024 and z[2]==3,"Sucher ohne Ruf")
                    elif level==3:
                        check(h==(728,173) and keys&16 and z[2]==1,"Patientin ohne Akte")
                    elif level==4:
                        check(h==(0,4340) and keys&16 and z[2] in (3,9),"Wache ohne Sicherungsentnahme")
                    elif level==7:
                        check(h==(0,4090) and keys&16 and z[2]==3,"Wache vor dem Einlegen der Akte")
                    else:
                        appearance(p, h)
                else:
                    check(hypot(hx-gx, hy-gy) <= 5.748, f"Positionssprung des Gegners bei Schritt {i}")
                check(age == prior_age + (old_state == PLAY), f"Spielzeit bei Schritt {i}")
                if old_state == PLAY:
                    locked = verify_breath(prior_stamina, locked, 0 if prior_hide else keys, age, stamina)
                    if prior_hide:
                        check((x,y)==(px,py), "Ortswechsel im Versteck")
                if mask != last_mask:
                    check(mask <= 7 and mask > last_mask and (mask ^ last_mask) in (1, 2, 4)
                          and keys & 16 and state == PLAY, f"Ventil bei Schritt {i}")
                    valves.append(mask)
                    openings += 1
                if old_state != state:
                    check((old_state, state) in ((PLAY, GRAB), (GRAB, LOSS), (PLAY, WIN)),
                          f"Unzulässiger Zustandswechsel bei Schritt {i}")
                    if state in (WIN, LOSS):
                        rounds.append((state, tuple(valves)))
        if hunt == 2 and state == PLAY:
            pursuit_ticks += 1
        if i == path[segment][0]:
            row, info = path[segment], game[segment]
            check((round(x), round(y), state) == (*row[2:4], row[7])
                  and (mask, hunt, round(hx), round(hy)) == (info[0], *info[3:6]),
                  f"Widerspruch im Wegprotokoll bei Schritt {i}")
            segment += 1
        px, py, gx, gy = x, y, hx, hy
        prev_level,prior_zone = level,z
        prior_hide = details[(i-1)*64+12]
        prior_stamina = stamina
        prior_age, old_state, last_mask, prior_hunt = age, state, mask, hunt
    confirm_sequence(rounds, flag)
    check(segment == len(path) and wins == sum(s == WIN for s, _ in rounds)
          and len(rounds) == wins + losses == resets == restarts
          and (wins, losses, resets) == game[-1][8:11] and turns == openings,
          "Abweichende Gesamtzahlen")
    if wins:
        confirm_gates(finishes,flag)
    if rounds:
        check(steps and events and pursuit_ticks, "Kein aktiver Gegner")
    if flag == "-marathon":
        check(len({order for state, order in rounds if state == WIN}) == 6,
              "Die sechs Ventilfolgen fehlen im Dauerlauf")
        check(ticks >= 40*3600 and whistles >= 5 and path[-1][4] >= 5000,
              "Dauerlauf ohne ausreichende Spielzeit, Pfeife oder Wandkontakte")
    print(f"{ticks} Positionen pro Figur, {sum(len(b) for b,_ in rooms)} Hindernisse, {pursuit_ticks} Schritte Verfolgung, "
          f"{wins} Siege, {losses} Niederlagen, {resets} Neustarts")
