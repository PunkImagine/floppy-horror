; One simulation quantum of stereo at 48 kHz.
AUDIOFRAMES equ 800
CHUNK equ AUDIOFRAMES*4
.data?
mixBuffer dd AUDIOFRAMES dup(?)
.data
audioReady dd 0
include voices.inc
include tracks.inc
include reverb.inc
include acoustics.inc
include mixer.inc
