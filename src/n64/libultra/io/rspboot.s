/* The CPU transfers the boot routine to IMEM. RSP jumps use IMEM addresses even when
 * the linker relocates the image in RDRAM. The task descriptor ends at the DMEM boundary.
 */
    .set noreorder
    .set noat
    .equ SP_IMEM, 0x04001000
    .equ SP_IMEM_SIZE, 0x1000
    .equ SP_IMEM_SELECT, 0x1000
    .equ SP_BOOT_RESIDENT, 0x80
    .equ RspStart, SP_IMEM + 0x64
    .equ RspCheckYield, SP_IMEM + 0x3c
    .equ SP_TASK, 0x0fc0
    .equ TASK_FLAGS, 4
    .equ TASK_TEXT, 16
    .equ TASK_DATA, 24
    .equ TASK_DATA_SIZE, 28
    .equ OS_TASK_DP_WAIT, 2
    .equ SP_STATUS_YIELD, 0x80
    .equ SP_CLR_SIG0, 0x200
    .equ SP_SET_SIG1, 0x1000
    .equ SP_SET_SIG2, 0x4000
    .equ DPC_STATUS_DMA_BUSY, 0x100

    .section .rspboot, "a"
    .balign 16
    .globl g_adRspBootMicrocode
    .type g_adRspBootMicrocode, @object
g_adRspBootMicrocode:
    j          RspStart
    addi       $1, $zero, SP_TASK

.L_load_text:
    lw         $2, TASK_TEXT($1)
    addi       $3, $zero, SP_IMEM_SIZE - SP_BOOT_RESIDENT - 1
    addi       $7, $zero, SP_IMEM_SELECT + SP_BOOT_RESIDENT
    mtc0       $7, $0              /* SP memory address. */
    mtc0       $2, $1              /* RDRAM address. */
    mtc0       $3, $2              /* DMA read length minus one. */
.L_wait_text:
    mfc0       $4, $6
    bnez       $4, .L_wait_text
    nop
    jal        RspCheckYield
    nop
    jr         $7
    mtc0       $zero, $7           /* Release the semaphore before the task starts. */

.L_check_yield:
    mfc0       $8, $4
    andi       $8, $8, SP_STATUS_YIELD
    bnez       $8, .L_yield
    nop
    jr         $ra
.L_yield:
    mtc0       $zero, $7
    ori        $8, $zero, SP_CLR_SIG0 | SP_SET_SIG1 | SP_SET_SIG2
    mtc0       $8, $4
    break
    nop

.L_start:
    lw         $2, TASK_FLAGS($1)
    andi       $2, $2, OS_TASK_DP_WAIT
    beqz       $2, .L_load_data
    nop
    jal        RspCheckYield
    nop
    mfc0       $2, $11
    andi       $2, $2, DPC_STATUS_DMA_BUSY
    bgtz       $2, .L_check_yield  /* $ra still points to the display status read. */
    nop
.L_load_data:
    lw         $2, TASK_DATA($1)
    lw         $3, TASK_DATA_SIZE($1)
    addi       $3, $3, -1
.L_wait_queue:
    mfc0       $30, $5
    bnez       $30, .L_wait_queue
    nop
    mtc0       $zero, $0
    mtc0       $2, $1
    mtc0       $3, $2
.L_wait_data:
    mfc0       $4, $6
    bnez       $4, .L_wait_data
    nop
    jal        RspCheckYield
    nop
    j          SP_IMEM + (.L_load_text - g_adRspBootMicrocode)
    nop
    .balign 16
    .size g_adRspBootMicrocode, . - g_adRspBootMicrocode

    .if RspStart - SP_IMEM - (.L_start - g_adRspBootMicrocode)
    .err
    .endif
    .if RspCheckYield - SP_IMEM - (.L_check_yield - g_adRspBootMicrocode)
    .err
    .endif
