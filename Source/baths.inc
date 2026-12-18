include fixtures.inc
include lobby.inc
include pool.inc
include wings.inc
include filters.inc
include valves.inc
include outside.inc
.code
MakeBaths proc
    call Lobby
    call Hall
    call Lockers
    call ShowerRoom
    call Filters
    call Stations
    call Street
    ret
MakeBaths endp
