/* BUILD.TTP - builds NeoDesk with Pure C 1.0, without the PC.PRG shell.

   Usage: BUILD [Pure C folder]          default: \PURE_C\ on this drive
   Start it from the PUREC10 folder. It runs the lines of BUILD.LST:
     program arguments             % is replaced by the Pure C folder
     @CD folder                    for the lines that follow
     @LINK stack output files...   run PLINK
     @COPY from to
   What the programs print goes to BUILD.LOG. */

#include <tos.h>
#include <string.h>
#include <stdlib.h>

#define MAXTAIL 124

char lst[16384], line[1024], pc[80], home[128], file[160], buf[4096];
int logh, con, errors;

void print( char *s )
{
  Fwrite( con, strlen(s), s );
  Fwrite( logh, strlen(s), s );
}

void print2( char *s, char *s2 )
{
  print( s );
  print( s2 );
  print( "\r\n" );
}

int fail( char *s, char *s2 )
{
  print2( s, s2 );
  errors++;
  return -1;
}

void run( char *prog, char *args )
{
  COMMAND tail;
  char num[10];
  long ret;

  if( strlen(args) > MAXTAIL )
  {
    fail( "*** Command too long. Use a shorter Pure C path: ", args );
    return;
  }
  tail.length = (unsigned char)strlen(args);
  strcpy( tail.command_tail, args );
  Fforce( 1, logh );
  ret = Pexec( 0, prog, &tail, 0L );
  Fforce( 1, con );
  if( ret )
  {
    ltoa( ret, num, 10 );
    print2( "*** Failed: ", args );
    fail( "    code ", num );
  }
}

void link( char *stack, char *out, char *files )
{
  char *p, args[MAXTAIL+40];
  int h;

  if( (h=(int)Fcreate( "O\\LINK.TXT", 0 )) < 0 )
  {
    fail( "*** Can't create ", "O\\LINK.TXT" );
    return;
  }
  for( p=strtok(files," "); p; p=strtok(0L," ") )
  {
    Fwrite( h, strlen(p), p );
    Fwrite( h, 2L, "\r\n" );
  }
  Fclose( h );
  strcpy( args, "-S=" );
  strcat( args, stack );
  strcat( args, " -O=" );
  strcat( args, out );
  strcat( args, " -C=O\\LINK.TXT" );
  strcpy( file, pc );
  strcat( file, "PLINK.TTP" );
  run( file, args );
}

void copy( char *from, char *to )
{
  int in, out;
  long l;

  if( (in=(int)Fopen( from, 0 )) < 0 )
  {
    fail( "*** Can't open ", from );
    return;
  }
  if( (out=(int)Fcreate( to, 0 )) < 0 ) fail( "*** Can't create ", to );
  else
  {
    while( (l=Fread( in, sizeof(buf), buf )) > 0 )
      if( Fwrite( out, l, buf ) != l )
      {
        fail( "*** Can't write ", to );
        break;
      }
    Fclose( out );
  }
  Fclose( in );
}

/* one line of BUILD.LST, with % replaced */
void do_line( char *src )
{
  char *d=line, *p, *p2;
  char *last=line+sizeof(line)-1;

  while( *src && d<last )
    if( *src=='%' && d+strlen(pc)<last )
    {
      strcpy( d, pc );
      d += strlen(pc);
      src++;
    }
    else *d++ = *src++;
  *d = 0;
  if( (p=strchr( line, ' ' )) == 0 ) return;
  *p++ = 0;
  if( !strcmp( line, "@CD" ) )
  {
    Dsetpath( home );
    if( Dsetpath( p ) < 0 ) fail( "*** No folder ", p );
  }
  else if( !strcmp( line, "@COPY" ) )
  {
    p2 = strchr( p, ' ' );
    *p2++ = 0;
    print2( "copy  ", p2 );
    copy( p, p2 );
  }
  else if( !strcmp( line, "@LINK" ) )
  {
    p2 = strchr( p, ' ' );
    *p2++ = 0;
    src = strchr( p2, ' ' );
    *src++ = 0;
    print2( "link  ", p2 );
    link( p, p2, src );
  }
  else
  {
    print2( strstr(line,"COMPRES") ? "pack  " : "make  ",
        strrchr(p,' ') ? strrchr(p,' ')+1 : p );
    run( line, p );
  }
}

int try_pc( char *path )
{
  int h;

  strcpy( pc, path );
  if( pc[0] && pc[strlen(pc)-1]!='\\' ) strcat( pc, "\\" );
  strcpy( file, pc );
  strcat( file, "PCC.TTP" );
  if( (h=(int)Fopen( file, 0 )) < 0 ) return 0;
  Fclose( h );
  return 1;
}

int main( int argc, char *argv[] )
{
  int h;
  long l;
  char *p, *next;
  static char dflt[]="C:\\PURE_C\\";

  con = Fdup( 1 );
  Dcreate( "O" );
  logh = (int)Fcreate( "BUILD.LOG", 0 );
  dflt[0] = Dgetdrv()+'A';
  Dgetpath( home, 0 );
  strcat( home, "\\" );
  if( argc>1 ? !try_pc( argv[1] ) : !try_pc( dflt ) )
      fail( "*** No PCC.TTP in the Pure C folder: ", pc );
  else if( (h=(int)Fopen( "BUILD.LST", 0 )) < 0 )
      fail( "*** Start this from the PUREC10 folder: no ", "BUILD.LST" );
  else
  {
    l = Fread( h, sizeof(lst)-1, lst );
    Fclose( h );
    lst[l>0?l:0] = 0;
    for( p=lst; *p && !errors; p=next )
    {
      for( next=p; *next && *next!='\r' && *next!='\n'; next++ );
      while( *next=='\r' || *next=='\n' ) *next++ = 0;
      if( *p && *p!=';' ) do_line( p );
    }
    Dsetpath( home );
  }
  if( errors ) print2( "\r\nStopped. Look at the end of ", "BUILD.LOG" );
  else print2( "\r\nFinished without errors.", "" );
  Fclose( logh );
  if( argc<2 )
  {
    Cconws( "Press a key" );
    Crawcin();
  }
  return errors;
}
