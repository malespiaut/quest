#ifndef FE__DIR_H
#define FE__DIR_H


typedef struct
{
   char name[MAX_PATH];
   int type;
} S_filedir_t;

#define FILE_NORMAL 1    /* a normal file */
#define FILE_DIREC  2    /* a directory */


struct S_directory_s *S_Dir_Open(const char *name,int type);
/*
Returns NULL on error.
 name   wildcard w/w/o directory (eg. '*.c' or 'maps/\*.map')
 type   type(s) of files you want to find (eg. FILE_NORMAL|FILE_DIREC)
*/

int S_Dir_Read(struct S_directory_s *d,S_filedir_t *f);
/*
 Returns 0 if no more files.
*/

void S_Dir_Close(struct S_directory_s *d);

#endif

