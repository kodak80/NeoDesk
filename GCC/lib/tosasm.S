/* tosasm.S - system calls that C cannot make safely */

        .text

/* long cdecl xbios( int op, ... ): up to 26 bytes of arguments */
        .globl  xbios
xbios:  move.l  %a2, -(%sp)
        lea     8+28(%sp), %a0
        moveq   #6, %d0
1:      move.l  -(%a0), -(%sp)
        dbra    %d0, 1b
        trap    #14
        lea     28(%sp), %sp
        move.l  (%sp)+, %a2
        rts

/* long cdecl gemdos( int op, ... ): up to 14 bytes of arguments */
        .globl  gemdos
gemdos: move.l  %a2, -(%sp)
        lea     8+16(%sp), %a0
        moveq   #3, %d0
1:      move.l  -(%a0), -(%sp)
        dbra    %d0, 1b
        trap    #1
        lea     16(%sp), %sp
        move.l  (%sp)+, %a2
        rts

/* long Super( void *stack ): going back to user mode, the user stack pointer
   must match the one in use now, however deep the calls were nested */
        .globl  Super
Super:  move.l  %a2, -(%sp)
        move.l  %a0, -(%sp)
        move.w  #0x20, -(%sp)
        move.l  %a0, %d0
        subq.l  #1, %d0
        bls.s   1f                      /* 0: enter, 1: ask */
        move.l  %sp, %a1
        move.l  %a1, %usp
1:      trap    #1
        addq.l  #6, %sp
        move.l  (%sp)+, %a2
        rts

/* the Line-A calls of CFG_CLI.C */
        .globl  linea_init, hide_mouse, show_mouse
linea_init:
        move.l  %a2, -(%sp)
        .dc.w   0xA000
        move.l  (%sp)+, %a2
        rts
show_mouse:                             /* void show_mouse( int flag ) */
        move.l  %a2, -(%sp)
        move.w  %d0, -(%sp)
        .dc.w   0xA000
        move.l  8(%a0), %a0             /* intin */
        move.w  (%sp)+, (%a0)
        .dc.w   0xA009
        move.l  (%sp)+, %a2
        rts
hide_mouse:
        move.l  %a2, -(%sp)
        .dc.w   0xA00A
        move.l  (%sp)+, %a2
        rts

        .globl  _FreeAll                /* used by NEO_CLIS.S; no heap here */
_FreeAll:
        rts
