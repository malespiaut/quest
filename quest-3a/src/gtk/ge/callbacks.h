#include <gtk/gtk.h>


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
ge_delete                              (GtkButton       *button,
                                        gpointer         user_data);

void
ge_create                              (GtkButton       *button,
                                        gpointer         user_data);


void
ge_current                             (GtkButton       *button,
                                        gpointer         user_data);

void
ge_add_to                              (GtkButton       *button,
                                        gpointer         user_data);
