#include <gtk/gtk.h>


gboolean
ep_delete                              (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data);

void
ep_entry_activate                      (GtkEditable     *editable,
                                        gpointer         user_data);

void
ep_ok_clicked                          (GtkButton       *button,
                                        gpointer         user_data);

void
ep_cancel_clicked                      (GtkButton       *button,
                                        gpointer         user_data);

void
ep_tree_select                         (GtkTree         *tree,
                                        gpointer         user_data);
