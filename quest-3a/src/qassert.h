#ifndef QASSERT_H
#define QASSERT_H


#define DEBUG_ASSERT

#ifdef DEBUG_ASSERT

#define QASSERT(x)                                         \
   do { if (!(x))                                          \
   {                                                       \
      fprintf(stderr,"-- %s: Assert: '%s' (%s, line %i)",  \
         __FUNCTION__,#x,__FILE__,__LINE__);               \
      fflush(stderr);                                      \
      (*(int *)-1)=0;                                      \
      S_Abort(__FUNCTION__,"Assert: '%s' (%s, line %i)",   \
         #x,__FILE__,__LINE__);                            \
   } } while (0)

#else

#define QASSERT(x)

#endif


#endif

