#include "GUI/ohm_calculator.h"
#include "GUI/resistor_calculator.h"
#include "GUI/pages.h"
#include "Database/database.h"

static void activate(GtkApplication *app, gpointer data)
{
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Electronic Toolbox");
    gtk_window_set_default_size(GTK_WINDOW(window), 700, 550);

    GtkWidget *stack = gtk_stack_new();
    gtk_widget_set_vexpand(stack, TRUE);
    gtk_stack_add_titled(GTK_STACK(stack), create_ohm_page(), "ohm", "歐姆定律");
    gtk_stack_add_titled(GTK_STACK(stack), create_resistor_page(), "color", "色碼電阻");
    gtk_stack_add_titled(GTK_STACK(stack), create_unit_page(), "unit", "單位換算");
    gtk_stack_add_titled(GTK_STACK(stack), create_history_page(), "history", "計算歷史");

    GtkWidget *switcher = gtk_stack_switcher_new();
    gtk_stack_switcher_set_stack(GTK_STACK_SWITCHER(switcher), GTK_STACK(stack));
    gtk_widget_set_halign(switcher, GTK_ALIGN_CENTER);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_box_append(GTK_BOX(box), switcher);
    gtk_box_append(GTK_BOX(box), stack);
    gtk_widget_set_margin_top(box, 12);
    gtk_window_set_child(GTK_WINDOW(window), box);
    gtk_window_set_child(GTK_WINDOW(window), box);
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[])
{
    if (db_init("Data/history.db") != 0) return 1;
    GtkApplication *app = gtk_application_new(
        "com.example.toolbox", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    db_close();
    return status;
}