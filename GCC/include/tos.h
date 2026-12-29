/* tos.h - the parts of GEMDOS, BIOS and XBIOS that NeoDesk uses, with the
   names that Pure C gives them. The code is in lib/tos.c. PC10.H adds the
   MiNT and Falcon calls. */

#ifndef __TOS__H
#define __TOS__H

#define FA_READONLY     0x01
#define FA_HIDDEN       0x02
#define FA_SYSTEM       0x04
#define FA_VOLUME       0x08
#define FA_SUBDIR       0x10
#define FA_ARCHIVE      0x20

#define SIG_DFL         0L
#define SIG_IGN         1L

typedef struct
{
  char d_reserved[21];
  unsigned char d_attrib;
  unsigned int d_time, d_date;
  unsigned long d_length;
  char d_fname[14];
} DTA;

typedef struct { unsigned int time, date; } DOSTIME;

typedef struct { unsigned long b_free, b_total, b_secsiz, b_clsiz; } DISKINFO;

typedef struct baspag
{
  void *p_lowtpa, *p_hitpa;
  void *p_tbase;
  long p_tlen;
  void *p_dbase;
  long p_dlen;
  void *p_bbase;
  long p_blen;
  DTA *p_dta;
  struct baspag *p_parent;
  long p_resrvd0;
  char *p_env;
  char p_stdfh[6];
  char p_resrvd1, p_curdrv;
  long p_resrvd2[18];
  char p_cmdlin[128];
} BASPAG;

typedef struct
{
  unsigned char length;
  char command_tail[129];       /* an even size, as with Pure C */
} COMMAND;

typedef struct
{
  void *ibuf;
  int ibufsiz, ibufhd, ibuftl, ibuflow, ibufhi;
} IOREC;

typedef struct
{
  int recsiz, clsiz, clsizb, rdlen, fsiz, fatrec, datrec, numcl, bflags;
} BPB;

typedef struct { char *unshift, *shift, *capslock; } KEYTAB;

typedef struct
{
  void (*kb_midivec)(), (*kb_vkbderr)(), (*kb_vmiderr)(), (*kb_statvec)(),
       (*kb_mousevec)(), (*kb_clockvec)(), (*kb_joyvec)(), (*kb_midisys)(),
       (*kb_kbdsys)();
} KBDVBASE;

typedef struct _syshdr
{
  unsigned int os_entry, os_version;
  void *os_start;
  struct _syshdr *os_base;
  void *os_membot, *os_rsv1;
  long *os_magic;
  long os_gendat;
  int os_palmode, os_gendatg;
  void *_root;                  /* TOS 1.02 and newer from here on */
  long *kbshift;
  BASPAG **_run;
  void *p_rsv2;
} SYSHDR;

extern BASPAG *_BasPag;
extern long _PgmSize;
extern int _app;                /* 0: desk accessory */

void Pterm0( void ) __attribute__((noreturn));
void Cconout( int c );
long Crawcin( void );
long Crawio( int c );
long Cnecin( void );
int  Cconis( void );
int  Cconws( const char *str );
long Dsetdrv( int drive );
int  Dgetdrv( void );
void Fsetdta( DTA *dta );
long Super( void *stack );
DTA  *Fgetdta( void );
int  Sversion( void );
void Pterm( int ret ) __attribute__((noreturn));
void Ptermres( long keep, int ret ) __attribute__((noreturn));
int  Dfree( DISKINFO *info, int drive );
int  Dcreate( const char *path );
int  Ddelete( const char *path );
int  Dsetpath( const char *path );
long Fcreate( const char *name, int attr );
long Fopen( const char *name, int mode );
int  Fclose( int hand );
long Fread( int hand, long len, void *buf );
long Fwrite( int hand, long len, const void *buf );
int  Fdelete( const char *name );
long Fseek( long offset, int hand, int mode );
int  Fattrib( const char *name, int set, int attr );
int  Fdup( int hand );
int  Fforce( int std, int hand );
int  Dgetpath( char *path, int drive );
int  Fsfirst( const char *name, int attr );
int  Fsnext( void );
int  Frename( int zero, const char *from, const char *to );
unsigned int Tgetdate( void );
unsigned int Tgettime( void );
int  Tsetdate( int date );
int  Tsettime( int time );
int  Fdatime( DOSTIME *time, int hand, int set );

void *Malloc( long len );
void *Mxalloc( long len, int mode );
int  Mfree( void *addr );
int  Mshrink( int zero, void *addr, long len );
long Pexec( int mode, char *name, void *tail, void *env );

int  Bconstat( int dev );
long Bconin( int dev );
void Bconout( int dev, int c );
long Mediach( int drive );
long Rwabs( int flag, void *buf, int count, int sector, int drive );
void (*Setexc( int num, void (*func)() ))();
BPB  *Getbpb( int drive );
long Bcostat( int dev );
long Drvmap( void );
long Kbshift( int mode );

void *Logbase( void );
int  Getrez( void );
void Setscreen( void *log, void *phys, int rez );
void Scrdmp( void );
void *Physbase( void );
int  Setcolor( int num, int color );
int  Floprd( void *buf, long zero, int dev, int sector, int track, int side,
         int count );
int  Flopwr( void *buf, long zero, int dev, int sector, int track, int side,
         int count );
int  Flopfmt( void *buf, long zero, int dev, int spt, int track, int side,
         int interleave, long magic, int virgin );
long Rsconf( int baud, int ctrl, int ucr, int rsr, int tsr, int scr );
long Random( void );
int  Cursconf( int func, int rate );
void Settime( unsigned long time );
unsigned long Gettime( void );
int  Setprt( int config );
int  Kbrate( int first, int repeat );
void Vsync( void );
int  Blitmode( int mode );
long Floprate( int dev, int rate );
void EsetPalette( int start, int count, int *colors );
void EgetPalette( int start, int count, int *colors );
IOREC *Iorec( int dev );
KEYTAB *Keytbl( void *unshift, void *shift, void *caps );
KBDVBASE *Kbdvbase( void );
long Supexec( long (*func)() );
long cdecl gemdos( int op, ... );
long cdecl xbios( int op, ... );

#endif
