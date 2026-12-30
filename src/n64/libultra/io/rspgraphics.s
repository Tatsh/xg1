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

    .equ OUTPUT_CURSOR, 0x18
    .equ OUTPUT_START, 0x40
    .equ OUTPUT_END, 0x44
    .equ COMMAND_BUFFER, 0xce0
    .equ DPC_DMA_BUSY, 0x400

/* $23 points past the last buffered command. Wait until the display processor
 * has consumed the destination range before the DMA write to RDRAM.
 */
    .globl g_abRspGraphicsFlushCommands
    .type g_abRspGraphicsFlushCommands, @object
g_abRspGraphicsFlushCommands:
    add        $21, $zero, $ra
    lw         $19, OUTPUT_CURSOR($29)
    addi       $18, $23, -COMMAND_BUFFER
    lw         $23, OUTPUT_END($29)
    blez       $18, .L_return
    add        $6, $19, $18
    sub        $6, $23, $6
    bgez       $6, .L_check_cursor
.L_wait_wrap:
    mfc0       $6, $11
    andi       $6, $6, DPC_DMA_BUSY
    bnez       $6, .L_wait_wrap
.L_read_cursor:
    mfc0       $23, $10
    lw         $19, OUTPUT_START($29)
    beq        $23, $19, .L_read_cursor
    nop
    mtc0       $19, $8
.L_check_cursor:
    mfc0       $23, $10
    sub        $6, $19, $23
    bgez       $6, .L_flush
    add        $6, $19, $18
    sub        $6, $6, $23
    bgez       $6, .L_check_cursor
    nop
.L_flush:
    add        $23, $19, $18
    addi       $18, $18, -1
    addi       $20, $zero, COMMAND_BUFFER
    jal        RspGraphicsReadDma + 4
    addi       $17, $zero, 1
    sw         $23, OUTPUT_CURSOR($29)
.L_return:
    jr         $21
    addi       $23, $zero, COMMAND_BUFFER
    .size g_abRspGraphicsFlushCommands, . - g_abRspGraphicsFlushCommands

/* The two callers also jump directly to the lookup with offsets in $1
 * through $3 and the triangle handler in $31 for the return jump.
 */
    .equ TRIANGLE_HANDLER, 0x396
    .equ VERTEX_TABLE, 0x31e
    .section .rspgraphics.commands, "a"
    .balign 4
    .globl g_abRspGraphicsLookupTriangleVertices
    .type g_abRspGraphicsLookupTriangleVertices, @object
g_abRspGraphicsLookupTriangleVertices:
    lh         $ra, TRIANGLE_HANDLER($zero)
    lbu        $1, -3($27)
    lbu        $2, -2($27)
    lbu        $3, -1($27)
    lhu        $1, VERTEX_TABLE($1)
    lhu        $2, VERTEX_TABLE($2)
    lhu        $3, VERTEX_TABLE($3)
    jr         $ra
    addi       $4, $1, 0
    .size g_abRspGraphicsLookupTriangleVertices, . - g_abRspGraphicsLookupTriangleVertices

/* Process the first three indices, then reuse the lookup for the second
 * triangle with its last two vertices in reverse order.
 */
    .equ RspGraphicsLookupTriangleVertices, 0x040011f8
    .equ RspGraphicsLookupVertexPointers, RspGraphicsLookupTriangleVertices + 16
    .equ TRIANGLE_PARAMETER, 0xbe
    .globl g_abRspGraphicsLookupTrianglePair
    .type g_abRspGraphicsLookupTrianglePair, @object
g_abRspGraphicsLookupTrianglePair:
    jal        RspGraphicsLookupTriangleVertices
    addi       $24, $ra, 0
    lbu        $1, -7($27)
    lbu        $2, -6($27)
    lbu        $3, -5($27)
    lh         $ra, TRIANGLE_HANDLER($zero)
    j          RspGraphicsLookupVertexPointers
    lh         $24, TRIANGLE_PARAMETER($zero)
    .size g_abRspGraphicsLookupTrianglePair, . - g_abRspGraphicsLookupTrianglePair

/* Reuse the first and third vertices with the fourth to complete the quadrangle. */
    .globl g_abRspGraphicsLookupSharedEdgeTriangles
    .type g_abRspGraphicsLookupSharedEdgeTriangles, @object
g_abRspGraphicsLookupSharedEdgeTriangles:
    jal        RspGraphicsLookupTriangleVertices
    addi       $24, $ra, 0
    lbu        $1, -3($27)
    lbu        $2, -1($27)
    lbu        $3, -4($27)
    lh         $ra, TRIANGLE_HANDLER($zero)
    j          RspGraphicsLookupVertexPointers
    lh         $24, TRIANGLE_PARAMETER($zero)
    .size g_abRspGraphicsLookupSharedEdgeTriangles, . - g_abRspGraphicsLookupSharedEdgeTriangles

/* PopMatrix does not change an empty stack. Otherwise it reloads the previous
 * 64-byte modelview matrix and combines it with the projection matrix again.
 * The matrix command stores the same v31 byte at MATRIX_CHANGED. A reader of
 * the byte has not been identified.
 */
    .equ SBV, 0x3a << 26
    .equ MATRIX_CHANGED, 0x1c
    .equ MATRIX_STACK_CURSOR, 0x24
    .equ TASK_DRAM_STACK, 0xfe0
    .equ MATRIX_BYTES, 64
    .equ MODELVIEW_MATRIX, 0x3e0
    .equ COMBINED_MATRIX, 0x460
    .equ RspGraphicsDispatch, 0x0400109c
    .equ RspGraphicsPopMatrix, 0x0400125c
    .equ RspGraphicsCombineMatrices, 0x04001650
    .globl g_abRspGraphicsPopMatrix
    .type g_abRspGraphicsPopMatrix, @object
g_abRspGraphicsPopMatrix:
    .word      SBV | (29 << 21) | (31 << 16) | (6 << 7) | MATRIX_CHANGED
    lw         $19, MATRIX_STACK_CURSOR($29)
    lw         $3, TASK_DRAM_STACK($zero)
    addi       $20, $zero, MODELVIEW_MATRIX
    sub        $3, $3, $19
    bgez       $3, g_abRspGraphicsPopMatrix + (RspGraphicsDispatch - RspGraphicsPopMatrix)
    addi       $19, $19, -MATRIX_BYTES
    jal        RspGraphicsReadDma
    addi       $18, $zero, MATRIX_BYTES - 1
    jal        RspGraphicsWaitForDma
    addi       $3, $zero, COMBINED_MATRIX
    j          RspGraphicsCombineMatrices
    sw         $19, MATRIX_STACK_CURSOR($29)
    .size g_abRspGraphicsPopMatrix, . - g_abRspGraphicsPopMatrix

/* MoveWord selects a DMEM base with the low command byte. The next two
 * bytes supply the unsigned offset from that base.
 */
    .equ MOVE_WORD_BASE_TABLE, 0x30e
    .globl g_abRspGraphicsMoveWord
    .type g_abRspGraphicsMoveWord, @object
g_abRspGraphicsMoveWord:
    lbu        $1, -5($27)
    lhu        $2, -7($27)
    lh         $5, MOVE_WORD_BASE_TABLE($1)
    add        $5, $5, $2
    j          RspGraphicsDispatch
    sw         $24, 0($5)
    .size g_abRspGraphicsMoveWord, . - g_abRspGraphicsMoveWord

    .equ GEOMETRY_MODE, 4
/* The texture enable bit occupies bit 1 in the geometry mode and bit 0 in the command. */
    .equ TEXTURE_COMMAND, 0x10
    .globl g_abRspGraphicsTexture
    .type g_abRspGraphicsTexture, @object
g_abRspGraphicsTexture:
    sw         $25, TEXTURE_COMMAND($29)
    sw         $24, TEXTURE_COMMAND + 4($29)
    lh         $2, GEOMETRY_MODE + 2($29)
    andi       $2, $2, 0xfffd
    andi       $3, $25, 1
    sll        $3, $3, 1
    or         $2, $2, $3
    j          RspGraphicsDispatch
    sh         $2, GEOMETRY_MODE + 2($29)
    .size g_abRspGraphicsTexture, . - g_abRspGraphicsTexture

/* SetOtherModeL skips the initial jump and its delay slot. The RDP receives both words
 * even when the command updates a single field.
 */
    .equ OTHER_MODE_HIGH, 8
    .equ OTHER_MODE_LOW, 12
    .equ RspGraphicsUpdateOtherMode, 0x040012d8
    .equ RspGraphicsEmitCommand, 0x040013b4
    .globl g_abRspGraphicsSetOtherMode
    .type g_abRspGraphicsSetOtherMode, @object
g_abRspGraphicsSetOtherMode:
    j          RspGraphicsUpdateOtherMode
    addi       $7, $29, OTHER_MODE_HIGH
    addi       $7, $29, OTHER_MODE_LOW
    lw         $3, 0($7)
    lbu        $5, -5($27)
    lbu        $6, -6($27)
    addi       $2, $zero, 1
    sll        $2, $2, $5
    addi       $2, $2, -1
    sll        $2, $2, $6
    nor        $2, $2, $zero
    and        $2, $2, $3
    or         $3, $2, $24
    sw         $3, 0($7)
    lw         $25, OTHER_MODE_HIGH($29)
    j          RspGraphicsEmitCommand
    lw         $24, OTHER_MODE_LOW($29)
    .size g_abRspGraphicsSetOtherMode, . - g_abRspGraphicsSetOtherMode

/* A shared clip plane across all vertices culls the display list. The first
 * stack load in EndDisplayList also fills the final branch delay slot.
 */
    .equ VERTEX_BYTES, 40
    .equ VERTEX_CLIP_FLAGS, 0x24
    .equ CLIP_PLANE_MASK, 0x7030
    .equ RspGraphicsCullDisplayList, 0x04001310
    .equ CULL_DISPATCH_OFFSET, RspGraphicsDispatch - RspGraphicsCullDisplayList
    .globl g_abRspGraphicsCullDisplayList
    .type g_abRspGraphicsCullDisplayList, @object
g_abRspGraphicsCullDisplayList:
    lhu        $25, VERTEX_TABLE($25)
    lhu        $24, VERTEX_TABLE($24)
    ori        $2, $zero, CLIP_PLANE_MASK
.L_check_vertex:
    lh         $3, VERTEX_CLIP_FLAGS($25)
    and        $2, $2, $3
    bne        $25, $24, .L_check_vertex
    addi       $25, $25, VERTEX_BYTES
    beqz       $2, g_abRspGraphicsCullDisplayList + CULL_DISPATCH_OFFSET
    .size g_abRspGraphicsCullDisplayList, . - g_abRspGraphicsCullDisplayList

/* An empty return stack ends the task. A restored cursor needs a fresh command batch. */
    .equ DISPLAY_LIST_STACK_BYTES, 0x38
    .equ DISPLAY_LIST_STACK, 0x398
    .equ RspGraphicsEndTask, 0x040010bc
    .equ RspGraphicsEndDisplayList, 0x04001330
    .globl g_abRspGraphicsEndDisplayList
    .type g_abRspGraphicsEndDisplayList, @object
g_abRspGraphicsEndDisplayList:
    lb         $2, DISPLAY_LIST_STACK_BYTES($29)
    addi       $2, $2, -4
    bltz       $2, g_abRspGraphicsEndDisplayList + (RspGraphicsEndTask - RspGraphicsEndDisplayList)
    addi       $3, $2, DISPLAY_LIST_STACK
    lw         $26, 0($3)
    sb         $2, DISPLAY_LIST_STACK_BYTES($29)
    j          RspGraphicsDispatch
    addi       $28, $27, 0
    .size g_abRspGraphicsEndDisplayList, . - g_abRspGraphicsEndDisplayList

/* The command payload selects which geometry flags to enable. */
    .globl g_abRspGraphicsSetGeometryMode
    .type g_abRspGraphicsSetGeometryMode, @object
g_abRspGraphicsSetGeometryMode:
    lw         $2, GEOMETRY_MODE($29)
    or         $2, $2, $24
    j          RspGraphicsDispatch
    sw         $2, GEOMETRY_MODE($29)
    .size g_abRspGraphicsSetGeometryMode, . - g_abRspGraphicsSetGeometryMode

/* The command payload selects which geometry flags to disable. */
    .globl g_abRspGraphicsClearGeometryMode
    .type g_abRspGraphicsClearGeometryMode, @object
g_abRspGraphicsClearGeometryMode:
    lw         $2, GEOMETRY_MODE($29)
    nor        $3, $24, $zero
    and        $2, $2, $3
    j          RspGraphicsDispatch
    sw         $2, GEOMETRY_MODE($29)
    .size g_abRspGraphicsClearGeometryMode, . - g_abRspGraphicsClearGeometryMode

/* The command supplies a byte offset within the transformed vertex. */
    .globl g_abRspGraphicsModifyVertex
    .type g_abRspGraphicsModifyVertex, @object
g_abRspGraphicsModifyVertex:
    lbu        $2, -7($27)
    lhu        $3, VERTEX_TABLE($25)
    add        $3, $3, $2
    j          RspGraphicsDispatch
    sw         $24, 0($3)
    .size g_abRspGraphicsModifyVertex, . - g_abRspGraphicsModifyVertex

/* RDPHALF_2 reloads the first word from the slot below the task state. */
    .equ RspGraphicsNextCommand, 0x040010ac
    .equ RDP_HALF_WORD, -4
    .globl g_abRspGraphicsRdpHalfOne
    .type g_abRspGraphicsRdpHalfOne, @object
g_abRspGraphicsRdpHalfOne:
    j          RspGraphicsNextCommand
    sw         $24, RDP_HALF_WORD($29)
    .size g_abRspGraphicsRdpHalfOne, . - g_abRspGraphicsRdpHalfOne

    .globl g_abRspGraphicsRdpHalfTwo
    .type g_abRspGraphicsRdpHalfTwo, @object
g_abRspGraphicsRdpHalfTwo:
    j          RspGraphicsEmitCommand
    lw         $25, RDP_HALF_WORD($29)
    .size g_abRspGraphicsRdpHalfTwo, . - g_abRspGraphicsRdpHalfTwo

/* RDPHALF_2 enters after address resolution. Publish the output cursor to
 * DPC_END after each DMA write completes.
 */
    .equ RspGraphicsFlushCommands, 0x04001168
    .equ RspGraphicsResolveSegmentAddress, 0x0400110c
    .equ RspGraphicsRdpCommand, 0x04001398
    .section .rspgraphics.rdp_command, "a"
    .balign 4
    .globl g_abRspGraphicsRdpCommand
    .type g_abRspGraphicsRdpCommand, @object
g_abRspGraphicsRdpCommand:
    sra        $2, $25, 24
    addi       $2, $2, 3
    bltz       $2, .L_emit_command
    addi       $2, $2, 24
    jal        RspGraphicsResolveSegmentAddress
    add        $19, $24, $zero
    add        $24, $19, $zero
.L_emit_command:
    jal        RspGraphicsWaitForDma
    lw         $21, OUTPUT_CURSOR($29)
    mtc0       $21, $9
    sw         $25, 0($23)
    sw         $24, 4($23)
    jal        RspGraphicsFlushCommands
    addi       $23, $23, 8
    jal        RspGraphicsWaitForDma
    lw         $21, OUTPUT_CURSOR($29)
    mtc0       $21, $9
    bgtz       $2, g_abRspGraphicsRdpCommand + (RspGraphicsDispatch - RspGraphicsRdpCommand)
    nop
    j          RspGraphicsNextCommand
    andi       $2, $2, 0x1fe
    .size g_abRspGraphicsRdpCommand, . - g_abRspGraphicsRdpCommand

/* MultiplyMatrices stores the product of the matrices at $1 and $2 at $3. Each
 * matrix holds 16 integer halfwords followed by 16 fraction halfwords. Every
 * pass produces two rows. An unaligned quad load moves column k of both left
 * rows into elements 0 and 4, and v31[0] is zero.
 */
    .equ LDV, (0x32 << 26) | (3 << 11)
    .equ LQV, (0x32 << 26) | (4 << 11)
    .equ SQV, (0x3a << 26) | (4 << 11)
    .equ VECTOR, (0x12 << 26) | (1 << 25)
    .equ VECTOR_MULTIPLY_INTEGERS, VECTOR | 0x07
    .equ ACCUMULATE_FRACTIONS, VECTOR | 0x0c
    .equ ACCUMULATE_INTEGER_FRACTION, VECTOR | 0x0d
    .equ ACCUMULATE_FRACTION_INTEGER, VECTOR | 0x0e
    .equ ACCUMULATE_INTEGERS, VECTOR | 0x0f
    .equ ELEMENT_0, 8 << 21
    .equ ELEMENT_0H, 4 << 21
    .equ HIGH_HALF, 8 << 7
    .equ MATRIX_FRACTION, 0x20
    .equ MATRIX_ROW_BYTES, 8
    .equ MATRIX_PASS_BYTES, 16
    .section .rspgraphics.multiply_matrices, "a"
    .balign 4
    .globl g_abRspGraphicsMultiplyMatrices
    .type g_abRspGraphicsMultiplyMatrices, @object
g_abRspGraphicsMultiplyMatrices:
    addi       $19, $3, MATRIX_PASS_BYTES
.L_multiply_rows:
    .word      VECTOR_MULTIPLY_INTEGERS | ELEMENT_0 | (31 << 16) | (31 << 11) | (5 << 6)
    addi       $18, $1, MATRIX_ROW_BYTES
.L_multiply_column:
    .word      LDV | (2 << 21) | (3 << 16)
    .word      LDV | (2 << 21) | (4 << 16) | (MATRIX_FRACTION / 8)
    .word      LQV | (1 << 21) | (1 << 16)
    .word      LQV | (1 << 21) | (2 << 16) | (MATRIX_FRACTION / 16)
    .word      LDV | (2 << 21) | (3 << 16) | HIGH_HALF
    .word      LDV | (2 << 21) | (4 << 16) | HIGH_HALF | (MATRIX_FRACTION / 8)
    .word      ACCUMULATE_FRACTIONS | ELEMENT_0H | (2 << 16) | (4 << 11) | (6 << 6)
    addi       $1, $1, 2
    .word      ACCUMULATE_INTEGER_FRACTION | ELEMENT_0H | (2 << 16) | (3 << 11) | (6 << 6)
    addi       $2, $2, MATRIX_ROW_BYTES
    .word      ACCUMULATE_FRACTION_INTEGER | ELEMENT_0H | (1 << 16) | (4 << 11) | (6 << 6)
    .word      ACCUMULATE_INTEGERS | ELEMENT_0H | (1 << 16) | (3 << 11) | (5 << 6)
    bne        $1, $18, .L_multiply_column
    .word      ACCUMULATE_FRACTION_INTEGER | ELEMENT_0 | (31 << 16) | (31 << 11) | (6 << 6)
    addi       $2, $2, -MATRIX_FRACTION
    addi       $1, $1, MATRIX_ROW_BYTES
    .word      SQV | (3 << 21) | (5 << 16)
    .word      SQV | (3 << 21) | (6 << 16) | (MATRIX_FRACTION / 16)
    bne        $3, $19, .L_multiply_rows
    addi       $3, $3, MATRIX_PASS_BYTES
    jr         $ra
    nop
    .size g_abRspGraphicsMultiplyMatrices, . - g_abRspGraphicsMultiplyMatrices

/* LoadViewport copies the viewport scale and translation at 0x380 into both
 * halves of $v0 and $v1, and scales $v0 by the constants at 0x50. It also
 * reads the halfwords at $29 + 2 into $v19[0] and $29 + 4 into $3.
 */
    .equ LSV, (0x32 << 26) | (1 << 11)
    .equ VIEWPORT, 0x380
    .equ VIEWPORT_SCALE_CONSTANTS, 0x50
    .globl g_abRspGraphicsLoadViewport
    .type g_abRspGraphicsLoadViewport, @object
g_abRspGraphicsLoadViewport:
    addi       $8, $zero, VIEWPORT
    .word      LQV | (3 << 16) | (VIEWPORT_SCALE_CONSTANTS / 16)
    .word      LSV | (29 << 21) | (19 << 16) | (2 / 2)
    lh         $3, 4($29)
    .word      LDV | (8 << 21) | (0 << 16)
    .word      LDV | (8 << 21) | (1 << 16) | (8 / 8)
    .word      LDV | (8 << 21) | (0 << 16) | HIGH_HALF
    .word      LDV | (8 << 21) | (1 << 16) | HIGH_HALF | (8 / 8)
    jr         $ra
    .word      VECTOR_MULTIPLY_INTEGERS | (3 << 16) | (0 << 11) | (0 << 6)
    .size g_abRspGraphicsLoadViewport, . - g_abRspGraphicsLoadViewport

/* LoadCombinedMatrix copies each row of the combined matrix at 0x460 into both halves of
 * $v8 to $v15, integer rows first in $v8 to $v11 and fraction rows in $v12 to $v15.
 */
    .globl g_abRspGraphicsLoadCombinedMatrix
    .type g_abRspGraphicsLoadCombinedMatrix, @object
g_abRspGraphicsLoadCombinedMatrix:
    addi       $8, $zero, COMBINED_MATRIX
    .word      LDV | (8 << 21) | (11 << 16) | (0x18 / 8)
    .word      LDV | (8 << 21) | (11 << 16) | HIGH_HALF | (0x18 / 8)
    .word      LDV | (8 << 21) | (15 << 16) | (0x38 / 8)
    .word      LDV | (8 << 21) | (15 << 16) | HIGH_HALF | (0x38 / 8)
    .word      LDV | (8 << 21) | (8 << 16)
    .word      LDV | (8 << 21) | (9 << 16) | (0x08 / 8)
    .word      LDV | (8 << 21) | (10 << 16) | (0x10 / 8)
    .word      LDV | (8 << 21) | (12 << 16) | (0x20 / 8)
    .word      LDV | (8 << 21) | (13 << 16) | (0x28 / 8)
    .word      LDV | (8 << 21) | (14 << 16) | (0x30 / 8)
    .word      LDV | (8 << 21) | (8 << 16) | HIGH_HALF
    .word      LDV | (8 << 21) | (9 << 16) | HIGH_HALF | (0x08 / 8)
    .word      LDV | (8 << 21) | (10 << 16) | HIGH_HALF | (0x10 / 8)
    .word      LDV | (8 << 21) | (12 << 16) | HIGH_HALF | (0x20 / 8)
    .word      LDV | (8 << 21) | (13 << 16) | HIGH_HALF | (0x28 / 8)
    jr         $ra
    .word      LDV | (8 << 21) | (14 << 16) | HIGH_HALF | (0x30 / 8)
    .size g_abRspGraphicsLoadCombinedMatrix, . - g_abRspGraphicsLoadCombinedMatrix

/* MoveMemory copies the 16 bytes read to $22 to the DMEM destination that
 * the move-memory index in $1 selects.
 */
    .equ MOVE_MEMORY_DESTINATION_TABLE, 0x270
    .globl g_abRspGraphicsMoveMemory
    .type g_abRspGraphicsMoveMemory, @object
g_abRspGraphicsMoveMemory:
    .word      LQV | (22 << 21) | (0 << 16)
    lh         $5, MOVE_MEMORY_DESTINATION_TABLE($1)
    j          RspGraphicsDispatch
    .word      SQV | (5 << 21) | (0 << 16)
    .size g_abRspGraphicsMoveMemory, . - g_abRspGraphicsMoveMemory

/* The jump delay slot replaces the handler address with the upper nine command bits. */
    .equ COMMAND_HANDLER, 0xbc
    .section .rspgraphics.command_dma, "a"
    .balign 4
    .globl g_abRspGraphicsQueueCommandDma
    .type g_abRspGraphicsQueueCommandDma, @object
g_abRspGraphicsQueueCommandDma:
    jal        RspGraphicsReadDma
    add        $20, $zero, $22
    lh         $2, COMMAND_HANDLER($1)
    jr         $2
    srl        $2, $25, 23
    .size g_abRspGraphicsQueueCommandDma, . - g_abRspGraphicsQueueCommandDma

/* Commands that already checked for a yield enter at RspGraphicsNextCommand.
 * The buffer cursor and limit coincide when the next batch is due.
 */
    .equ SP_STATUS_SIGNAL_0, 0x80
    .equ YIELD_OVERLAY_ENTRY, 0x26
    .equ COMMAND_RETURN, 0x104
    .equ RspGraphicsLoadDisplayList, 0x040010c8
    .equ RspGraphicsYieldTask, 0x040010c0
    .equ RspGraphicsDispatchDma, 0x04001064
    .globl g_abRspGraphicsDispatch
    .type g_abRspGraphicsDispatch, @object
g_abRspGraphicsDispatch:
    mfc0       $2, $4
    andi       $2, $2, SP_STATUS_SIGNAL_0
    bnez       $2, g_abRspGraphicsDispatch + (RspGraphicsYieldTask - RspGraphicsDispatch)
    lh         $21, YIELD_OVERLAY_ENTRY($zero)
.L_next_command:
    bne        $28, $27, g_abRspGraphicsDispatch + (RspGraphicsDispatchDma - RspGraphicsDispatch)
    lw         $25, 0($27)
    j          RspGraphicsLoadDisplayList
    lh         $ra, COMMAND_RETURN($zero)
    .size g_abRspGraphicsDispatch, . - g_abRspGraphicsDispatch

    .if (.L_next_command - g_abRspGraphicsDispatch) - (RspGraphicsNextCommand - RspGraphicsDispatch)
    .error "The next command entry moved in IMEM."
    .endif
