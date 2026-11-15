.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8007E694
    .incbin "xg1-us-image.bin", 0x33294, 0xC
