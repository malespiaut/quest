#ifndef S_POPUP_H
#define S_POPUP_H

void S_Popup_Init(void);
void S_Popup_AddStr(const char *format, ...) __attribute__ ((format(printf,1,2)));
/* Returns number of the selected string, or -1 */
int S_Popup_Display(void);
void S_Popup_Free(void);

#endif

