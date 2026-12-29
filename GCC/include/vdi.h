/* vdi.h - the VDI calls that NeoDesk uses. The code is in lib/vdi.c. */

#ifndef __VDI__
#define __VDI__

#define SOLID           1       /* vsl_type */
#define MD_REPLACE      1       /* vswr_mode */
#define MD_TRANS        2
#define MD_XOR          3
#define MD_ERASE        4
#define S_AND_D         1       /* vro_cpyfm */
#define S_ONLY          3
#define S_XOR_D         6
#define S_OR_D          7

typedef struct
{
  void *fd_addr;
  int fd_w, fd_h, fd_wdwidth, fd_stand, fd_nplanes, fd_r1, fd_r2, fd_r3;
} MFDB;

/* VDIPARBLK, vst_arbpt, vst_charmap and vqt_advance are in PC10.H */

void v_opnwk( int *work_in, int *handle, int *work_out );
void v_clswk( int handle );
void v_opnvwk( int *work_in, int *handle, int *work_out );
void v_clsvwk( int handle );
void vq_extnd( int handle, int flag, int *work_out );
int  vst_load_fonts( int handle, int select );
void vst_unload_fonts( int handle, int select );
void vs_clip( int handle, int flag, int *xy );
int  vswr_mode( int handle, int mode );

void v_pline( int handle, int count, int *xy );
void vr_recfl( int handle, int *xy );
void v_bar( int handle, int *xy );
void v_hardcopy( int handle );
int  vq_chcells( int handle, int *rows, int *columns );
void v_gtext( int handle, int x, int y, char *str );
void v_ftext16( int handle, int x, int y, int *str, int len );
void v_ftext16_mono( int handle, int x, int y, int *str, int len, int offset );

int  vsl_type( int handle, int type );
void vsl_udsty( int handle, int pattern );
int  vsl_width( int handle, int width );
int  vsl_color( int handle, int color );
void vsl_ends( int handle, int start, int end );
void vsf_udpat( int handle, int *pattern, int planes );
int  vsf_interior( int handle, int style );
int  vsf_style( int handle, int style );
int  vsf_color( int handle, int color );

int  vst_point( int handle, int point, int *char_w, int *char_h,
         int *cell_w, int *cell_h );
int  vst_font( int handle, int id );
int  vst_color( int handle, int color );
int  vst_effects( int handle, int effects );
void vst_alignment( int handle, int hor, int vert, int *hor_out,
         int *vert_out );

void vqt_attributes( int handle, int *attrib );
int  vqt_width( int handle, int ch, int *cell_w, int *left, int *right );
void vqt_extent( int handle, char *str, int *extent );
void vqt_f_extent16( int handle, int *str, int len, int *extent );
int  vqt_name( int handle, int num, char *name );
void vqt_fontinfo( int handle, int *first, int *last, int *distances,
         int *maxwidth, int *effects );
int  vq_gdos( void );

void vs_color( int handle, int index, int *rgb );
int  vq_color( int handle, int index, int flag, int *rgb );

void vro_cpyfm( int handle, int mode, int *xy, MFDB *src, MFDB *dest );
void vrt_cpyfm( int handle, int mode, int *xy, MFDB *src, MFDB *dest,
         int *colors );
void vr_trnfm( int handle, MFDB *src, MFDB *dest );

void vsc_form( int handle, int *form );
void v_show_c( int handle, int reset );
void v_hide_c( int handle );
void vq_mouse( int handle, int *button, int *x, int *y );
void vex_timv( int handle, int (*func)(), int (**old)(), int *msec );
void vex_butv( int handle, int (*func)(), int (**old)() );
void vex_motv( int handle, int (*func)(), int (**old)() );
void vex_curv( int handle, int (*func)(), int (**old)() );

#endif
