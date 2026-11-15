.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800706CC
    .incbin "xg1-us-image.bin", 0x252CC, 0x4
