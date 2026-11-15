.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008FAFC
    .incbin "xg1-us-image.bin", 0x446FC, 0x4
