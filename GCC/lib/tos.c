/* tos.c - GEMDOS, BIOS and XBIOS calls. The MiNT and Falcon ones are in
   LIB/PC10BIND.S. */

#include "tos.h"

/* Push the arguments, last one first, then the function number. Everything
   is in registers when the pushing starts, so the moving stack pointer does
   no harm. TOS may change D0-D2 and A0-A2. */
#define CLOBBER "d1", "d2", "a0", "a1", "a2", "cc", "memory"
#define S(x) #x
#define TRAP(trap, op, push, size, args...) \
  __extension__ ({ \
    register long _ret __asm__("d0"); \
    __asm__ volatile( push "move.w #" S(op) ",-(%%sp)\n\ttrap #" S(trap) \
        "\n\tlea " S(size) "(%%sp),%%sp" : "=r"(_ret) : args : CLOBBER ); \
    _ret; })
#define W(n) "move.w %" S(n) ",-(%%sp)\n\t"
#define L(n) "move.l %" S(n) ",-(%%sp)\n\t"

/* the values live in registers that TOS keeps */
#define V "d"
#define P "a"

void Cconout( int c )           { TRAP( 1, 2, W(1), 4, V(c) ); }
long Crawcin( void )            { return TRAP( 1, 7, "", 2 ); }
long Crawio( int c )            { return TRAP( 1, 6, W(1), 4, V(c) ); }
long Cnecin( void )             { return TRAP( 1, 8, "", 2 ); }
int  Cconis( void )             { return TRAP( 1, 11, "", 2 ); }
int  Cconws( const char *str )  { return TRAP( 1, 9, L(1), 6, P(str) ); }
long Dsetdrv( int drive )       { return TRAP( 1, 14, W(1), 4, V(drive) ); }
int  Dgetdrv( void )            { return TRAP( 1, 25, "", 2 ); }
void Fsetdta( DTA *dta )        { TRAP( 1, 26, L(1), 6, P(dta) ); }
DTA  *Fgetdta( void )           { return (DTA *)TRAP( 1, 47, "", 2 ); }
int  Sversion( void )           { return TRAP( 1, 48, "", 2 ); }

void Pterm0( void )
{
  for(;;) TRAP( 1, 0, "", 2 );
}

void Pterm( int ret )
{
  for(;;) TRAP( 1, 76, W(1), 4, V(ret) );
}

void Ptermres( long keep, int ret )
{
  for(;;) TRAP( 1, 49, W(2) L(1), 8, V(keep), V(ret) );
}

int  Dfree( DISKINFO *info, int drive )
  { return TRAP( 1, 54, W(2) L(1), 8, P(info), V(drive) ); }
int  Dcreate( const char *path )
  { return TRAP( 1, 57, L(1), 6, P(path) ); }
int  Ddelete( const char *path )
  { return TRAP( 1, 58, L(1), 6, P(path) ); }
int  Dsetpath( const char *path )
  { return TRAP( 1, 59, L(1), 6, P(path) ); }
int  Dgetpath( char *path, int drive )
  { return TRAP( 1, 71, W(2) L(1), 8, P(path), V(drive) ); }

long Fcreate( const char *name, int attr )
  { return TRAP( 1, 60, W(2) L(1), 8, P(name), V(attr) ); }
long Fopen( const char *name, int mode )
  { return TRAP( 1, 61, W(2) L(1), 8, P(name), V(mode) ); }
int  Fclose( int hand )
  { return TRAP( 1, 62, W(1), 4, V(hand) ); }
long Fread( int hand, long len, void *buf )
  { return TRAP( 1, 63, L(3) L(2) W(1), 12, V(hand), V(len), P(buf) ); }
long Fwrite( int hand, long len, const void *buf )
  { return TRAP( 1, 64, L(3) L(2) W(1), 12, V(hand), V(len), P(buf) ); }
int  Fdelete( const char *name )
  { return TRAP( 1, 65, L(1), 6, P(name) ); }
long Fseek( long offset, int hand, int mode )
  { return TRAP( 1, 66, W(3) W(2) L(1), 10, V(offset), V(hand), V(mode) ); }
int  Fattrib( const char *name, int set, int attr )
  { return TRAP( 1, 67, W(3) W(2) L(1), 10, P(name), V(set), V(attr) ); }
int  Fdup( int hand )
  { return TRAP( 1, 69, W(1), 4, V(hand) ); }
int  Fforce( int std, int hand )
  { return TRAP( 1, 70, W(2) W(1), 6, V(std), V(hand) ); }
int  Fsfirst( const char *name, int attr )
  { return TRAP( 1, 78, W(2) L(1), 8, P(name), V(attr) ); }
int  Fsnext( void )
  { return TRAP( 1, 79, "", 2 ); }
int  Frename( int zero, const char *from, const char *to )
  { return TRAP( 1, 86, L(3) L(2) W(1), 12, V(zero), P(from), P(to) ); }
int  Fdatime( DOSTIME *time, int hand, int set )
  { return TRAP( 1, 87, W(3) W(2) L(1), 10, P(time), V(hand), V(set) ); }

unsigned int Tgetdate( void )   { return TRAP( 1, 42, "", 2 ); }
int  Tsetdate( int date )       { return TRAP( 1, 43, W(1), 4, V(date) ); }
unsigned int Tgettime( void )   { return TRAP( 1, 44, "", 2 ); }
int  Tsettime( int time )       { return TRAP( 1, 45, W(1), 4, V(time) ); }

void *Malloc( long len )
  { return (void *)TRAP( 1, 72, L(1), 6, V(len) ); }
void *Mxalloc( long len, int mode )
  { return (void *)TRAP( 1, 68, W(2) L(1), 8, V(len), V(mode) ); }
int  Mfree( void *addr )
  { return TRAP( 1, 73, L(1), 6, P(addr) ); }
int  Mshrink( int zero, void *addr, long len )
  { return TRAP( 1, 74, L(3) L(2) W(1), 12, V(zero), P(addr), V(len) ); }
long Pexec( int mode, char *name, void *tail, void *env )
  { return TRAP( 1, 75, L(4) L(3) L(2) W(1), 16, V(mode), P(name), P(tail),
        P(env) ); }

int  Bconstat( int dev )        { return TRAP( 13, 1, W(1), 4, V(dev) ); }
long Bconin( int dev )          { return TRAP( 13, 2, W(1), 4, V(dev) ); }
void Bconout( int dev, int c )  { TRAP( 13, 3, W(2) W(1), 6, V(dev), V(c) ); }
long Mediach( int drive )       { return TRAP( 13, 9, W(1), 4, V(drive) ); }
long Drvmap( void )             { return TRAP( 13, 10, "", 2 ); }
long Kbshift( int mode )        { return TRAP( 13, 11, W(1), 4, V(mode) ); }

long Rwabs( int flag, void *buf, int count, int sector, int drive )
  { return TRAP( 13, 4, W(5) W(4) W(3) L(2) W(1), 14, V(flag), P(buf),
        V(count), V(sector), V(drive) ); }
void (*Setexc( int num, void (*func)() ))()
  { return (void (*)())TRAP( 13, 5, L(2) W(1), 8, V(num), P(func) ); }
BPB  *Getbpb( int drive )       { return (BPB *)TRAP( 13, 7, W(1), 4, V(drive) ); }
long Bcostat( int dev )         { return TRAP( 13, 8, W(1), 4, V(dev) ); }

void *Physbase( void )          { return (void *)TRAP( 14, 2, "", 2 ); }
void *Logbase( void )           { return (void *)TRAP( 14, 3, "", 2 ); }
int  Getrez( void )             { return TRAP( 14, 4, "", 2 ); }
void Setscreen( void *log, void *phys, int rez )
  { TRAP( 14, 5, W(3) L(2) L(1), 12, P(log), P(phys), V(rez) ); }
IOREC *Iorec( int dev )
  { return (IOREC *)TRAP( 14, 14, W(1), 4, V(dev) ); }
KEYTAB *Keytbl( void *unshift, void *shift, void *caps )
  { return (KEYTAB *)TRAP( 14, 16, L(3) L(2) L(1), 14, P(unshift), P(shift),
        P(caps) ); }
long Supexec( long (*func)() )  { return TRAP( 14, 38, L(1), 6, P(func) ); }
KBDVBASE *Kbdvbase( void )      { return (KBDVBASE *)TRAP( 14, 34, "", 2 ); }
int  Setcolor( int num, int color )
  { return TRAP( 14, 7, W(2) W(1), 6, V(num), V(color) ); }
int  Floprd( void *buf, long zero, int dev, int sector, int track, int side,
    int count )
  { return xbios( 8, buf, zero, dev, sector, track, side, count ); }
int  Flopwr( void *buf, long zero, int dev, int sector, int track, int side,
    int count )
  { return xbios( 9, buf, zero, dev, sector, track, side, count ); }
int  Flopfmt( void *buf, long zero, int dev, int spt, int track, int side,
    int interleave, long magic, int virgin )
  { return xbios( 10, buf, zero, dev, spt, track, side, interleave, magic,
        virgin ); }
long Rsconf( int baud, int ctrl, int ucr, int rsr, int tsr, int scr )
  { return xbios( 15, baud, ctrl, ucr, rsr, tsr, scr ); }
long Random( void )             { return TRAP( 14, 17, "", 2 ); }
void Scrdmp( void )             { TRAP( 14, 20, "", 2 ); }
int  Cursconf( int func, int rate )
  { return TRAP( 14, 21, W(2) W(1), 6, V(func), V(rate) ); }
void Settime( unsigned long time ) { TRAP( 14, 22, L(1), 6, V(time) ); }
unsigned long Gettime( void )   { return TRAP( 14, 23, "", 2 ); }
int  Setprt( int config )       { return TRAP( 14, 33, W(1), 4, V(config) ); }
int  Kbrate( int first, int repeat )
  { return TRAP( 14, 35, W(2) W(1), 6, V(first), V(repeat) ); }
void Vsync( void )              { TRAP( 14, 37, "", 2 ); }
long Floprate( int dev, int rate )
  { return TRAP( 14, 41, W(2) W(1), 6, V(dev), V(rate) ); }
int  Blitmode( int mode )       { return TRAP( 14, 64, W(1), 4, V(mode) ); }
void EsetPalette( int start, int count, int *colors )
  { TRAP( 14, 84, L(3) W(2) W(1), 10, V(start), V(count), P(colors) ); }
void EgetPalette( int start, int count, int *colors )
  { TRAP( 14, 85, L(3) W(2) W(1), 10, V(start), V(count), P(colors) ); }
