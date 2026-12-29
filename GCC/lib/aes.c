/* aes.c - the AES calls that NeoDesk makes, in place of the ones in
   LIB/NEW_GEM.LIB. */

#include "aes.h"
#include "pc10.h"
#include "new_aes.h"
#include "xwind.h"

GEMPARBLK _GemParBlk;
#define contrl  _GemParBlk.contrl
#define intin   _GemParBlk.intin
#define intout  _GemParBlk.intout
#define addrin  _GemParBlk.addrin

static void *pb[6] = { contrl, _GemParBlk.global, intin, intout, addrin,
    _GemParBlk.addrout };

static int aes( int op, int ints, int outs, int addrs )
{
  register long d0 __asm__("d0") = 200;
  register void *d1 __asm__("d1");

  contrl[0] = op;
  contrl[1] = ints;
  contrl[2] = outs;
  contrl[3] = addrs;
  contrl[4] = op==112;                  /* rsrc_gaddr: an address back */
  d1 = pb;
  __asm__ volatile( "trap #2" : "+d"(d0), "+d"(d1) : :
      "d2", "a0", "a1", "a2", "cc", "memory" );
  return intout[0];
}

int appl_init( void )
{
  return aes( 10, 0, 1, 0 );
}

int appl_read( int id, int len, void *buf )
{
  intin[0] = id;
  intin[1] = len;
  addrin[0] = buf;
  return aes( 11, 2, 1, 1 );
}

int appl_write( int id, int len, void *buf )
{
  intin[0] = id;
  intin[1] = len;
  addrin[0] = buf;
  return aes( 12, 2, 1, 1 );
}

void appl_yield( void )
{
  aes( 17, 0, 1, 0 );
}

int evnt_multi( int flags, int clicks, int mask, int state,
    int m1flags, int m1x, int m1y, int m1w, int m1h,
    int m2flags, int m2x, int m2y, int m2w, int m2h,
    int *buf, int low, int high, int *mx, int *my, int *button,
    int *shift, int *key, int *times )
{
  int *i = intin;

  *i++ = flags;
  *i++ = clicks;
  *i++ = mask;
  *i++ = state;
  *i++ = m1flags;
  *i++ = m1x;
  *i++ = m1y;
  *i++ = m1w;
  *i++ = m1h;
  *i++ = m2flags;
  *i++ = m2x;
  *i++ = m2y;
  *i++ = m2w;
  *i++ = m2h;
  *i++ = low;
  *i   = high;
  addrin[0] = buf;
  aes( 25, 16, 7, 1 );
  *mx = intout[1];
  *my = intout[2];
  *button = intout[3];
  *shift = intout[4];
  *key = intout[5];
  *times = intout[6];
  return intout[0];
}

int menu_bar( OBJECT *tree, int show )
{
  intin[0] = show;
  addrin[0] = tree;
  return aes( 30, 1, 1, 1 );
}

int menu_tnormal( OBJECT *tree, int title, int normal )
{
  intin[0] = title;
  intin[1] = normal;
  addrin[0] = tree;
  return aes( 33, 2, 1, 1 );
}

int objc_draw( OBJECT *tree, int start, int depth, int x, int y, int w,
    int h )
{
  intin[0] = start;
  intin[1] = depth;
  intin[2] = x;
  intin[3] = y;
  intin[4] = w;
  intin[5] = h;
  addrin[0] = tree;
  return aes( 42, 6, 1, 1 );
}

int form_do( OBJECT *tree, int start )
{
  intin[0] = start;
  addrin[0] = tree;
  return aes( 50, 1, 1, 1 );
}

int form_dial( int flag, int x1, int y1, int w1, int h1, int x2, int y2,
    int w2, int h2 )
{
  int *i = intin;

  *i++ = flag;
  *i++ = x1;
  *i++ = y1;
  *i++ = w1;
  *i++ = h1;
  *i++ = x2;
  *i++ = y2;
  *i++ = w2;
  *i   = h2;
  return aes( 51, 9, 1, 0 );
}

int form_alert( int button, const char *str )
{
  intin[0] = button;
  addrin[0] = (void *)str;
  return aes( 52, 1, 1, 1 );
}

int graf_handle( int *char_w, int *char_h, int *box_w, int *box_h )
{
  aes( 77, 0, 5, 0 );
  *char_w = intout[1];
  *char_h = intout[2];
  *box_w = intout[3];
  *box_h = intout[4];
  return intout[0];
}

int graf_mouse( int num, MFORM *form )
{
  intin[0] = num;
  addrin[0] = form;
  return aes( 78, 1, 1, 1 );
}

static int wind_xywh( int op, int num, int x, int y, int w, int h )
{
  intin[0] = num;
  intin[1] = x;
  intin[2] = y;
  intin[3] = w;
  intin[4] = h;
  return aes( op, 5, 1, 0 );
}

int wind_create( int kind, int x, int y, int w, int h )
{
  return wind_xywh( 100, kind, x, y, w, h );
}

int wind_open( int handle, int x, int y, int w, int h )
{
  return wind_xywh( 101, handle, x, y, w, h );
}

int wind_close( int handle )
{
  intin[0] = handle;
  return aes( 102, 1, 1, 0 );
}

int wind_delete( int handle )
{
  intin[0] = handle;
  return aes( 103, 1, 1, 0 );
}

/* the values, ints or pointers, follow on the stack */
int wind_set( int handle, int field, ... )
{
  int *arg = __builtin_next_arg(field), i;

  intin[0] = handle;
  intin[1] = field;
  for( i=2; i<6; i++ ) intin[i] = *arg++;
  return aes( 105, 6, 1, 0 );
}

int shel_write( int doex, int gr, int cr, char *cmd, char *tail )
{
  intin[0] = doex;
  intin[1] = gr;
  intin[2] = cr;
  addrin[0] = cmd;
  addrin[1] = tail;
  return aes( 121, 3, 1, 2 );
}


/* As with Pure C, the number of results depends on the field: many callers
   do not pass four pointers. */
int wind_get( int handle, int field, ... )
{
  static const char num[33] = { 4, 0, 0, 0, 4, 4, 4, 4, 1, 1, 3, 4, 4, 0, 2, 1, 1, 4, 3, 3, 4, 0, 0, 0, 1, 1, 3, 4, 4, 0, 2, 4, 4 },
      xnum[16] = { 2, 3, 1, 1, 0, 4, 3, 3, 4, 1, 1, 1, 1, 1, 2, 2 };        /* X_WF_MENU and up */
  int **arg = __builtin_next_arg(field), i, n;

  intin[0] = handle;
  intin[1] = field;
  if( field==WF_COLOR || field==WF_DCOLOR || field==X_WF_DCOLSTAT )
      intin[2] = **arg;                 /* which part of the window */
  aes( 104, 2, 5, 0 );
  i = ((unsigned)field>>8)-0x11;
  if( (unsigned)field<33 ) n = num[field];
  else n = !(field&0xff) && i>=0 && i<=16 ? (i<16 ? xnum[i] : 4) : 0;
  for( i=1; i<=n; i++ ) *(*arg++) = intout[i];
  return intout[0];
}

static int wcalc( int op, int *in, int num, int *outx, int *outy, int *outw,
    int *outh )
{
  int i;

  for( i=0; i<num; i++ ) intin[i] = *in++;
  aes( op, num, 5, 0 );
  *outx = intout[1];
  *outy = intout[2];
  *outw = intout[3];
  *outh = intout[4];
  return intout[0];
}

int wind_calc( int type, int kind, int inx, int iny, int inw, int inh,
    int *outx, int *outy, int *outw, int *outh )
{
  int in[6];

  in[0] = type;
  in[1] = kind;
  in[2] = inx;
  in[3] = iny;
  in[4] = inw;
  in[5] = inh;
  return wcalc( 108, in, 6, outx, outy, outw, outh );
}

int x_wind_calc( int type, int kind, int xkind, int inx, int iny, int inw,
    int inh, int *outx, int *outy, int *outw, int *outh )
{
  int in[7];

  in[0] = type;
  in[1] = kind;
  in[2] = xkind;
  in[3] = inx;
  in[4] = iny;
  in[5] = inw;
  in[6] = inh;
  return wcalc( 0x7154, in, 7, outx, outy, outw, outh );
}

int x_wind_create( int kind, int xkind, int x, int y, int w, int h )
{
  intin[0] = kind;
  intin[1] = xkind;
  intin[2] = x;
  intin[3] = y;
  intin[4] = w;
  intin[5] = h;
  return aes( 0x7153, 6, 1, 0 );
}

/* number, up to three ints and up to three addresses in, one int out */
static int call( int op, int counts, int i0, int i1, int i2, const void *a0,
    const void *a1, const void *a2 )
{
  intin[0] = i0;
  intin[1] = i1;
  intin[2] = i2;
  addrin[0] = (void *)a0;
  addrin[1] = (void *)a1;
  addrin[2] = (void *)a2;
  return aes( op, counts>>8, counts>>4&15, counts&15 );
}

int appl_find( const char *name )
  { return call( 13, 0x011, 0, 0, 0, name, 0L, 0L ); }
int appl_exit( void )
  { return aes( 19, 0, 1, 0 ); }
int appl_search( int mode, char *name, int *type, int *id )
{
  call( 18, 0x131, mode, 0, 0, name, 0L, 0L );
  *type = intout[1];
  *id = intout[2];
  return intout[0];
}
int appl_getinfo( int type, int *out1, int *out2, int *out3, int *out4 )
{
  call( 130, 0x150, type, 0, 0, 0L, 0L, 0L );
  *out1 = intout[1];
  *out2 = intout[2];
  *out3 = intout[3];
  *out4 = intout[4];
  return intout[0];
}

int evnt_keybd( void )
  { return aes( 20, 0, 1, 0 ); }
int evnt_button( int clicks, int mask, int state, int *mx, int *my,
    int *button, int *shift )
{
  call( 21, 0x350, clicks, mask, state, 0L, 0L, 0L );
  *mx = intout[1];
  *my = intout[2];
  *button = intout[3];
  *shift = intout[4];
  return intout[0];
}
int evnt_mesag( int *buf )
  { return call( 23, 0x011, 0, 0, 0, buf, 0L, 0L ); }
int evnt_timer( int low, int high )
  { return call( 24, 0x210, low, high, 0, 0L, 0L, 0L ); }
int evnt_dclick( int new, int getset )
  { return call( 26, 0x210, new, getset, 0, 0L, 0L, 0L ); }

int menu_icheck( OBJECT *tree, int item, int check )
  { return call( 31, 0x211, item, check, 0, tree, 0L, 0L ); }
int menu_ienable( OBJECT *tree, int item, int enable )
  { return call( 32, 0x211, item, enable, 0, tree, 0L, 0L ); }
int menu_text( OBJECT *tree, int item, const char *text )
  { return call( 34, 0x112, item, 0, 0, tree, text, 0L ); }
int menu_register( int id, const char *name )
  { return call( 35, 0x111, id, 0, 0, name, 0L, 0L ); }
int menu_popup( MENU *menu, int x, int y, MENU *out )
  { return call( 36, 0x212, x, y, 0, menu, out, 0L ); }

int objc_add( OBJECT *tree, int parent, int child )
  { return call( 40, 0x211, parent, child, 0, tree, 0L, 0L ); }
int objc_delete( OBJECT *tree, int obj )
  { return call( 41, 0x111, obj, 0, 0, tree, 0L, 0L ); }
int objc_find( OBJECT *tree, int start, int depth, int mx, int my )
{
  intin[3] = my;
  return call( 43, 0x411, start, depth, mx, tree, 0L, 0L );
}
int objc_offset( OBJECT *tree, int obj, int *x, int *y )
{
  call( 44, 0x131, obj, 0, 0, tree, 0L, 0L );
  *x = intout[1];
  *y = intout[2];
  return intout[0];
}
int objc_change( OBJECT *tree, int obj, int zero, int x, int y, int w, int h,
    int state, int redraw )
{
  intin[3] = y;
  intin[4] = w;
  intin[5] = h;
  intin[6] = state;
  intin[7] = redraw;
  return call( 47, 0x811, obj, zero, x, tree, 0L, 0L );
}
int objc_sysvar( int mode, int which, int in1, int in2, int *out1, int *out2 )
{
  intin[3] = in2;
  call( 48, 0x430, mode, which, in1, 0L, 0L, 0L );
  *out1 = intout[1];
  *out2 = intout[2];
  return intout[0];
}

int form_error( int num )
  { return call( 53, 0x110, num, 0, 0, 0L, 0L, 0L ); }
static int center( int op, OBJECT *tree, int *x, int *y, int *w, int *h )
{
  call( op, 0x051, 0, 0, 0, tree, 0L, 0L );
  *x = intout[1];
  *y = intout[2];
  *w = intout[3];
  *h = intout[4];
  return intout[0];
}
int form_center( OBJECT *tree, int *x, int *y, int *w, int *h )
  { return center( 54, tree, x, y, w, h ); }
int x_form_center( OBJECT *tree, int *x, int *y, int *w, int *h )
  { return center( 0x7110, tree, x, y, w, h ); }
int form_keybd( OBJECT *tree, int obj, int next, int key, int *newobj,
    int *newkey )
{
  call( 55, 0x331, obj, key, next, tree, 0L, 0L );
  *newobj = intout[1];
  *newkey = intout[2];
  return intout[0];
}
int form_button( OBJECT *tree, int obj, int clicks, int *newobj )
{
  call( 56, 0x221, obj, clicks, 0, tree, 0L, 0L );
  *newobj = intout[1];
  return intout[0];
}

int graf_rubberbox( int x, int y, int minw, int minh, int *w, int *h )
{
  intin[3] = minh;
  call( 70, 0x430, x, y, minw, 0L, 0L, 0L );
  *w = intout[1];
  *h = intout[2];
  return intout[0];
}
int graf_dragbox( int w, int h, int x, int y, int bx, int by, int bw, int bh,
    int *endx, int *endy )
{
  intin[3] = y;
  intin[4] = bx;
  intin[5] = by;
  intin[6] = bw;
  intin[7] = bh;
  call( 71, 0x830, w, h, x, 0L, 0L, 0L );
  *endx = intout[1];
  *endy = intout[2];
  return intout[0];
}
int graf_growbox( int x1, int y1, int w1, int h1, int x2, int y2, int w2,
    int h2 )
{
  intin[3] = h1;
  intin[4] = x2;
  intin[5] = y2;
  intin[6] = w2;
  intin[7] = h2;
  return call( 73, 0x810, x1, y1, w1, 0L, 0L, 0L );
}
int graf_slidebox( OBJECT *tree, int parent, int obj, int vert )
  { return call( 76, 0x311, parent, obj, vert, tree, 0L, 0L ); }
int graf_mkstate( int *mx, int *my, int *button, int *shift )
{
  aes( 79, 0, 5, 0 );
  *mx = intout[1];
  *my = intout[2];
  *button = intout[3];
  *shift = intout[4];
  return intout[0];
}

int scrp_read( char *path )
  { return call( 80, 0x011, 0, 0, 0, path, 0L, 0L ); }
int scrp_write( char *path )
  { return call( 81, 0x011, 0, 0, 0, path, 0L, 0L ); }

int fsel_input( char *path, char *file, int *button )
{
  call( 90, 0x022, 0, 0, 0, path, file, 0L );
  *button = intout[1];
  return intout[0];
}
int fsel_exinput( char *path, char *file, int *button, char *label )
{
  call( 91, 0x023, 0, 0, 0, path, file, label );
  *button = intout[1];
  return intout[0];
}

int wind_find( int x, int y )
  { return call( 106, 0x210, x, y, 0, 0L, 0L, 0L ); }
int wind_update( int flag )
  { return call( 107, 0x110, flag, 0, 0, 0L, 0L, 0L ); }
int wind_new( void )
  { return aes( 109, 0, 0, 0 ); }

int rsrc_load( const char *name )
  { return call( 110, 0x011, 0, 0, 0, name, 0L, 0L ); }
int rsrc_free( void )
  { return aes( 111, 0, 1, 0 ); }
int rsrc_gaddr( int type, int index, void *addr )
{
  intin[0] = type;
  intin[1] = index;
  aes( 112, 2, 1, 0 );
  *(void **)addr = _GemParBlk.addrout[0];
  return intout[0];
}
int rsrc_rcfix( RSHDR *rsc )
  { return call( 115, 0x011, 0, 0, 0, rsc, 0L, 0L ); }

int shel_read( char *cmd, char *tail )
  { return call( 120, 0x012, 0, 0, 0, cmd, tail, 0L ); }
int shel_find( char *path )
  { return call( 124, 0x011, 0, 0, 0, path, 0L, 0L ); }
int shel_envrn( char **value, char *name )
  { return call( 125, 0x012, 0, 0, 0, value, name, 0L ); }

/* Geneva's own: function 0x7100 and up, see XWINDGFA.LST in Geneva's PROGRAM
   folder */

int x_appl_flags( int getset, int index, APPFLAGS *flags )
  { return call( 0x7100, 0x211, getset, index, 0, flags, 0L, 0L ); }
int x_form_error( char *fmt, int num )
  { return call( 0x7111, 0x111, num, 0, 0, fmt, 0L, 0L ); }
int x_graf_blit( GRECT *r1, GRECT *r2 )
  { return call( 0x7130, 0x012, 0, 0, 0, r1, r2, 0L ); }
int x_graf_rubberbox( GRECT *area, GRECT *outer, int minw, int minh, int maxw,
    int maxh, int snap, int lag )
{
  intin[3] = maxh;
  intin[4] = snap;
  intin[5] = lag;
  return call( 0x7131, 0x612, minw, minh, maxw, area, outer, 0L );
}
int x_wdial_draw( int handle, int start, int depth )
  { return call( 0x7150, 0x310, handle, start, depth, 0L, 0L, 0L ); }
int x_wdial_change( int handle, int object, int newstate )
  { return call( 0x7151, 0x310, handle, object, newstate, 0L, 0L, 0L ); }
int x_wind_tree( int mode, WIND_TREE *wt )
  { return call( 0x7152, 0x111, mode, 0, 0, wt, 0L, 0L ); }
int x_scrp_get( char *out, int dodelete )
  { return call( 0x7160, 0x111, dodelete, 0, 0, out, 0L, 0L ); }
int x_help( char *topic, char *helpfile, int sensitive )
  { return call( 0x7185, 0x112, sensitive, 0, 0, topic, helpfile, 0L ); }
int x_fsel_input( char *path, int pathlen, char *file, int sels, int *button,
    char *label )
{
  call( 0x7120, 0x223, pathlen, sels, 0, path, file, label );
  *button = intout[1];
  return intout[0];
}
