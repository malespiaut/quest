#ifndef FE__SYS_H
#define FE__SYS_H

int Sys_Exists(const char *fname);

double Sys_Time(void);


FILE *Sys_OpenFile(const char *name,const char *mode);

#endif

