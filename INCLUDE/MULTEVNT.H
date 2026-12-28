/* MULTEVNT.H - structure version of evnt_multi().
   Rewritten: original not published. The first 16 words must stay in
   AES intin order, because multi() in WINDOWS.C copies them as a block. */

#ifndef __MULTEVNT__
#define __MULTEVNT__

typedef struct
{
  int type, clicks, mask, state;
  int m1flag, m1x, m1y, m1w, m1h;
  int m2flag, m2x, m2y, m2w, m2h;
  int low, high;                        /* timer */
  int event, mouse_x, mouse_y, mouse_b, mouse_k, key, times;
} EMULTI;

int multi_evnt( EMULTI *e, int *buf );

#endif
