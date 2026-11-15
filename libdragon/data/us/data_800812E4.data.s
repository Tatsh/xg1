.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800812E4
    .incbin "xg1-us-image.bin", 0x35EE4, 0xC
