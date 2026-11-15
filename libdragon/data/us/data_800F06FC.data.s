.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800F06FC
    .incbin "xg1-us-image.bin", 0xA52FC, 0x4
