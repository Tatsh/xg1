.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80101D6C
    .incbin "xg1-us-image.bin", 0xB696C, 0x4
