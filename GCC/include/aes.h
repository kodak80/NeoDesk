/* aes.h - AES definitions that NeoDesk uses, with the names that Pure C gives
   them. NEW_AES.H, PC10.H and XWIND.H add the newer ones. The calls are in
   lib/aes.c. */

#ifndef __AES__
#define __AES__

#define ROOT            0

#define NONE            0x0000          /* ob_flags */
#define SELECTABLE      0x0001
#define DEFAULT         0x0002
#define EXIT            0x0004
#define EDITABLE        0x0008
#define RBUTTON         0x0010
#define LASTOB          0x0020
#define TOUCHEXIT       0x0040
#define HIDETREE        0x0080
#define INDIRECT        0x0100

#define NORMAL          0x00            /* ob_state */
#define SELECTED        0x01
#define CROSSED         0x02
#define CHECKED         0x04
#define DISABLED        0x08
#define OUTLINED        0x10
#define SHADOWED        0x20

#define G_BOX           20              /* ob_type */
#define G_TEXT          21
#define G_BOXTEXT       22
#define G_IMAGE         23
#define G_USERDEF       24
#define G_IBOX          25
#define G_BUTTON        26
#define G_BOXCHAR       27
#define G_STRING        28
#define G_FTEXT         29
#define G_FBOXTEXT      30
#define G_ICON          31
#define G_TITLE         32

#define WHITE           0               /* colors */
#define BLACK           1
#define RED             2
#define GREEN           3
#define BLUE            4
#define CYAN            5
#define YELLOW          6
#define MAGENTA         7
#define LWHITE          8
#define LBLACK          9
#define LRED            10
#define LGREEN          11
#define LBLUE           12
#define LCYAN           13
#define LYELLOW         14
#define LMAGENTA        15

#define IBM             3               /* TEDINFO */
#define SMALL           5
#define TE_LEFT         0
#define TE_RIGHT        1
#define TE_CNTR         2

#define ED_START        0               /* objc_edit */
#define ED_INIT         1
#define ED_CHAR         2
#define ED_END          3

#define MAX_DEPTH       8

#define FMD_START       0               /* form_dial */
#define FMD_GROW        1
#define FMD_SHRINK      2
#define FMD_FINISH      3

#define ARROW           0               /* graf_mouse */
#define TEXT_CRSR       1
#define HOURGLASS       2
#define BUSYBEE         2
#define POINT_HAND      3
#define FLAT_HAND       4
#define THIN_CROSS      5
#define THICK_CROSS     6
#define OUTLN_CROSS     7
#define USER_DEF        255
#define M_OFF           256
#define M_ON            257

#define MU_KEYBD        0x0001          /* evnt_multi */
#define MU_BUTTON       0x0002
#define MU_M1           0x0004
#define MU_M2           0x0008
#define MU_MESAG        0x0010
#define MU_TIMER        0x0020

#define MN_SELECTED     10              /* messages */
#define WM_REDRAW       20
#define WM_TOPPED       21
#define WM_CLOSED       22
#define WM_FULLED       23
#define WM_ARROWED      24
#define WM_HSLID        25
#define WM_VSLID        26
#define WM_SIZED        27
#define WM_MOVED        28
#define AC_OPEN         40
#define AC_CLOSE        41

#define WA_UPPAGE       0               /* WM_ARROWED */
#define WA_DNPAGE       1
#define WA_UPLINE       2
#define WA_DNLINE       3
#define WA_LFPAGE       4
#define WA_RTPAGE       5
#define WA_LFLINE       6
#define WA_RTLINE       7

#define END_UPDATE      0               /* wind_update */
#define BEG_UPDATE      1
#define END_MCTRL       2
#define BEG_MCTRL       3

#define NAME            0x0001          /* wind_create */
#define CLOSER          0x0002
#define FULLER          0x0004
#define MOVER           0x0008
#define INFO            0x0010
#define SIZER           0x0020
#define UPARROW         0x0040
#define DNARROW         0x0080
#define VSLIDE          0x0100
#define LFARROW         0x0200
#define RTARROW         0x0400
#define HSLIDE          0x0800

#define WC_BORDER       0               /* wind_calc */
#define WC_WORK         1

#define WF_KIND         1               /* wind_get, wind_set */
#define WF_NAME         2
#define WF_INFO         3
#define WF_WORKXYWH     4
#define WF_CURRXYWH     5
#define WF_PREVXYWH     6
#define WF_FULLXYWH     7
#define WF_HSLIDE       8
#define WF_VSLIDE       9
#define WF_TOP          10
#define WF_FIRSTXYWH    11
#define WF_NEXTXYWH     12
#define WF_NEWDESK      14
#define WF_HSLSIZE      15
#define WF_VSLSIZE      16
#define WF_SCREEN       17
#define WF_COLOR        18
#define WF_DCOLOR       19
#define WF_BOTTOM       25

#define W_BOX           0               /* window elements */
#define W_TITLE         1
#define W_CLOSER        2
#define W_NAME          3
#define W_FULLER        4
#define W_INFO          5
#define W_DATA          6
#define W_WORK          7
#define W_SIZER         8
#define W_VBAR          9
#define W_UPARROW       10
#define W_DNARROW       11
#define W_VSLIDE        12
#define W_VELEV         13
#define W_HBAR          14
#define W_LFARROW       15
#define W_RTARROW       16
#define W_HSLIDE        17
#define W_HELEV         18

#define R_TREE          0               /* rsrc_gaddr */
#define R_OBJECT        1
#define R_TEDINFO       2
#define R_ICONBLK       3
#define R_BITBLK        4
#define R_STRING        5
#define R_IMAGEDATA     6
#define R_OBSPEC        7
#define R_TEPTEXT       8
#define R_TEPTMPLT      9
#define R_TEPVALID      10
#define R_IBPMASK       11
#define R_IBPDATA       12
#define R_IPBTEXT       13
#define R_BIPDATA       14
#define R_FRSTR         15
#define R_FRIMG         16

typedef struct { int g_x, g_y, g_w, g_h; } GRECT;

typedef struct
{
  char *te_ptext, *te_ptmplt, *te_pvalid;
  int te_font, te_junk1, te_just, te_color, te_junk2, te_thickness,
      te_txtlen, te_tmplen;
} TEDINFO;

typedef struct
{
  int *ib_pmask, *ib_pdata;
  char *ib_ptext;
  int ib_char, ib_xchar, ib_ychar, ib_xicon, ib_yicon, ib_wicon, ib_hicon,
      ib_xtext, ib_ytext, ib_wtext, ib_htext;
} ICONBLK;

typedef struct
{
  int *bi_pdata;
  int bi_wb, bi_hl, bi_x, bi_y, bi_color;
} BITBLK;

struct __parmblk;
typedef struct
{
  int cdecl (*ub_code)( struct __parmblk *pb );
  long ub_parm;
} USERBLK;

typedef struct
{
  unsigned character    :8;
  signed   framesize    :8;
  unsigned framecol     :4;
  unsigned textcol      :4;
  unsigned textmode     :1;
  unsigned fillpattern  :3;
  unsigned interiorcol  :4;
} bfobspec;

struct cicon_blk;
typedef union obspecptr
{
  long index;
  union obspecptr *indirect;
  bfobspec obspec;
  TEDINFO *tedinfo;
  ICONBLK *iconblk;
  struct cicon_blk *ciconblk;
  BITBLK *bitblk;
  USERBLK *userblk;
  char *free_string;
} OBSPEC;

typedef struct
{
  int ob_next, ob_head, ob_tail;
  unsigned int ob_type, ob_flags, ob_state;
  OBSPEC ob_spec;
  int ob_x, ob_y, ob_width, ob_height;
} OBJECT;

typedef struct __parmblk
{
  OBJECT *pb_tree;
  int pb_obj, pb_prevstate, pb_currstate;
  int pb_x, pb_y, pb_w, pb_h, pb_xc, pb_yc, pb_wc, pb_hc;
  long pb_parm;
} PARMBLK;

typedef struct
{
  int mf_xhot, mf_yhot, mf_nplanes, mf_fg, mf_bg, mf_mask[16], mf_data[16];
} MFORM;

typedef struct
{
  unsigned int rsh_vrsn, rsh_object, rsh_tedinfo, rsh_iconblk, rsh_bitblk,
      rsh_frstr, rsh_string, rsh_imdata, rsh_frimg, rsh_trindex, rsh_nobs,
      rsh_ntree, rsh_nted, rsh_nib, rsh_nbb, rsh_nstring, rsh_nimages,
      rsh_rssize;
} RSHDR;

typedef struct
{
  int contrl[15];
  int global[80];
  int intin[128];
  int intout[45];
  int ptsout[128];
  void *addrin[128];
  void *addrout[6];
  int ptsin[128];
} GEMPARBLK;

extern GEMPARBLK _GemParBlk;

int  appl_init( void );
int  appl_read( int id, int len, void *buf );
int  appl_write( int id, int len, void *buf );
int  appl_search( int mode, char *name, int *type, int *id );
int  appl_getinfo( int type, int *out1, int *out2, int *out3, int *out4 );
int  appl_find( const char *name );
int  evnt_multi( int flags, int clicks, int mask, int state,
         int m1flags, int m1x, int m1y, int m1w, int m1h,
         int m2flags, int m2x, int m2y, int m2w, int m2h,
         int *buf, int low, int high, int *mx, int *my, int *button,
         int *shift, int *key, int *times );
int  evnt_keybd( void );
int  evnt_button( int clicks, int mask, int state, int *mx, int *my,
         int *button, int *shift );
int  evnt_mesag( int *buf );
int  evnt_timer( int low, int high );
int  menu_bar( OBJECT *tree, int show );
int  menu_tnormal( OBJECT *tree, int title, int normal );
int  menu_icheck( OBJECT *tree, int item, int check );
int  menu_ienable( OBJECT *tree, int item, int enable );
int  menu_text( OBJECT *tree, int item, const char *text );
int  menu_register( int id, const char *name );
int  objc_draw( OBJECT *tree, int start, int depth, int x, int y, int w,
         int h );
int  form_do( OBJECT *tree, int start );
int  form_dial( int flag, int x1, int y1, int w1, int h1, int x2, int y2,
         int w2, int h2 );
int  form_alert( int button, const char *str );
int  graf_handle( int *char_w, int *char_h, int *box_w, int *box_h );
int  graf_mouse( int num, MFORM *form );
int  wind_create( int kind, int x, int y, int w, int h );
int  wind_open( int handle, int x, int y, int w, int h );
int  wind_close( int handle );
int  wind_delete( int handle );
int  wind_get( int handle, int field, ... );
int  wind_set( int handle, int field, ... );
int  wind_find( int x, int y );
int  wind_update( int flag );
int  wind_calc( int type, int kind, int inx, int iny, int inw, int inh,
         int *outx, int *outy, int *outw, int *outh );
int  wind_new( void );
int  shel_write( int doex, int gr, int cr, char *cmd, char *tail );

int  objc_offset( OBJECT *tree, int obj, int *x, int *y );
int  objc_change( OBJECT *tree, int obj, int zero, int x, int y, int w,
         int h, int state, int redraw );
int  graf_mkstate( int *mx, int *my, int *button, int *shift );
int  graf_rubberbox( int x, int y, int minw, int minh, int *w, int *h );
int  graf_dragbox( int w, int h, int x, int y, int bx, int by, int bw,
         int bh, int *endx, int *endy );
int  graf_growbox( int x1, int y1, int w1, int h1, int x2, int y2, int w2,
         int h2 );
int  fsel_input( char *path, char *file, int *button );
int  fsel_exinput( char *path, char *file, int *button, char *label );
int  rsrc_load( const char *name );
int  rsrc_free( void );
int  rsrc_gaddr( int type, int index, void *addr );
int  appl_exit( void );
int  evnt_dclick( int new, int getset );
int  objc_add( OBJECT *tree, int parent, int child );
int  objc_delete( OBJECT *tree, int obj );
int  objc_find( OBJECT *tree, int start, int depth, int mx, int my );
int  objc_order( OBJECT *tree, int obj, int newpos );
int  objc_edit( OBJECT *tree, int obj, int key, int *idx, int kind );
int  form_error( int num );
int  form_center( OBJECT *tree, int *x, int *y, int *w, int *h );
int  form_keybd( OBJECT *tree, int obj, int next, int key, int *newobj,
         int *newkey );
int  form_button( OBJECT *tree, int obj, int clicks, int *newobj );
int  graf_watchbox( OBJECT *tree, int obj, int in, int out );
int  graf_slidebox( OBJECT *tree, int parent, int obj, int vert );
int  scrp_read( char *path );
int  scrp_write( char *path );
int  shel_read( char *cmd, char *tail );
int  shel_get( char *buf, int len );
int  shel_put( char *buf, int len );
int  shel_find( char *path );
int  shel_envrn( char **value, char *name );

#endif
