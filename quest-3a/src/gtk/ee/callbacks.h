#include <gtk/gtk.h>


void
ee_ok_clicked                          (GtkButton       *button,
                                        gpointer         user_data);

void
ee_cancel_clicked                      (GtkButton       *button,
                                        gpointer         user_data);

void
ee_add                                 (GtkButton       *button,
                                        gpointer         user_data);

void
ee_update                              (GtkButton       *button,
                                        gpointer         user_data);

void
ee_delete                              (GtkButton       *button,
                                        gpointer         user_data);

void
ee_clear                               (GtkButton       *button,
                                        gpointer         user_data);

gboolean
ee_delete_win                          (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data);

void
ee_keys_select                         (GtkCList        *clist,
                                        gint             row,
                                        gint             column,
                                        GdkEvent        *event,
                                        gpointer         user_data);


void
ee_e_activate                          (GtkEditable     *editable,
                                        gpointer         user_data);
