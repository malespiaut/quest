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

