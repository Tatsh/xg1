/* The graphics task keeps the display list cursor in $26. The DMA helper
 * takes the transfer length minus one and leaves the transfer in flight.
 */
    .set noreorder
    .set noat
    .equ DISPLAY_LIST_BUFFER, 0x9a0
    .equ DISPLAY_LIST_BATCH_BYTES, 40 * 8
    .equ SEGMENT_TABLE, 0x160
    .equ SEGMENT_INDEX_SHIFT, 24 - 2
    .equ SEGMENT_OFFSET_MASK, 15 * 4
    .equ RspGraphicsReadDma, 0x0400113c
    .equ RspGraphicsWaitForDma, 0x0400112c
    .equ OVERLAY_TABLE, 0
    .equ SEGMENT_ADDRESS_MASK, 0xb8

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

/* $30 selects an overlay descriptor in DMEM. Both DMA helpers overwrite $ra. */
    .globl g_abRspGraphicsLoadOverlay
    .type g_abRspGraphicsLoadOverlay, @object
g_abRspGraphicsLoadOverlay:
    add        $21, $zero, $ra
    lw         $19, OVERLAY_TABLE($30)
    lh         $18, OVERLAY_TABLE + 4($30)
    jal        RspGraphicsReadDma
    lh         $20, OVERLAY_TABLE + 6($30)
    jal        RspGraphicsWaitForDma
    nop
    jr         $21
    lw         $11, SEGMENT_ADDRESS_MASK($zero)
    .size g_abRspGraphicsLoadOverlay, . - g_abRspGraphicsLoadOverlay

/* $19 supplies the segmented address and receives the RDRAM address.
 * $11 masks off the segment byte. Each DMEM table entry spans four bytes.
 */
    .globl g_abRspGraphicsResolveSegmentAddress
    .type g_abRspGraphicsResolveSegmentAddress, @object
g_abRspGraphicsResolveSegmentAddress:
    srl        $12, $19, SEGMENT_INDEX_SHIFT
    andi       $12, $12, SEGMENT_OFFSET_MASK
    and        $19, $19, $11
    add        $13, $zero, $12
    lw         $12, SEGMENT_TABLE($13)
    jr         $ra
    add        $19, $19, $12
    .size g_abRspGraphicsResolveSegmentAddress, . - g_abRspGraphicsResolveSegmentAddress

/* Clear the DMA direction flag in $17 for the next RDRAM read. */
    .globl g_abRspGraphicsWaitForDma
    .type g_abRspGraphicsWaitForDma, @object
g_abRspGraphicsWaitForDma:
    mfc0       $11, $6
    bnez       $11, g_abRspGraphicsWaitForDma
    nop
    jr         $ra
RspGraphicsReadDmaEntry:
    add        $17, $zero, $zero
    .size g_abRspGraphicsWaitForDma, . - g_abRspGraphicsWaitForDma

    .equ DMA_READ_OFFSET, RspGraphicsReadDma - RspGraphicsWaitForDma
    .if DMA_READ_OFFSET - (RspGraphicsReadDmaEntry - g_abRspGraphicsWaitForDma)
    .error "The graphics DMA read entry moved in IMEM."
    .endif

/* Reads start in the delay slot above. Writers enter at the queue check
 * with $17 positive. Each return delay slot starts the transfer by writing
 * the length to SP_RD_LEN or SP_WR_LEN.
 */
    .globl g_abRspGraphicsDma
    .type g_abRspGraphicsDma, @object
g_abRspGraphicsDma:
    mfc0       $11, $5
    bnez       $11, g_abRspGraphicsDma
    nop
    mtc0       $20, $0
    bgtz       $17, .L_write
    mtc0       $19, $1
    jr         $ra
    mtc0       $18, $2
.L_write:
    jr         $ra
    mtc0       $18, $3
    .size g_abRspGraphicsDma, . - g_abRspGraphicsDma
