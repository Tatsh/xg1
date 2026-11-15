.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8007E4E4
    .incbin "xg1-us-image.bin", 0x330E4, 0xC
