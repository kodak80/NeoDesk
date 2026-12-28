; CALWSAVE.S - call a cdecl function and save the registers that Pure C
; expects a function to keep. The original was not published; this is the same
; routine that is in SRC\TRASHCAN\TRASH.S.

.export call_w_save

call_w_save:
        move.l  a2, call_sav
        move.l  d2, call_sav+4
        move.l  (a7)+, retsav
        movea.l (a7)+, a0
        jsr     (a0)
        clr.l   -(a7)
        move.l  call_sav(pc), a2
        move.l  call_sav+4(pc), d2
        move.l  retsav(pc), -(a7)
        rts

call_sav:
        ds.l    2
retsav: ds.l    1
