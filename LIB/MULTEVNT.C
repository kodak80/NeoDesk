/* MULTEVNT.C - compile to MULTEVNT.O, which the .PRJ files link.
   Rewritten: original not published. */

#include "aes.h"
#include "multevnt.h"

int multi_evnt( EMULTI *e, int *buf )
{
  return e->event = evnt_multi( e->type, e->clicks, e->mask, e->state,
      e->m1flag, e->m1x, e->m1y, e->m1w, e->m1h,
      e->m2flag, e->m2x, e->m2y, e->m2w, e->m2h,
      buf, e->low, e->high,
      &e->mouse_x, &e->mouse_y, &e->mouse_b, &e->mouse_k,
      &e->key, &e->times );
}
