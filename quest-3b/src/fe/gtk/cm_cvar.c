/* cvar editor for configuration manager */

#include <stdio.h>

#include <gtk/gtk.h>


#include "glade_callbacks.h"
#include "glade_interface.h"
#include "glade_support.h"


#include "quest/qatom.h"
#include "quest/ql_config.h"


static GtkWidget *cv;
static GtkCList *list;

static config_t *cfg;


gboolean cv_delete(GtkWidget *widget,GdkEvent *event,gpointer user_data)
{
	(void)widget,(void)event,(void)user_data;
	gtk_main_quit();
	return TRUE;
}

void cv_select_row(GtkCList *clist,gint row,gint column,GdkEvent *event,gpointer user_data)
{
}

void cv_value_changed(GtkEditable *editable,gpointer user_data)
{
}

void cv_done_clicked(GtkButton *button,gpointer user_data)
{
	(void)button,(void)user_data;
	gtk_main_quit();
}


void cvar_editor(config_t *acfg); /* TODO */
void cvar_editor(config_t *acfg)
{
	char *strs[3];

	cfg=acfg;
	cv=create_cm_cvar();
	list=lookup_widget(cv,"clist1");

/*	if (cfg->active)
	{
	}
	else
	{
		int i;
		cvar_save_t *cv;
		strs[2]=NULL;
		for (i=0,cv=cfg->cvs;i<cfg_>num_cvs;i++,cv++)
		{
			strs[0]=QL_SymbolName(cv->symbol);
			strs[1]=
			gtk_clist_append(list,strs);
		}
	}*/

	gtk_box_set_homogeneous(GTK_BOX(lookup_widget(cv,"dialog_action_area3")),0);
	gtk_widget_show(cv);
	gtk_main();
	gtk_widget_destroy(cv);
}

