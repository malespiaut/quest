#ifndef SYSTEM_H
#define SYSTEM_H


/*
TODO:
get all these values from an autoconf script? optional?
have HAVE_STRICMP, HAVE_STRLWR, etc.? (with suitable defaults for e.g.
TARGET_UNIX, TARGET_MINGW32?)
*/
#define TARGET_UNIX 1


#ifndef MAX_PATH
#define MAX_PATH 256
#endif

#define ARG_UNUSED(x) x __attribute__ ((unused))

#ifdef TARGET_UNIX

#define stricmp(a, b) strcasecmp((a), (b))
#define strnicmp(a, b, c) strncasecmp((a), (b), (c))

char *strlwr(char *string);

#endif  /* UNIX */


#ifdef TARGET_MINGW32
char *strlwr(char *string);
double rint(double d);
#endif

#endif

