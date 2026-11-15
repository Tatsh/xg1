.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008F9EC
    .incbin "xg1-us-image.bin", 0x445EC, 0x4
