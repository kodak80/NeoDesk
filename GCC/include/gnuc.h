/* gnuc.h - makes GCC accept NeoDesk's Pure C sources. The Makefile includes
   it ahead of every file (-include gnuc.h).

   NeoDesk is built with -mshort (16-bit int) and -mfastcall, GCC's name for
   the Pure C calling convention: integers in D0-D2, pointers in A0/A1, the
   rest on the stack. The assembler code and NeoDesk accessories rely on it.
   "cdecl" functions take all of their arguments on the stack instead. */

#ifndef __GNUC_COMPAT__
#define __GNUC_COMPAT__

#if !defined(__MSHORT__) || !defined(__FASTCALL__)
  #error NeoDesk needs -mshort -mfastcall
#endif

#define cdecl   __attribute__((cdecl))

/* Pure C gives every structure an even size; GCC would make this one odd */
#define EVEN_SIZE __attribute__((aligned(2)))

#endif
