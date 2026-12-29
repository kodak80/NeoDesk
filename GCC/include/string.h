#ifndef __STRING__
#define __STRING__

#ifndef NULL
  #define NULL ((void *)0L)
#endif

void *memcpy( void *dest, const void *src, unsigned long len );
void *memmove( void *dest, const void *src, unsigned long len );
void *memset( void *dest, int val, unsigned long len );
int  memcmp( const void *s1, const void *s2, unsigned long len );
char *strcat( char *dest, const char *src );
unsigned long strcspn( const char *str, const char *set );
char *strchr( const char *str, int c );
int  strcmp( const char *s1, const char *s2 );
int  strcmpi( const char *s1, const char *s2 );
char *strcpy( char *dest, const char *src );
unsigned long strlen( const char *str );
char *strncat( char *dest, const char *src, unsigned long len );
void *memchr( const void *str, int c, unsigned long len );
int  strncmp( const char *s1, const char *s2, unsigned long len );
int  strncmpi( const char *s1, const char *s2, unsigned long len );
char *strncpy( char *dest, const char *src, unsigned long len );
char *strpbrk( const char *str, const char *set );
char *strrchr( const char *str, int c );
char *strstr( const char *str, const char *sub );
char *strupr( char *str );

#endif
