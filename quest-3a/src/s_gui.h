#ifndef S_GUI_H
#define S_GUI_H

int S_GUI_Dialog(const char *title,const char *text, ...);

void S_GUI_DialogOK(const char *title,const char *format, ...) __attribute__ ((format(printf,2,3)));
int S_GUI_YesNo(const char *title,const char *format, ...) __attribute__ ((format(printf,2,3)));


int S_GUI_FileDialog(const char *title,const char *button,
                     const char *wildcard,char *name);


int S_GUI_PopEntity(const char *title,char **keys,char **values,int num_keys);

struct cmd_reg_s;
void S_GUI_HelpCmd(struct cmd_reg_s *cmd);


int S_GUI_EntityPicker(char *dst,int type);

struct entity_s;
/* This may modify the entity even if cancel is pressed */
int S_GUI_EditEntity(struct entity_s *e);

void S_GUI_GroupEditor(void);

#endif

