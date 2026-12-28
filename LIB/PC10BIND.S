; PC10BIND.S - system calls that Pure C 1.0's PCTOSLIB.LIB lacks.
; Pure C 1.1 has them in its own library: leave PC10BIND.S out of the
; project there. Register use follows Pure C: integers in D0-D2,
; pointers in A0/A1, result in D0 (and A0). TOS may change A2, so save it.

.export Syield, Pgetpid, Pkill, Psignal, Pdomain, Psigreturn, Pwait3
.export Psetlimit, Pmsg, Prenice, Psigaction
.export Vsetmode, mon_type

.text

Syield:
        move.l  a2, -(sp)
        move    #$FF, -(sp)
        trap    #1
        addq.l  #2, sp
        movea.l (sp)+, a2
        rts

Pgetpid:
        move.l  a2, -(sp)
        move    #$10B, -(sp)
        trap    #1
        addq.l  #2, sp
        movea.l (sp)+, a2
        rts

Pkill:
        move.l  a2, -(sp)
        move    d1, -(sp)
        move    d0, -(sp)
        move    #$111, -(sp)
        trap    #1
        addq.l  #6, sp
        movea.l (sp)+, a2
        rts

Psignal:
        move.l  a2, -(sp)
        pea     (a0)
        move    d0, -(sp)
        move    #$112, -(sp)
        trap    #1
        addq.l  #8, sp
        move.l  d0, a0
        movea.l (sp)+, a2
        rts

Pdomain:
        move.l  a2, -(sp)
        move    d0, -(sp)
        move    #$119, -(sp)
        trap    #1
        addq.l  #4, sp
        movea.l (sp)+, a2
        rts

Psigreturn:
        move.l  a2, -(sp)
        move    #$11A, -(sp)
        trap    #1
        addq.l  #2, sp
        movea.l (sp)+, a2
        rts

Pwait3:
        move.l  a2, -(sp)
        pea     (a0)
        move    d0, -(sp)
        move    #$11C, -(sp)
        trap    #1
        addq.l  #8, sp
        movea.l (sp)+, a2
        rts

Psetlimit:
        move.l  a2, -(sp)
        move.l  d1, -(sp)
        move    d0, -(sp)
        move    #$11F, -(sp)
        trap    #1
        addq.l  #8, sp
        movea.l (sp)+, a2
        rts

Pmsg:
        move.l  a2, -(sp)
        pea     (a0)
        move.l  d1, -(sp)
        move    d0, -(sp)
        move    #$125, -(sp)
        trap    #1
        lea     12(sp), sp
        movea.l (sp)+, a2
        rts

Prenice:
        move.l  a2, -(sp)
        move    d1, -(sp)
        move    d0, -(sp)
        move    #$127, -(sp)
        trap    #1
        addq.l  #6, sp
        movea.l (sp)+, a2
        rts

Psigaction:
        move.l  a2, -(sp)
        pea     (a1)
        pea     (a0)
        move    d0, -(sp)
        move    #$137, -(sp)
        trap    #1
        lea     12(sp), sp
        movea.l (sp)+, a2
        rts

Vsetmode:
        move.l  a2, -(sp)
        move    d0, -(sp)
        move    #$58, -(sp)
        trap    #14
        addq.l  #4, sp
        movea.l (sp)+, a2
        rts

mon_type:
        move.l  a2, -(sp)
        move    #$59, -(sp)
        trap    #14
        addq.l  #2, sp
        movea.l (sp)+, a2
        rts

