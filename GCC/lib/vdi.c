/* vdi.c - the VDI calls that NeoDesk makes. They replace the ones in
   LIB/NEW_GEM.LIB, which GCC cannot link, and work the same way: arrays
   of the caller are handed to the VDI directly where they fit. */

#include "vdi.h"
#include "pc10.h"

VDIPARBLK _VDIParBlk;
#define contrl  _VDIParBlk.contrl
#define intin   _VDIParBlk.intin
#define intout  _VDIParBlk.intout
#define ptsin   _VDIParBlk.ptsin
#define ptsout  _VDIParBlk.ptsout
#define INTIN_MAX (sizeof(intin)/sizeof(int))

static int *pb[5] = { contrl, intin, ptsin, intout, ptsout };
#define PB_INTIN  pb[1]
#define PB_PTSIN  pb[2]
#define PB_INTOUT pb[3]
#define PB_PTSOUT pb[4]

static int vdi_sub( int handle, int op, int points, int ints, int sub )
{
  register long d0 __asm__("d0") = 115;
  register void *d1 __asm__("d1");

  contrl[0] = op;
  contrl[1] = points;
  contrl[3] = ints;
  contrl[5] = sub;
  contrl[6] = handle;
  d1 = pb;
  __asm__ volatile( "trap #2" : "+d"(d0), "+d"(d1) : :
      "d2", "a0", "a1", "a2", "cc", "memory" );
  return intout[0];
}

static int vdi( int handle, int op, int points, int ints )
{
  return vdi_sub( handle, op, points, ints, 0 );
}

#define PTR(n) (*(void **)&contrl[n])

/* one integer in, one out */
static int vdi1( int handle, int op, int val )
{
  intin[0] = val;
  return vdi( handle, op, 0, 1 );
}

static void open_wk( int op, int *work_in, int *handle, int *work_out )
{
  PB_INTIN = work_in;
  PB_INTOUT = work_out;
  PB_PTSOUT = work_out+45;
  vdi( *handle, op, 0, 11 );
  *handle = contrl[6];
  PB_INTIN = intin;
  PB_INTOUT = intout;
  PB_PTSOUT = ptsout;
}

void v_opnwk( int *work_in, int *handle, int *work_out )
{
  open_wk( 1, work_in, handle, work_out );
}

void v_opnvwk( int *work_in, int *handle, int *work_out )
{
  open_wk( 100, work_in, handle, work_out );
}

void v_clswk( int handle )
{
  vdi( handle, 2, 0, 0 );
}

void v_clsvwk( int handle )
{
  vdi( handle, 101, 0, 0 );
}

void vq_extnd( int handle, int flag, int *work_out )
{
  PB_INTOUT = work_out;
  PB_PTSOUT = work_out+45;
  vdi1( handle, 102, flag );
  PB_INTOUT = intout;
  PB_PTSOUT = ptsout;
}

int vst_load_fonts( int handle, int select )
{
  return vdi1( handle, 119, select );
}

void vst_unload_fonts( int handle, int select )
{
  vdi1( handle, 120, select );
}

static void vdi_pts( int handle, int op, int points, int ints, int *xy )
{
  PB_PTSIN = xy;
  vdi( handle, op, points, ints );
  PB_PTSIN = ptsin;
}

void vs_clip( int handle, int flag, int *xy )
{
  intin[0] = flag;
  vdi_pts( handle, 129, 2, 1, xy );
}

int vswr_mode( int handle, int mode )
{
  return vdi1( handle, 32, mode );
}

void v_pline( int handle, int count, int *xy )
{
  vdi_pts( handle, 6, count, 0, xy );
}

void vr_recfl( int handle, int *xy )
{
  vdi_pts( handle, 114, 2, 0, xy );
}

static int str2intin( char *str )
{
  int len;

  for( len=0; len<INTIN_MAX && *str; ) intin[len++] = (unsigned char)*str++;
  return len;
}

void v_gtext( int handle, int x, int y, char *str )
{
  ptsin[0] = x;
  ptsin[1] = y;
  vdi( handle, 8, 1, str2intin(str) );
}

static void ftext( int handle, int op, int x, int y, int *str, int len )
{
  ptsin[0] = x;
  ptsin[1] = y;
  PB_INTIN = str;
  vdi( handle, op, 1, len );
  PB_INTIN = intin;
}

void v_ftext16( int handle, int x, int y, int *str, int len )
{
  ftext( handle, 241, x, y, str, len );
}

void v_ftext16_mono( int handle, int x, int y, int *str, int len, int offset )
{
  ptsin[2] = offset;
  ftext( handle, 233, x, y, str, len );
}

int vsl_type( int handle, int type )
{
  return vdi1( handle, 15, type );
}

void vsl_udsty( int handle, int pattern )
{
  vdi1( handle, 113, pattern );
}

int vsl_width( int handle, int width )
{
  ptsin[0] = width;
  ptsin[1] = 0;
  vdi( handle, 16, 1, 0 );
  return ptsout[0];
}

int vsl_color( int handle, int color )
{
  return vdi1( handle, 17, color );
}

void vsl_ends( int handle, int start, int end )
{
  intin[0] = start;
  intin[1] = end;
  vdi( handle, 108, 0, 2 );
}

int vsf_interior( int handle, int style )
{
  return vdi1( handle, 23, style );
}

int vsf_style( int handle, int style )
{
  return vdi1( handle, 24, style );
}

int vsf_color( int handle, int color )
{
  return vdi1( handle, 25, color );
}

static int point_size( int handle, int op, int point, int *char_w,
    int *char_h, int *cell_w, int *cell_h )
{
  int ret = vdi1( handle, op, point );

  *char_w = ptsout[0];
  *char_h = ptsout[1];
  *cell_w = ptsout[2];
  *cell_h = ptsout[3];
  return ret;
}

int vst_point( int handle, int point, int *char_w, int *char_h, int *cell_w,
    int *cell_h )
{
  return point_size( handle, 107, point, char_w, char_h, cell_w, cell_h );
}

int vst_arbpt( int handle, int point, int *char_w, int *char_h, int *cell_w,
    int *cell_h )
{
  return point_size( handle, 246, point, char_w, char_h, cell_w, cell_h );
}

int vst_font( int handle, int id )
{
  return vdi1( handle, 21, id );
}

int vst_color( int handle, int color )
{
  return vdi1( handle, 22, color );
}

int vst_effects( int handle, int effects )
{
  return vdi1( handle, 106, effects );
}

void vst_alignment( int handle, int hor, int vert, int *hor_out,
    int *vert_out )
{
  intin[0] = hor;
  intin[1] = vert;
  *hor_out = vdi( handle, 39, 0, 2 );
  *vert_out = intout[1];
}

void vst_charmap( int handle, int mode )
{
  vdi1( handle, 236, mode );
}

void vqt_attributes( int handle, int *attrib )
{
  PB_INTOUT = attrib;
  PB_PTSOUT = attrib+6;
  vdi( handle, 38, 0, 0 );
  PB_INTOUT = intout;
  PB_PTSOUT = ptsout;
}

void vqt_extent( int handle, char *str, int *extent )
{
  int len = str2intin(str);

  PB_PTSOUT = extent;
  vdi( handle, 116, 0, len );
  PB_PTSOUT = ptsout;
}

void vqt_f_extent16( int handle, int *str, int len, int *extent )
{
  PB_INTIN = str;
  PB_PTSOUT = extent;
  vdi( handle, 240, 0, len );
  PB_INTIN = intin;
  PB_PTSOUT = ptsout;
}

void vqt_advance( int handle, int ch, int *advx, int *advy, int *remx,
    int *remy )
{
  point_size( handle, 247, ch, advx, advy, remx, remy );
}

int vqt_name( int handle, int num, char *name )
{
  int i, ret;

  ret = vdi1( handle, 130, num );
  for( i=1; i<contrl[4]; i++ ) *name++ = intout[i];
  return ret;
}

void vqt_fontinfo( int handle, int *first, int *last, int *distances,
    int *maxwidth, int *effects )
{
  *first = vdi( handle, 131, 0, 0 );
  *last = intout[1];
  *maxwidth = ptsout[0];
  distances[0] = ptsout[1];
  effects[0] = ptsout[2];
  distances[1] = ptsout[3];
  effects[1] = ptsout[4];
  distances[2] = ptsout[5];
  effects[2] = ptsout[6];
  distances[3] = ptsout[7];
  distances[4] = ptsout[9];
}

int vq_gdos( void )
{
  register long d0 __asm__("d0") = -2;

  __asm__ volatile( "trap #2" : "+d"(d0) : :
      "d1", "d2", "a0", "a1", "a2", "cc", "memory" );
  return (int)d0+2;
}

void vs_color( int handle, int index, int *rgb )
{
  intin[0] = index;
  intin[1] = rgb[0];
  intin[2] = rgb[1];
  intin[3] = rgb[2];
  vdi( handle, 14, 0, 4 );
}

int vq_color( int handle, int index, int flag, int *rgb )
{
  int ret;

  intin[0] = index;
  intin[1] = flag;
  ret = vdi( handle, 26, 0, 2 );
  rgb[0] = intout[1];
  rgb[1] = intout[2];
  rgb[2] = intout[3];
  return ret;
}

void vro_cpyfm( int handle, int mode, int *xy, MFDB *src, MFDB *dest )
{
  intin[0] = mode;
  PTR(7) = src;
  PTR(9) = dest;
  vdi_pts( handle, 109, 4, 1, xy );
}

void vrt_cpyfm( int handle, int mode, int *xy, MFDB *src, MFDB *dest,
    int *colors )
{
  intin[0] = mode;
  intin[1] = colors[0];
  intin[2] = colors[1];
  PTR(7) = src;
  PTR(9) = dest;
  vdi_pts( handle, 121, 4, 3, xy );
}

void vr_trnfm( int handle, MFDB *src, MFDB *dest )
{
  PTR(7) = src;
  PTR(9) = dest;
  vdi( handle, 110, 0, 0 );
}

void vsc_form( int handle, int *form )
{
  PB_INTIN = form;
  vdi( handle, 111, 0, 37 );
  PB_INTIN = intin;
}

void v_show_c( int handle, int reset )
{
  vdi1( handle, 122, reset );
}

void v_hide_c( int handle )
{
  vdi( handle, 123, 0, 0 );
}

void vq_mouse( int handle, int *button, int *x, int *y )
{
  *button = vdi( handle, 124, 0, 0 );
  *x = ptsout[0];
  *y = ptsout[1];
}

static int vex( int handle, int op, int (*func)(), int (**old)() )
{
  int ret;

  PTR(7) = func;
  ret = vdi( handle, op, 0, 0 );
  *old = PTR(9);
  return ret;
}

void vex_timv( int handle, int (*func)(), int (**old)(), int *msec )
{
  *msec = vex( handle, 118, func, old );
}

void vex_butv( int handle, int (*func)(), int (**old)() )
{
  vex( handle, 125, func, old );
}

void vex_motv( int handle, int (*func)(), int (**old)() )
{
  vex( handle, 126, func, old );
}

void vex_curv( int handle, int (*func)(), int (**old)() )
{
  vex( handle, 127, func, old );
}

void v_bar( int handle, int *xy )
{
  PB_PTSIN = xy;
  vdi_sub( handle, 11, 2, 0, 1 );
  PB_PTSIN = ptsin;
}

void v_hardcopy( int handle )
{
  vdi_sub( handle, 5, 0, 0, 17 );
}

int vq_chcells( int handle, int *rows, int *columns )
{
  vdi_sub( handle, 5, 0, 0, 1 );
  *rows = intout[0];
  *columns = intout[1];
  return intout[0];
}

void vsf_udpat( int handle, int *pattern, int planes )
{
  PB_INTIN = pattern;
  vdi( handle, 112, 0, planes*16 );
  PB_INTIN = intin;
}

int vqt_width( int handle, int ch, int *cell_w, int *left, int *right )
{
  int ret = vdi1( handle, 117, ch );

  *cell_w = ptsout[0];
  *left = ptsout[2];
  *right = ptsout[4];
  return ret;
}

void vq_scrninfo( int handle, int *work_out )
{
  PB_INTOUT = work_out;
  intin[0] = 2;
  vdi_sub( handle, 102, 0, 1, 1 );
  PB_INTOUT = intout;
}
