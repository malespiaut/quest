#include <gtk/gtk.h>


gboolean
pm_delete                              (void);

void
pm_done                                (void);

void
pm_activate                            (void);

void
pm_deactivate                          (void);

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

void
ee_ok_clicked                          (GtkButton       *button,
                                        gpointer         user_data);

void
ee_cancel_clicked                      (GtkButton       *button,
                                        gpointer         user_data);

gboolean
ep_delete                              (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data);

void
ep_tree_select                         (GtkTree         *tree,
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

gboolean
ge_delete_event                        (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data);

void
ge_select                              (GtkTree         *tree,
                                        gpointer         user_data);

void
ge_name                                (GtkEditable     *editable,
                                        gpointer         user_data);

void
ge_hidden                              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
ge_smart_select                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
ge_done                                (GtkButton       *button,
                                        gpointer         user_data);

void
ge_add_to                              (GtkButton       *button,
                                        gpointer         user_data);

void
ge_create                              (GtkButton       *button,
                                        gpointer         user_data);

void
ge_delete                              (GtkButton       *button,
                                        gpointer         user_data);

void
ge_current                             (GtkButton       *button,
                                        gpointer         user_data);
