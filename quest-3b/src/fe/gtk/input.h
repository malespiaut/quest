#ifndef GTK__G_INPUT_H
#define GTK__G_INPUT_H

extern GtkWindow *S_menu_window;

void S_InitMenu(void);
void S_DoneMenu(void);


extern int S_process_key,S_process_mouse;

gint S_in_key(GtkWidget *w,GdkEventKey *e);
gint S_in_mouse(GtkWidget *w,GdkEventButton *e,int *v);

void S_InitInput(void);
void S_DoneInput(void);


int S_Input_ConvKey(int k,int s);
int S_Input_ConvState(int s);

#endif

