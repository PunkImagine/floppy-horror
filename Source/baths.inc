include fixtures.inc
include lobby.inc
include pool.inc
include wings.inc
include filters.inc
.code
MakeBaths proc
    call Lobby
    call Hall
    call Lockers
    call ShowerRoom
    call Filters
    ret
MakeBaths endp
