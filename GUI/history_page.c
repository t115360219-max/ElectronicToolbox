#include "../Database/database.h"
#include "pages.h"

static GtkWidget *list, *status;

static void refresh(void)
{
    char text[8192];
    db_get_history(text, sizeof text);
    gtk_label_set_text(GTK_LABEL(list), text);
}

static void on_export(GtkButton *button, gpointer data)
{
    gtk_label_set_text(GTK_LABEL(status),
        db_export_csv("Data/history.csv") ?
        "已匯出到 Data/history.csv" : "匯出失敗");
}

GtkWidget *create_history_page(void)
{
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    GtkWidget *button = gtk_button_new_with_label("匯出 CSV");
    status = gtk_label_new("");
    list = gtk_label_new("");
    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), list);
    gtk_widget_set_vexpand(scroll, TRUE);

    g_signal_connect(button, "clicked", G_CALLBACK(on_export), NULL);
    g_signal_connect(box, "map", G_CALLBACK(refresh), NULL);

    gtk_box_append(GTK_BOX(box), button);
    gtk_box_append(GTK_BOX(box), status);
    gtk_box_append(GTK_BOX(box), scroll);
    return box;
}