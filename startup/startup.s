.syntax unified
.cpu cortex-m4
.thumb

.global __Vectors
.global Reset_Handler
.global Default_Handler

.extern main
.extern _estack
.extern _sidata
.extern _sdata
.extern _edata
.extern _sbss
.extern _ebss

.section .isr_vector, "a", %progbits
.align 2

__Vectors:
    .word _estack
    .word Reset_Handler
    .word Default_Handler
    .word Default_Handler
    .word Default_Handler
    .word Default_Handler
    .word Default_Handler
    .word 0
    .word 0
    .word 0
    .word 0
    .word Default_Handler
    .word Default_Handler
    .word 0
    .word Default_Handler
    .word Default_Handler

.section .text.Reset_Handler
.align 2
.thumb_func

Reset_Handler:
    /* Copy initialized data from flash to RAM. */
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata

CopyData:
    cmp r1, r2
    bcs ZeroBSS
    ldr r3, [r0], #4
    str r3, [r1], #4
    b CopyData

    /* Clear the BSS section. */
ZeroBSS:
    ldr r1, =_sbss
    ldr r2, =_ebss
    movs r3, #0

ClearBSS:
    cmp r1, r2
    bcs CallMain
    str r3, [r1], #4
    b ClearBSS

CallMain:
    bl main

Hang:
    b Hang

.section .text.Default_Handler
.align 2
.thumb_func

Default_Handler:
    b Default_Handler
