#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>

#include "glade_callbacks.h"
#include "glade_interface.h"
#include "glade_support.h"


gboolean
pm_delete                              (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

  return FALSE;
}


void
pm_done                                (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
pm_activate                            (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
pm_deactivate                          (GtkButton       *button,
                                        gpointer         user_data)
{

}


gboolean
ee_delete_win                          (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

  return FALSE;
}


void
ee_keys_select                         (GtkCList        *clist,
                                        gint             row,
                                        gint             column,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

}


void
ee_e_activate                          (GtkEditable     *editable,
                                        gpointer         user_data)
{

}


void
ee_add                                 (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
ee_update                              (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
ee_delete                              (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
ee_clear                               (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
ee_ok_clicked                          (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
ee_cancel_clicked                      (GtkButton       *button,
                                        gpointer         user_data)
{

}


gboolean
ep_delete                              (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

  return FALSE;
}


void
ep_tree_select                         (GtkTree         *tree,
                                        gpointer         user_data)
{

}


void
ep_entry_activate                      (GtkEditable     *editable,
                                        gpointer         user_data)
{

}


void
ep_ok_clicked                          (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
ep_cancel_clicked                      (GtkButton       *button,
                                        gpointer         user_data)
{

}


gboolean
ge_delete_event                        (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

  return FALSE;
}


void
ge_select                              (GtkTree         *tree,
                                        gpointer         user_data)
{

}


void
ge_name                                (GtkEditable     *editable,
                                        gpointer         user_data)
{

}


void
ge_hidden                              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
ge_smart_select                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
ge_done                                (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
ge_add_to                              (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
ge_create                              (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
ge_delete                              (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
ge_current                             (GtkButton       *button,
                                        gpointer         user_data)
{

}


gboolean
cm_delete                              (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

  return FALSE;
}


void
cm_done_clicked                        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
cm_load_clicked                        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
cm_unload_clicked                      (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
cm_configure_clicked                   (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
cm_cvar_clicked                        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
cm_list_select                         (GtkCList        *clist,
                                        gint             row,
                                        gint             column,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

}


gboolean
cm_cv_delete                           (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

  return FALSE;
}


void
cv_select_row                          (GtkCList        *clist,
                                        gint             row,
                                        gint             column,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

}


void
cv_value_changed                       (GtkEditable     *editable,
                                        gpointer         user_data)
{

}


void
cv_done_clicked                        (GtkButton       *button,
                                        gpointer         user_data)
{

}


gboolean
cv_delete                              (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

  return FALSE;
}

