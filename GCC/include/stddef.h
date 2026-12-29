/* stddef.h */
#ifndef __STDDEF__
#define __STDDEF__

#ifndef NULL
  #define NULL ((void *)0L)
#endif
#define offsetof( type, member ) __builtin_offsetof( type, member )

#endif
