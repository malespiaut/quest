#ifndef FE__ERROR_H
#define FE__ERROR_H


void FE_Abort(const char *type,const char *format, ...) __attribute__ ((noreturn,format(printf,2,3)));

void FE_Error(const char *str);


#ifdef OLD_STUFF
void S_Error(const char *proc, const char *format, ...) __attribute__ ((format(printf,2,3)));

/* Like S_Error, but will terminate the program after attempting to
save the current map to 'q_backup.map'.
*/
void S_Abort(const char *proc,const char *format, ...) __attribute__ ((noreturn,format(printf,2,3)));
#else
void S_Error(void);
void S_Abort(void);
#endif

#endif

