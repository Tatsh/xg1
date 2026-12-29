/* The RSP fetches up to 40 eight-byte audio commands per batch. $28 points to the
 * next command in RDRAM and $27 counts the bytes remaining in the task.
 */
    .set noreorder
    .set noat
    .equ AUDIO_COMMAND_BUFFER, 0x380
    .equ AUDIO_BATCH_BYTES, 40 * 8
    .equ RspAudioWaitCommands, 0x040010d4
    .equ RspAudioLoadCommands, 0x04001150
    .equ RspAudioReadDma, 0x04001184
    .equ RspAudioWriteDma, 0x040011b0
    .equ RspAudioDispatch, 0x04001118
    .equ RspAudioLoadBuffer, 0x04001214
    .equ RspAudioSaveBuffer, 0x04001254
    .equ AUDIO_SEGMENTS, 0x320
    .equ AUDIO_ADPCM_BOOK, 0x4c0
    .equ AUDIO_INPUT, 0
    .equ AUDIO_OUTPUT, 2
    .equ AUDIO_COUNT, 4
    .equ AUDIO_SAMPLE_BASE, 0x5c0

    .section .rspcommands, "a"
    .balign 16
    .globl g_abRspAudioMain
    .type g_abRspAudioMain, @object
g_abRspAudioMain:
    addi       $24, $zero, 0x360
    addi       $23, $zero, 0xf90
    lw         $28, 48($1)
    lw         $27, 52($1)
    mfc0       $5, $11             /* Wait for the DPC to finish reading commands from DMEM. */
    andi       $4, $5, 1
    beqz       $4, .L_start_audio
    andi       $4, $5, 0x100
    beqz       $4, .L_start_audio
    nop
.L_wait_dpc:
    mfc0       $4, $11
    andi       $4, $4, 0x100
    bgtz       $4, .L_wait_dpc
.L_start_audio:
    nop
    jal        RspAudioLoadCommands
    nop
    addi       $2, $zero, 15
    addi       $1, $zero, AUDIO_SEGMENTS
.L_clear_segments:
    sw         $zero, 0($1)
    bgtz       $2, .L_clear_segments
    addi       $2, $2, -1
.L_wait_commands:
    mfc0       $2, $6
    bnez       $2, .L_wait_commands
    addi       $sp, $zero, AUDIO_COMMAND_BUFFER
    mtc0       $zero, $7
.L_next_command:
    lw         $26, 0($sp)
    lw         $25, 4($sp)
    srl        $1, $26, 23         /* Each opcode selects a halfword in the jump table. */
    andi       $1, $1, 0xfe
    addi       $28, $28, 8
    addi       $27, $27, -8
    addi       $sp, $sp, 8
    addi       $30, $30, -8
    add        $2, $zero, $1
    lh         $2, 16($2)
    jr         $2
    nop
    break
.L_dispatch:
    bgtz       $30, .L_next_command
    nop
    blez       $27, .L_audio_done
    nop
    jal        RspAudioLoadCommands
    nop
    j          RspAudioWaitCommands
    nop
.L_audio_done:
    ori        $1, $zero, 0x4000   /* Set SP signal 2 before halting. */
    mtc0       $1, $4
    break
    nop
.L_halt:
    b          .L_halt
    nop
    .size g_abRspAudioMain, . - g_abRspAudioMain

    .if RspAudioLoadCommands - RspAudioDispatch - (. - .L_dispatch)
    .error "The audio dispatch entry moved in IMEM."
    .endif

    .globl g_abRspAudioLoadCommands
    .type g_abRspAudioLoadCommands, @object
g_abRspAudioLoadCommands:
    addi       $5, $ra, 0
    add        $2, $zero, $28
    addi       $3, $27, 0
    addi       $4, $3, -AUDIO_BATCH_BYTES
    blez       $4, .L_load
    addi       $1, $zero, AUDIO_COMMAND_BUFFER
    addi       $3, $zero, AUDIO_BATCH_BYTES
.L_load:
    addi       $30, $3, 0          /* The dispatch loop subtracts eight per command. */
    jal        RspAudioReadDma
    addi       $3, $3, -1          /* The DMA length register takes the byte count minus one. */
    addi       $sp, $zero, AUDIO_COMMAND_BUFFER
    jr         $5
    nop
    .size g_abRspAudioLoadCommands, . - g_abRspAudioLoadCommands

/* The caller releases the semaphore after the transfer finishes. */
    .globl g_abRspAudioReadDma
    .type g_abRspAudioReadDma, @object
g_abRspAudioReadDma:
.L_acquire:
    mfc0       $4, $7              /* Reading the semaphore also sets it. */
    bnez       $4, .L_acquire
    nop
.L_wait_slot:
    mfc0       $4, $5              /* Wait for space in the DMA queue. */
    bnez       $4, .L_wait_slot
    nop
    mtc0       $1, $0              /* DMEM destination. */
    mtc0       $2, $1              /* RDRAM source. */
    mtc0       $3, $2              /* Writing the length starts the read. */
    jr         $ra
    nop
    .size g_abRspAudioReadDma, . - g_abRspAudioReadDma

    .if RspAudioReadDma - RspAudioLoadCommands - (g_abRspAudioReadDma - g_abRspAudioLoadCommands)
    .error "The audio DMA entry moved in IMEM."
    .endif

    .globl g_abRspAudioWriteDma
    .type g_abRspAudioWriteDma, @object
g_abRspAudioWriteDma:
.L_write_acquire:
    mfc0       $4, $7
    bnez       $4, .L_write_acquire
    nop
.L_write_wait_slot:
    mfc0       $4, $5
    bnez       $4, .L_write_wait_slot
    nop
    mtc0       $1, $0              /* DMEM source. */
    mtc0       $2, $1              /* RDRAM destination. */
    mtc0       $3, $3              /* Writing the length starts the write. */
    jr         $ra
    nop
    .size g_abRspAudioWriteDma, . - g_abRspAudioWriteDma

    .if RspAudioWriteDma - RspAudioReadDma - (g_abRspAudioWriteDma - g_abRspAudioReadDma)
    .error "The audio DMA write entry moved in IMEM."
    .endif

    .equ RspAudioClearBuffer, 0x040011dc
    /* The CPU assembler lacks RSP vector mnemonics. SDV offsets count doublewords. */
    .equ VECTOR_XOR, (0x12 << 26) | (16 << 21) | 0x2c
    .equ SDV, (0x3a << 26) | (3 << 11)
    .if RspAudioClearBuffer - RspAudioLoadCommands - (. - g_abRspAudioLoadCommands)
    .error "The audio buffer clear entry moved in IMEM."
    .endif
    .globl g_abRspAudioClearBuffer
    .type g_abRspAudioClearBuffer, @object
g_abRspAudioClearBuffer:
    andi       $3, $25, 0xffff
    beqz       $3, g_abRspAudioLoadCommands + (RspAudioDispatch - RspAudioLoadCommands)
    addi       $4, $zero, AUDIO_SAMPLE_BASE
    andi       $2, $26, 0xffff
    add        $2, $2, $4
    .word      VECTOR_XOR | (1 << 16) | (1 << 11) | (1 << 6)  /* v1 = v1 XOR v1. */
    addi       $3, $3, -16
.L_clear:
    .word      SDV | (2 << 21) | (1 << 16) | 0  /* Store v1[0..7] at $2. */
    .word      SDV | (2 << 21) | (1 << 16) | 1  /* Store v1[0..7] at $2 + 8. */
    addi       $2, $2, 16
    bgtz       $3, .L_clear
    addi       $3, $3, -16
    j          RspAudioDispatch
    nop
    .size g_abRspAudioClearBuffer, . - g_abRspAudioClearBuffer

/* Both handlers use the address and byte count set by the buffer command. */
    .macro audio_transfer symbol, entry, buffer, dma
    .globl \symbol
    .type \symbol, @object
\symbol:
    lhu        $3, AUDIO_COUNT($24)
    beqz       $3, \symbol + (RspAudioDispatch - \entry)
    sll        $2, $25, 8
    srl        $2, $2, 8           /* The low 24 bits hold the segment offset. */
    srl        $4, $25, 24
    sll        $4, $4, 2
    lw         $5, AUDIO_SEGMENTS($4)
    add        $2, $2, $5
    lhu        $1, \buffer($24)
    jal        \dma
    addi       $3, $3, -1
1:
    mfc0       $1, $6
    bnez       $1, 1b
    nop
    j          RspAudioDispatch
    mtc0       $zero, $7           /* Release the semaphore after DMA completes. */
    .size \symbol, . - \symbol
    .endm

    audio_transfer g_abRspAudioLoadBuffer, RspAudioLoadBuffer, AUDIO_INPUT, RspAudioReadDma
    audio_transfer g_abRspAudioSaveBuffer, RspAudioSaveBuffer, AUDIO_OUTPUT, RspAudioWriteDma

    .globl g_abRspAudioLoadAdpcm
    .type g_abRspAudioLoadAdpcm, @object
g_abRspAudioLoadAdpcm:
    sll        $2, $25, 8
    srl        $2, $2, 8
    srl        $4, $25, 24
    sll        $4, $4, 2
    lw         $5, AUDIO_SEGMENTS($4)
    add        $2, $2, $5
    addi       $1, $zero, AUDIO_ADPCM_BOOK
    andi       $3, $26, 0xffff     /* The command supplies its own coefficient byte count. */
    jal        RspAudioReadDma
    addi       $3, $3, -1
.L_wait_book:
    mfc0       $1, $6
    bnez       $1, .L_wait_book
    nop
    j          RspAudioDispatch
    mtc0       $zero, $7
    .size g_abRspAudioLoadAdpcm, . - g_abRspAudioLoadAdpcm

    .globl g_abRspAudioSetSegment
    .type g_abRspAudioSetSegment, @object
g_abRspAudioSetSegment:
    sll        $3, $25, 8
    srl        $3, $3, 8
    srl        $2, $25, 24
    sll        $2, $2, 2
    add        $4, $zero, $2
    j          RspAudioDispatch
    sw         $3, AUDIO_SEGMENTS($4)
    .size g_abRspAudioSetSegment, . - g_abRspAudioSetSegment

    .equ AUDIO_AUX_FLAG, 8
    .globl g_abRspAudioSetBuffer
    .type g_abRspAudioSetBuffer, @object
g_abRspAudioSetBuffer:
    addi       $1, $26, AUDIO_SAMPLE_BASE
    srl        $2, $25, 16
    addi       $2, $2, AUDIO_SAMPLE_BASE
    srl        $4, $26, 16
    andi       $4, $4, AUDIO_AUX_FLAG
    bgtz       $4, .L_aux
    addi       $3, $25, AUDIO_SAMPLE_BASE
    sh         $1, AUDIO_INPUT($24)
    sh         $2, AUDIO_OUTPUT($24)
    j          RspAudioDispatch
    sh         $25, AUDIO_COUNT($24)
.L_aux:
    sh         $3, 14($24)         /* The auxiliary command supplies three buffer addresses. */
    sh         $1, 10($24)
    j          RspAudioDispatch
    sh         $2, 12($24)
    .size g_abRspAudioSetBuffer, . - g_abRspAudioSetBuffer

    .equ AUDIO_MIX_FLAG, 8
    .equ AUDIO_VOLUME_FLAG, 4
    .equ AUDIO_LEFT_FLAG, 2
    .globl g_abRspAudioSetVolume
    .type g_abRspAudioSetVolume, @object
g_abRspAudioSetVolume:
    srl        $2, $26, 16
    andi       $1, $2, AUDIO_MIX_FLAG
    beqz       $1, .L_channel
    andi       $1, $2, AUDIO_VOLUME_FLAG
    sh         $26, 28($24)        /* Dry and wet gains apply to both channels. */
    j          RspAudioDispatch
    sh         $25, 30($24)
.L_channel:
    beqz       $1, .L_ramp
    andi       $1, $2, AUDIO_LEFT_FLAG
    beqz       $1, .L_right_volume
    nop
    j          RspAudioDispatch
    sh         $26, 6($24)
.L_right_volume:
    j          RspAudioDispatch
    sh         $26, 8($24)
.L_ramp:
    beqz       $1, .L_right_ramp
    srl        $1, $25, 16
    sh         $26, 16($24)        /* Each target precedes the two halves of its ramp rate. */
    sh         $1, 18($24)
    j          RspAudioDispatch
    sh         $25, 20($24)
.L_right_ramp:
    sh         $26, 22($24)
    sh         $1, 24($24)
    j          RspAudioDispatch
    sh         $25, 26($24)
    .size g_abRspAudioSetVolume, . - g_abRspAudioSetVolume

    .equ RspAudioInterleave, 0x0400138c
    .equ LQV, (0x32 << 26) | (4 << 11)
    .equ SSV, (0x3a << 26) | (1 << 11)
    .globl g_abRspAudioInterleave
    .type g_abRspAudioInterleave, @object
g_abRspAudioInterleave:
    lhu        $1, AUDIO_COUNT($24)
    lhu        $4, AUDIO_OUTPUT($24)
    beqz       $1, g_abRspAudioInterleave + (RspAudioDispatch - RspAudioInterleave)
    andi       $3, $25, 0xffff
    addi       $3, $3, AUDIO_SAMPLE_BASE
    srl        $2, $25, 16
    addi       $2, $2, AUDIO_SAMPLE_BASE
.L_interleave:
    .word      LQV | (2 << 21) | (1 << 16)
    .word      LQV | (3 << 21) | (2 << 16)
    /* Vector elements count bytes. SSV displacements count halfwords. */
    .irp offset, 0, 2, 4, 6, 8, 10, 12, 14
    .word      SSV | (4 << 21) | (1 << 16) | (\offset << 7) | \offset
    .word      SSV | (4 << 21) | (2 << 16) | (\offset << 7) | (\offset + 1)
    .endr
    addi       $1, $1, -16
    addi       $2, $2, 16
    addi       $3, $3, 16
    bgtz       $1, .L_interleave
    addi       $4, $4, 32
    j          RspAudioDispatch
    nop
    .size g_abRspAudioInterleave, . - g_abRspAudioInterleave

    .equ RspAudioMoveBuffer, 0x0400140c
    .equ LDV, (0x32 << 26) | (3 << 11)
    .globl g_abRspAudioMoveBuffer
    .type g_abRspAudioMoveBuffer, @object
g_abRspAudioMoveBuffer:
    andi       $1, $25, 0xffff
    beqz       $1, g_abRspAudioMoveBuffer + (RspAudioDispatch - RspAudioMoveBuffer)
    andi       $2, $26, 0xffff
    addi       $2, $2, AUDIO_SAMPLE_BASE
    srl        $3, $25, 16
    addi       $3, $3, AUDIO_SAMPLE_BASE
.L_move_buffer:
    /* Read both halves before writing because the sample ranges can overlap. */
    .word      LDV | (2 << 21) | (1 << 16)
    .word      LDV | (2 << 21) | (2 << 16) | 1
    addi       $1, $1, -16
    addi       $2, $2, 16
    .word      SDV | (3 << 21) | (1 << 16)
    .word      SDV | (3 << 21) | (2 << 16) | 1
    bgtz       $1, .L_move_buffer
    addi       $3, $3, 16
    j          RspAudioDispatch
    nop
    .size g_abRspAudioMoveBuffer, . - g_abRspAudioMoveBuffer

    .equ AUDIO_LOOP_ADDRESS, 16
    .globl g_abRspAudioSetLoop
    .type g_abRspAudioSetLoop, @object
g_abRspAudioSetLoop:
    sll        $1, $25, 8
    srl        $1, $1, 8
    srl        $3, $25, 24
    sll        $3, $3, 2
    lw         $2, AUDIO_SEGMENTS($3)
    add        $1, $1, $2
    sw         $1, AUDIO_LOOP_ADDRESS($24)
    j          RspAudioDispatch
    nop
    .size g_abRspAudioSetLoop, . - g_abRspAudioSetLoop

    .section .rspcommands.mix, "a"
    .balign 8
    /* The pole filter releases the DMA semaphore in the dispatch jump's delay slot. */
    mtc0       $zero, $7
    .equ SQV, (0x3a << 26) | (4 << 11)
    .equ MTC2, (0x12 << 26) | (4 << 21)
    .equ VECTOR_MULTIPLY_FRACTION, (0x12 << 26) | (1 << 25)
    .equ VECTOR_ACCUMULATE_FRACTION, VECTOR_MULTIPLY_FRACTION | 8
    .equ MIX_UNITY, (8 + 6) << 21  /* Element 6 of v31 holds the maximum positive gain. */
    .equ MIX_GAIN, 8 << 21         /* Broadcast element 0 of v30. */
    .globl g_abRspAudioMix
    .type g_abRspAudioMix, @object
g_abRspAudioMix:
    .word      LQV | (31 << 16)
    lhu        $18, AUDIO_COUNT($24)
    beqz       $18, .L_mix_done
    nop
    andi       $19, $25, 0xffff
    addi       $19, $19, AUDIO_SAMPLE_BASE
    srl        $20, $25, 16
    addi       $20, $20, AUDIO_SAMPLE_BASE
    andi       $17, $26, 0xffff
    .word      MTC2 | (17 << 16) | (30 << 11)
    .word      LQV | (19 << 21) | (27 << 16)
    .word      LQV | (20 << 21) | (29 << 16)
    .word      LQV | (19 << 21) | (26 << 16) | 1
    .word      LQV | (20 << 21) | (28 << 16) | 1
.L_mix:
    /* Each pair of fractional operations saturates after adding the scaled input. */
    .word      VECTOR_MULTIPLY_FRACTION | MIX_UNITY | (31 << 16) | (27 << 11) | (27 << 6)
    addi       $18, $18, -32
    .word      VECTOR_ACCUMULATE_FRACTION | MIX_GAIN | (30 << 16) | (29 << 11) | (27 << 6)
    addi       $20, $20, 32
    .word      SQV | (19 << 21) | (27 << 16)
    .word      VECTOR_MULTIPLY_FRACTION | MIX_UNITY | (31 << 16) | (26 << 11) | (26 << 6)
    .word      LQV | (20 << 21) | (29 << 16)
    .word      VECTOR_ACCUMULATE_FRACTION | MIX_GAIN | (30 << 16) | (28 << 11) | (26 << 6)
    .word      LQV | (20 << 21) | (28 << 16) | 1
    .word      SQV | (19 << 21) | (26 << 16) | 1
    addi       $19, $19, 32
    .word      LQV | (19 << 21) | (27 << 16)
    bgtz       $18, .L_mix
    .word      LQV | (19 << 21) | (26 << 16) | 1
.L_mix_done:
    j          RspAudioDispatch
    nop
    .size g_abRspAudioMix, . - g_abRspAudioMix
