/* stdio.h - NeoDesk does its own input and output */
#ifndef __STDIO__
#define __STDIO__

#ifndef NULL
  #define NULL ((void *)0L)
#endif
#define EOF (-1)

typedef struct { int unused; } FILE;

int sprintf( char *buf, const char *fmt, ... ); /* only %d %ld %x %c %s */

#endif
