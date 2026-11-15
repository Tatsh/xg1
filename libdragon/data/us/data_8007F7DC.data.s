.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007F7DC
    .incbin "xg1-us-image.bin", 0x343DC, 0x4
