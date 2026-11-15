.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80089AEC
    .incbin "xg1-us-image.bin", 0x3E6EC, 0x4
