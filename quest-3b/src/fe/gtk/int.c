#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include <gtk/gtk.h>

#undef TRUE
#undef FALSE

#include "quest/defines.h"
#include "quest/types.h"

#include "quest/fe/int.h"

#include "quest/cmds.h"
#include "quest/fe/3d.h"

#include "quest/error.h" /* TODO */


static gint e_delete(ARG_UNUSED(GtkWidget *w),ARG_UNUSED(GdkEvent *e),
                     ARG_UNUSED(gpointer data))
{
   gtk_main_quit();
   return TRUE;
}

static void e_done(ARG_UNUSED(GtkWidget *w),ARG_UNUSED(gpointer data))
{
   gtk_main_quit();
}

int S_I_GetSelection(const char *msg)
{
   GtkWindow *win;
   GtkWidget *w;
   GtkBox *vb;

   win=GTK_WINDOW(gtk_window_new(GTK_WINDOW_DIALOG));
   gtk_window_set_title(win,"Select something");
   gtk_container_set_border_width(GTK_CONTAINER(win),8);
   gtk_signal_connect(GTK_OBJECT(win),"delete_event",GTK_SIGNAL_FUNC(e_delete),NULL);

   vb=GTK_BOX(gtk_vbox_new(FALSE,2));
   gtk_container_add(GTK_CONTAINER(win),GTK_WIDGET(vb));

/*   w=gtk_text_new(NULL,NULL);
   gtk_text_set_word_wrap(GTK_TEXT(w),1);
   gtk_text_insert(GTK_TEXT(w),NULL,NULL,NULL,
      msg,-1);*/
   w=gtk_label_new(msg);
   gtk_box_pack_start(vb,w,1,1,2);
   gtk_widget_show(w);

   w=gtk_button_new_with_label("Done");
   gtk_box_pack_start(vb,w,1,0,2);
   gtk_signal_connect(GTK_OBJECT(w),"clicked",GTK_SIGNAL_FUNC(e_done),NULL);
   gtk_widget_show(w);
   
   gtk_widget_show(GTK_WIDGET(vb));
   gtk_widget_show(GTK_WIDGET(win));

   S_UpdateAllViewports();
//   Cmd_Push(CMD_MOVE|CMD_REENTRANT);
	ASSERT(0); /* TODO */
   gtk_main();
//   Cmd_Pop();

   gtk_widget_destroy(GTK_WIDGET(win));

   return 1;
}

