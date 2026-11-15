.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8009161C
    .incbin "xg1-us-image.bin", 0x4621C, 0x4
