#ifndef S_ERROR_H
#define S_ERROR_H


void S_Error(const char *proc, const char *format, ...) __attribute__ ((format(printf,2,3)));

/* Like S_Error, but will terminate the program after attempting to
save the current map to 'q_backup.map'.
*/
void S_Abort(const char *proc,const char *format, ...) __attribute__ ((noreturn,format(printf,2,3)));

#endif

