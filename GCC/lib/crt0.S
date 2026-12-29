/* crt0.S - program start, in place of Pure C's PCSTART.O and PCVSTART.O.
   The stack is the last part of the BSS: see prg.ld. */

        .text
        .globl  _start, exit
_start: lea     _start-256(%pc), %a3    /* basepage, also for an ACC */
        move.l  %a3, _BasPag
        lea     stack_end, %sp
        suba.l  %a6, %a6
        move.l  12(%a3), %d0            /* text + data + BSS + basepage */
        add.l   20(%a3), %d0
        add.l   28(%a3), %d0
        add.l   #0x100, %d0
        move.l  %d0, _PgmSize
        move.l  #stack_end+256, %d1
        sub.l   #_StkSize, %d1
        move.l  %d1, _StkLim
        suba.l  %a4, %a4                /* envp */
        moveq   #1, %d3                 /* argc */
        tst.l   36(%a3)                 /* parent: none for an ACC */
        beq     noargs
        move.w  #1, _app
        move.l  %d0, -(%sp)             /* Mshrink */
        move.l  %a3, -(%sp)
        clr.w   -(%sp)
        move.w  #0x4A, -(%sp)
        trap    #1
        lea     12(%sp), %sp

        lea     stack_end, %a4          /* envp is at the bottom of the */
        suba.l  #_StkSize, %a4          /* stack, as with Pure C */
        move.l  %a4, %a1
        move.l  44(%a3), %d0
        beq.s   3f
        move.l  %d0, %a0
2:      tst.b   (%a0)
        beq.s   3f
        move.l  %a0, (%a1)+
4:      tst.b   (%a0)+
        bne.s   4b
        bra.s   2b
3:      clr.l   (%a1)

noargs: clr.l   -(%sp)                  /* argv[argc] */
        lea     128(%a3), %a0
        moveq   #0, %d0
        tst.w   _app
        beq.s   9f
        move.b  (%a0)+, %d0             /* length of the command line */
        cmp.w   #126, %d0
        bls.s   5f
        moveq   #126, %d0
5:      lea     (%a0,%d0.w), %a1
        clr.b   (%a1)
7:      cmp.l   %a0, %a1                /* from the last word to the first */
        bls.s   9f
        cmp.b   #' '+1, -(%a1)
        bcc.s   8f
        clr.b   (%a1)
        bra.s   7b
8:      cmp.l   %a0, %a1                /* find its start */
        bls.s   10f
        cmp.b   #' '+1, -(%a1)
        bcc.s   8b
        clr.b   (%a1)
        pea     1(%a1)
        addq.w  #1, %d3
        bra.s   7b
10:     move.l  %a0, -(%sp)
        addq.w  #1, %d3
9:      pea     empty(%pc)              /* argv[0] */

        move.w  %d3, %d0
        move.l  %sp, %a0
        move.l  %a4, %a1
        jsr     main
exit:   move.w  %d0, -(%sp)             /* Pterm */
        move.w  #0x4C, -(%sp)
        trap    #1

empty:  .dc.w   0

        .bss
        .even
        .globl  _BasPag, _PgmSize, _StkLim, _app
_BasPag:.ds.l   1
_PgmSize:
        .ds.l   1
_StkLim:.ds.l   1
_app:   .ds.w   1
