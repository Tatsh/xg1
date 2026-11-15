.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80091DBC
    .incbin "xg1-us-image.bin", 0x469BC, 0x4
