"""Flood integer centimetres in horizontal runs, independently of the AI grid."""
from collections import defaultdict
from math import isqrt

from endurance import rectangles, in_baths, START, levels, within_floor
from measure import check, must_fail


def flood(walls, radius, start):
    # Include the exterior. A missing section of wall must not turn into a
    # successful containment test just because the scan stopped at the door.
    blocked = defaultdict(list)
    for x0, y0, x1, y1 in walls:
        for y in range(int(y0)-radius+1, int(y1)+radius):
            dy = max(int(y0)-y, y-int(y1), 0)
            dx = isqrt(radius*radius-1-dy*dy)
            blocked[y].append((int(x0)-dx, int(x1)+dx))
    west, east = min(int(b[0]) for b in walls)-radius-1, max(int(b[2]) for b in walls)+radius+1
    graph = defaultdict(list)
    seed = None
    previous = []
    for y in range(min(blocked)-1, max(blocked)+2):
        x = west
        current = []
        for left, right in sorted(blocked[y])+[(east+1, east+1)]:
            if left > x:
                node = (y, x, left-1)
                current.append(node)
                if y == start[1] and x <= start[0] < left:
                    seed = node
                for other in previous:
                    if other[2] >= x and other[1] < left:
                        graph[other].append(node)
                        graph[node].append(other)
            x = max(x, right+1)
        previous = current
    check(seed, "Start liegt im Hindernis")
    pending = [seed]
    visited = {seed}
    for node in pending:
        for other in graph[node]:
            if other not in visited:
                visited.add(other)
                pending.append(other)
    return visited


def contained(spans, inside):
    for y, left, right in spans:
        check(inside(left, y) and inside(right, y), f"Außenbereich über Zeile {y} erreichbar")


def navigation(grid, spans, seed=(-210,2730), inside=in_baths):
    free = {(i % 256 * 20 - 2490, i // 256 * 20 - 390) for i, v in enumerate(grid) if not v}
    pending = [seed]
    check(pending[0] in free, "Start des Bademeisters nicht begehbar")
    connected = set(pending)
    for x, y in pending:
        for cell in ((x+20, y), (x, y+20), (x-20, y), (x, y-20)):
            if cell in free and cell not in connected:
                connected.add(cell)
                pending.append(cell)
    check(connected == {p for p in free if inside(*p)}, "Unterbrochenes Wegenetz")
    # Include both roundings at ties. The game checks the centre first,
    # then its four direct and four diagonal neighbours, in that order.
    targets = set()
    for y, left, right in spans:
        for gy in range((y-1)//20*20+10, y//20*20+11, 20):
            targets.update((gx, gy) for gx in range((left-1)//20*20+10, right//20*20+11, 20))
    for x, y in targets:
        for dx, dy in ((0,0), (20,0), (0,20), (-20,0), (0,-20),
                       (20,20), (-20,20), (-20,-20), (20,-20)):
            node = (x+dx, y+dy)
            if node in free:
                check(node in connected, "Ziel außerhalb des Wegenetzes")
                break
        else:
            raise ValueError(f"Kein Wegpunkt bei {x}, {y}")
    return len(connected), len(targets)


def self_test():
    box = [(-6, -6, -5, 6), (5, -6, 6, 6), (-5, -6, 5, -5), (-5, 5, 5, 6)]
    spans = flood(box, 2, (0, 0))
    check(spans == {(y, -3, 3) for y in range(-3, 4)}, "Fehler im Prüfraum")
    inside = lambda x, y: abs(x) <= 5 and abs(y) <= 5
    contained(spans, inside)
    must_fail(lambda bad: contained(bad, inside), flood(box[:-1], 2, (0, 0)))
    grid = bytearray([1])*(256*270)
    grid[156*256+114] = 0
    navigation(grid, [(2730, -210, -210)])
    must_fail(lambda sample: navigation(grid, sample), [(2730, -150, -150)])


def inspect(work):
    walls = list(rectangles((work/"walls.bin").read_bytes()))
    for radius, start in ((24, START), (18, (-219, 2738))):
        spans = flood(walls, radius, start)
        contained(spans, in_baths)
        for x, y in (START, (-1780, 2850), (2140, 1726), (0, 4580), (-2200, 1260), (0, 1070)):
            check(any(row == y and left <= x <= right for row, left, right in spans),
                  f"Ziel {x}, {y} vom Start nicht erreichbar")
        n = sum(right-left+1 for _, left, right in spans)
        print(f"Radius {radius} cm, {n} verbundene Zentimeterpunkte, alle innerhalb des Bads")
        if radius == 24:
            nodes, targets = navigation((work/"grid.bin").read_bytes(), spans)
            print(f"{nodes} verbundene Wegpunkte im Bad für {targets} Zielzellen")

    offices = [((-1530,2150),(588,4150),(1250,4150),(1912,4150),(-1610,4250)),
               ((-1610,794),(-1775,4050),(1703,450),(180,4050),(-392,2952),
                (-1158,4345),(725,2390),(-1842,3042)),
               ((0,674),(-1690,2000),(-1690,4259),(1660,580),(510,3150),(-933,1490),(-18,1715)),
               ((0,674),(-1600,1720),(1530,1275),(-1640,4150),(1510,4150),(-480,3280),
                (-1988,820),(473,2492),(-1251,3125),(0,4340),(0,2280)),
               ((0,575),(-1560,975),(1360,1820),(-1190,2688),(1410,3610),(-1470,4190)),
               ((-1060,640),(-1680,3380),(1690,2990),(0,1730),(1250,4190)),
               ((-1540,970),(-436,1730),(0,1730),(1730,2930),(-1640,4180),
                (-1770,1920),(1550,1790),(-1355,3480),(0,4090)),
               ((0,660),(0,1900),(-1620,4160),(1620,4160),(0,3210))]
    for k,(b,g) in enumerate(levels((work/"floors.bin").read_bytes())[1:]):
        for radius in (24,18):
            spans=flood(b,radius,(0,160))
            contained(spans,within_floor)
            for x,y in offices[k]:
                check(any(row==y and left<=x<=right for row,left,right in spans),
                      f"Ziel {x}, {y} in Etage {k+1} unerreichbar")
            if radius==24:
                nodes,targets=navigation(g,spans,(10,170),within_floor)
                print(f"Etage {k+1} mit {nodes} Wegpunkten für {targets} Zielzellen")
