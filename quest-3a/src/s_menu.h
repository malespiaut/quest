#ifndef S_MENU_H
#define S_MENU_H

struct S_Menu;
struct S_Menu *S_RootMenu;
struct S_Menu *S_Menu_Submenu(struct S_Menu *m,const char *name);
void S_Menu_AddItem(struct S_Menu *m,const char *name,const char *cmd,int sep);

#endif

