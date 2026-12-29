.include "macro.inc"

.section .data, "wa"
.balign 16

dlabel g_adRspAudioTextMicrocode
dlabel g_adRspAudioTextMicrocode
    .incbin "xg1-us-image.bin", 0x2B610, 0xD0
.section .data.rspaudio, "wa"
    .incbin "xg1-us-image.bin", 0x2B76C, 0x34
.section .data.rspaudio.tail, "wa"
    .incbin "xg1-us-image.bin", 0x2B860, 0xBD0
.section .data.rspgraphics, "wa"
.balign 16
dlabel g_adRspDefaultGraphicsTextMicrocode
dlabel g_adRspDefaultGraphicsTextMicrocode
    .incbin "xg1-us-image.bin", 0x2C500, 0x3B80
dlabel g_RspAlternateGraphicsTextMicrocode
dlabel g_RspAlternateGraphicsTextMicrocode
    .incbin "xg1-us-image.bin", 0x30080, 0xF70
