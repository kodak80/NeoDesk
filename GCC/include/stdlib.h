#ifndef __STDLIB__
#define __STDLIB__

#ifndef NULL
  #define NULL ((void *)0L)
#endif

typedef unsigned long size_t;

int  abs( int n );
int  atoi( const char *str );
long atol( const char *str );
void exit( int ret ) __attribute__((noreturn));
void qsort( void *base, size_t count, size_t size,
         int (*compar)( const void *, const void * ) );

#endif
