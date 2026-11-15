.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8007DBA4
    .incbin "xg1-us-image.bin", 0x327A4, 0xC
