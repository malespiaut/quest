#include <ctype.h>

char *strlwr(char *string);
char *strlwr(char *string)
{
   char *s;

   if (string)
   {
      for (s = string; *s; ++s)
         *s = tolower(*s);
   }
   return string;
}


#ifdef TARGET_MINGW32
#include <stdarg.h>
#include <stdio.h>

int vsnprintf(char *buf,int num,const char *form,va_list args)
{
   return vsprintf(buf,form,args);
}

int snprintf(char *buf,int num,const char *form, ...)
{
   va_list args;
   int i;

   va_start(args,form);
   i=vsprintf(buf,form,args);
   va_end(args);
   return i;
}

double rint(double d)
{
   return floor(d+0.5);
}
#endif

