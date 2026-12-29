/* The graphics task keeps the display list cursor in $26. The DMA helper
 * takes the transfer length minus one and leaves the transfer in flight.
 */
    .set noreorder
    .set noat
    .equ DISPLAY_LIST_BUFFER, 0x9a0
    .equ DISPLAY_LIST_BATCH_BYTES, 40 * 8
    .equ RspGraphicsReadDma, 0x0400113c

    .section .rspgraphics, "a"
    .balign 4
    .globl g_abRspGraphicsLoadDisplayList
    .type g_abRspGraphicsLoadDisplayList, @object
g_abRspGraphicsLoadDisplayList:
    addi       $28, $zero, DISPLAY_LIST_BUFFER + DISPLAY_LIST_BATCH_BYTES
    add        $21, $zero, $ra
    addi       $20, $zero, DISPLAY_LIST_BUFFER
    add        $19, $zero, $26
    addi       $26, $26, DISPLAY_LIST_BATCH_BYTES
    jal        RspGraphicsReadDma
    addi       $18, $zero, DISPLAY_LIST_BATCH_BYTES - 1
    jr         $21
    addi       $27, $zero, DISPLAY_LIST_BUFFER
    .size g_abRspGraphicsLoadDisplayList, . - g_abRspGraphicsLoadDisplayList
