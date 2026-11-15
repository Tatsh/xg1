.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8008ED24
    .incbin "xg1-us-image.bin", 0x43924, 0xC
