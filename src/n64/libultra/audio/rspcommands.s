/* The RSP fetches up to 40 eight-byte audio commands per batch. $28 points to the
 * next command in RDRAM and $27 counts the bytes remaining in the task.
 */
    .set noreorder
    .set noat
    .equ AUDIO_COMMAND_BUFFER, 0x380
    .equ AUDIO_BATCH_BYTES, 40 * 8
    .equ RspAudioReadDma, 0x04001184

    .section .rspcommands, "a"
    .balign 16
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
