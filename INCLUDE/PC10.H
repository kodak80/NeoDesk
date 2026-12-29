/* PC10.H - lets NeoDesk compile with Pure C 1.0 (Sep 1991).

   NeoDesk was written for Pure C 1.1, whose AES.H, TOS.H and VDI.H already
   have the MultiTOS, MiNT, Falcon and FSM GDOS definitions below. Each
   part is skipped when the compiler's own header has it. The functions
   that Pure C 1.0's libraries lack are in LIB\PC10BIND.S. */

#ifndef __PC10__
#define __PC10__

#include "tos.h"
#include "aes.h"
#include "vdi.h"

/* the address of the first argument after "last" in a function( ... ) */
#ifdef __GNUC__
  #define VARARGS(last) __builtin_next_arg(last)
#else
  #define VARARGS(last) &...
#endif

/* shown after the version number, to tell the builds apart */
#ifdef __GNUC__
  #define VER_COMP "-gcc"
#else
  #define VER_COMP ""
#endif

/* Changed by an interrupt or by assembler code. GCC must not keep these in a
   register, or loops that wait for them never end. */
#ifdef __GNUC__
  #define IVAR volatile
#else
  #define IVAR
#endif

#ifndef AP_TERM                 /***** AES 4.x *****/

#define PC10_AES

#define WM_UNTOPPED     30      /* messages */
#define WM_ONTOP        31
#define AP_TERM         50
#define AP_TFAIL        51
#define AP_RESCHG       57
#define SHUT_COMPLETED  60
#define AP_DRAGDROP     63
#define CH_EXIT         90      /* 80 before Geneva 007 */

#define WF_OWNER        20      /* wind_get/wind_set */
#define WF_BEVENT       24

#ifndef G_CICON
#define G_CICON         33
#endif

typedef struct cicon_data
{
  int num_planes;
  int *col_data, *col_mask;
  int *sel_data, *sel_mask;
  struct cicon_data *next_res;
} CICON;

typedef struct cicon_blk
{
  ICONBLK monoblk;
  CICON *mainlist;
} CICONBLK;

typedef struct
{
  OBJECT *mn_tree;
  int mn_menu, mn_item, mn_scroll, mn_keystate;
} MENU;

typedef struct
{
  long Display, Drag, Delay, Speed;
  int Height;
} MN_SET;

int rsrc_rcfix( RSHDR *rsc );
int menu_popup( MENU *menu, int x, int y, MENU *out );
int menu_attach( int flag, OBJECT *tree, int item, MENU *menu );
int menu_istart( int flag, OBJECT *tree, int imenu, int item );
int menu_settings( int flag, MN_SET *values );

#endif

#ifndef SA_NOCLDSTOP            /***** MiNT and Falcon *****/

#define SIGINT          2
#define SIGQUIT         3
#define SIGKILL         9
#define SIGBUS          10
#define SIGSEGV         11
#define SIGPIPE         13
#define SIGTERM         15
#define SIGSTOP         17
#define SIGTSTP         18
#define SIGCONT         19
#define SIGCHLD         20

#define SA_NOCLDSTOP    1

typedef struct
{
  void (*sa_handler)( long sig );
  long sa_mask;
  int sa_flags;
} SIGACTION;

typedef struct
{
  long msg1, msg2;
  int pid;
} MSG;

int  Syield( void );
int  Pgetpid( void );
int  Pnice( int delta );
int  Prenice( int pid, int delta );
int  Pkill( int pid, int sig );
int  Pdomain( int newdom );
int  Pfork( void );
int  Pvfork( void );
void *Psignal( int sig, void *handler );
void Psigreturn( void );
long Psigaction( int sig, SIGACTION *act, SIGACTION *oact );
long Psetlimit( int lim, long value );
long Pwait3( int flag, long *rusage );
long Pmsg( int mode, long mbox, MSG *msg );
int  Fselect( unsigned int timeout, long *rfds, long *wfds, long *xfds );

#endif

#ifndef COL80

#define BPS1            0       /* Vsetmode */
#define BPS2            1
#define BPS4            2
#define BPS8            3
#define BPS16           4
#define NUMCOLS         7
#define COL40           0x00
#define COL80           0x08
#define VGA_FALCON      0x10
#define PAL             0x20
#define OVERSCAN        0x40
#define STMODES         0x80
#define VERTFLAG        0x100

int  Vsetmode( int mode );
int  mon_type( void );

/* the unused argument is a long in Pure C 1.0 and a pointer in 1.1 */
#define Floprd( buf, x, dev, sec, trk, side, cnt ) \
        Floprd( buf, (long)(x), dev, sec, trk, side, cnt )
#define Flopwr( buf, x, dev, sec, trk, side, cnt ) \
        Flopwr( buf, (long)(x), dev, sec, trk, side, cnt )
#define Flopfmt( buf, x, dev, spt, trk, side, skew, magic, fill ) \
        Flopfmt( buf, (long)(x), dev, spt, trk, side, skew, magic, fill )

#endif

#ifdef PC10_AES                 /***** FSM GDOS / SpeedoGDOS *****/

typedef struct                  /* as laid out in NEW_GEM.LIB */
{
  int contrl[15];
  int intin[132];
  int intout[140];
  int ptsin[145];
  int ptsout[145];
} VDIPARBLK;

extern VDIPARBLK _VDIParBlk;

int  vst_arbpt( int handle, int point, int *chwd, int *chht,
        int *cellwd, int *cellht );
void vqt_advance( int handle, int ch, int *advx, int *advy,
        int *remx, int *remy );
void vst_charmap( int handle, int mode );

#endif

#endif
