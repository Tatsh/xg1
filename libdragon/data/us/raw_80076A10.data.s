.include "macro.inc"

.section .data, "wa"
.balign 16

dlabel g_adRspAudioTextMicrocode
dlabel g_adRspAudioTextMicrocode
.section .data.rspaudio.tail, "wa"
    .incbin "xg1-us-image.bin", 0x2BA00, 0x9B0
.section .data.rspgraphics, "wa"
.balign 16
dlabel g_adRspDefaultGraphicsTextMicrocode
dlabel g_adRspDefaultGraphicsTextMicrocode
    .incbin "xg1-us-image.bin", 0x2C500, 0x8
.section .data.rspgraphics.1, "wa"
    .incbin "xg1-us-image.bin", 0x2C53C, 0xC
.section .data.rspgraphics.2, "wa"
    .incbin "xg1-us-image.bin", 0x2C664, 0x14
.section .data.rspgraphics.3, "wa"
    .incbin "xg1-us-image.bin", 0x2C86C, 0x2A4
.section .data.rspgraphics.4, "wa"
    .incbin "xg1-us-image.bin", 0x2CBF4, 0x348C
dlabel g_RspAlternateGraphicsTextMicrocode
dlabel g_RspAlternateGraphicsTextMicrocode
    .incbin "xg1-us-image.bin", 0x30080, 0xF70
