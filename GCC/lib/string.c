/* string.c - the string and memory functions that NeoDesk uses. GCC may also
   call memcpy, memmove, memset and memcmp by itself. */

#include "string.h"
#include "stdlib.h"
#include "ctype.h"
#include "stdio.h"

typedef unsigned char uchar;

void *memcpy( void *dest, const void *src, unsigned long len )
{
  char *d = dest;
  const char *s = src;

  if( len>=8 && !(((long)d^(long)s)&1) )
  {
    if( (long)d&1 ) *d++ = *s++, len--;
    for( ; len>=16; len-=16 )
    {
      *((long *)d) = *((long *)s);
      *((long *)d+1) = *((long *)s+1);
      *((long *)d+2) = *((long *)s+2);
      *((long *)d+3) = *((long *)s+3);
      d += 16;
      s += 16;
    }
    for( ; len>=2; len-=2, d+=2, s+=2 ) *(short *)d = *(short *)s;
  }
  while( len-- ) *d++ = *s++;
  return dest;
}

void *memmove( void *dest, const void *src, unsigned long len )
{
  char *d = dest;
  const char *s = src;

  if( d<=s || d>=s+len ) return memcpy( dest, src, len );
  d += len;
  s += len;
  if( len>=8 && !(((long)d^(long)s)&1) )
  {
    if( (long)d&1 ) *--d = *--s, len--;
    for( ; len>=4; len-=4 )
    {
      d -= 4;
      s -= 4;
      *(long *)d = *(long *)s;
    }
  }
  while( len-- ) *--d = *--s;
  return dest;
}

void *memset( void *dest, int val, unsigned long len )
{
  char *d = dest;
  long l;

  if( len>=8 )
  {
    if( (long)d&1 ) *d++ = val, len--;
    l = (uchar)val;
    l |= l<<8;
    l |= l<<16;
    for( ; len>=4; len-=4, d+=4 ) *(long *)d = l;
  }
  while( len-- ) *d++ = val;
  return dest;
}

int memcmp( const void *s1, const void *s2, unsigned long len )
{
  const uchar *a = s1, *b = s2;

  for( ; len; len--, a++, b++ )
    if( *a!=*b ) return *a-*b;
  return 0;
}

unsigned long strlen( const char *str )
{
  const char *p = str;

  while( *p ) p++;
  return p-str;
}

char *strcpy( char *dest, const char *src )
{
  char *d = dest;

  while( (*d++ = *src++) != 0 );
  return dest;
}

char *strncpy( char *dest, const char *src, unsigned long len )
{
  char *d = dest;

  for( ; len && (*d = *src) != 0; len--, d++, src++ );
  while( len ) *d++ = 0, len--;
  return dest;
}

char *strcat( char *dest, const char *src )
{
  strcpy( dest+strlen(dest), src );
  return dest;
}

int strcmp( const char *s1, const char *s2 )
{
  for( ; *s1 && *s1==*s2; s1++, s2++ );
  return (uchar)*s1-(uchar)*s2;
}

int strncmp( const char *s1, const char *s2, unsigned long len )
{
  for( ; len; len--, s1++, s2++ )
    if( *s1!=*s2 || !*s1 ) return (uchar)*s1-(uchar)*s2;
  return 0;
}

static int upper( int c )
{
  return c>='a' && c<='z' ? c-('a'-'A') : c;
}

int strncmpi( const char *s1, const char *s2, unsigned long len )
{
  int a, b;

  for( ; len; len--, s1++, s2++ )
  {
    a = upper( (uchar)*s1 );
    b = upper( (uchar)*s2 );
    if( a!=b || !a ) return a-b;
  }
  return 0;
}

int strcmpi( const char *s1, const char *s2 )
{
  return strncmpi( s1, s2, 0x7fffffffL );
}

char *strchr( const char *str, int c )
{
  for( ; *str!=(char)c; str++ )
    if( !*str ) return 0;
  return (char *)str;
}

char *strrchr( const char *str, int c )
{
  const char *ret = 0;

  do
    if( *str==(char)c ) ret = str;
  while( *str++ );
  return (char *)ret;
}

char *strpbrk( const char *str, const char *set )
{
  for( ; *str; str++ )
    if( strchr( set, *str ) ) return (char *)str;
  return 0;
}

char *strstr( const char *str, const char *sub )
{
  unsigned long len = strlen(sub);

  for( ; strncmp( str, sub, len ); str++ )
    if( !*str ) return 0;
  return (char *)str;
}

char *strupr( char *str )
{
  char *p;

  for( p=str; *p; p++ ) *p = upper( (uchar)*p );
  return str;
}

int isspace( int c )
{
  return c==' ' || c>='\t' && c<='\r';
}

int isdigit( int c )
{
  return c>='0' && c<='9';
}

int abs( int n )
{
  return n<0 ? -n : n;
}

int toupper( int c )
{
  return upper(c);
}

int tolower( int c )
{
  return c>='A' && c<='Z' ? c+('a'-'A') : c;
}

char *strncat( char *dest, const char *src, unsigned long len )
{
  char *d = dest+strlen(dest);

  while( len-- && *src ) *d++ = *src++;
  *d = 0;
  return dest;
}

void *memchr( const void *str, int c, unsigned long len )
{
  const uchar *s = str;

  for( ; len; len--, s++ )
    if( *s==(uchar)c ) return (void *)s;
  return 0;
}

unsigned long strcspn( const char *str, const char *set )
{
  const char *s = str;

  while( *s && !strchr( set, *s ) ) s++;
  return s-str;
}

int atoi( const char *str )
{
  return atol(str);
}

long atol( const char *str )
{
  long n = 0;
  int neg = 0;

  while( isspace(*str) ) str++;
  if( *str=='-' || *str=='+' ) neg = *str++=='-';
  while( isdigit(*str) ) n = n*10+*str++-'0';
  return neg ? -n : n;
}

/* Shell sort: short, not recursive, and NeoDesk only sorts small lists */
void qsort( void *base, size_t count, size_t size,
    int (*compar)( const void *, const void * ) )
{
  char *b = base, *p, *q, c;
  size_t gap, i, j, k;

  for( gap=count/2; gap; gap/=2 )
    for( i=gap; i<count; i++ )
      for( j=i; j>=gap; j-=gap )
      {
        q = b+j*size;
        p = q-gap*size;
        if( compar( p, q )<=0 ) break;
        for( k=size; k; k-- )
        {
          c = *p;
          *p++ = *q;
          *q++ = c;
        }
      }
}

/* only what CFG_CLI.C needs: %c and %ld with an optional width */
int sprintf( char *buf, const char *fmt, ... )
{
  int *arg = __builtin_next_arg(fmt), width;
  char *b = buf, tmp[12], *t;
  long l;
  unsigned long u;

  for( ; *fmt; fmt++ )
    if( *fmt!='%' ) *b++ = *fmt;
    else
    {
      for( width=0; isdigit(*++fmt); ) width = width*10+*fmt-'0';
      if( *fmt=='c' ) *b++ = *arg++;
      else if( *fmt=='l' && fmt[1]=='d' )
      {
        fmt++;
        l = *(long *)arg;
        arg += 2;
        u = l<0 ? -l : l;
        t = tmp;
        do *t++ = u%10+'0';
        while( (u /= 10) != 0 );
        if( l<0 ) *t++ = '-';
        for( width-=(int)(t-tmp); --width>=0; ) *b++ = ' ';
        while( t>tmp ) *b++ = *--t;
      }
      else *b++ = *fmt;
    }
  *b = 0;
  return b-buf;
}
