#include <stdio.h>
#include <stdlib.h>
#include "../Database/database.h"
#include "pages.h"

static GtkWidget *list, *status;

static void refresh(void)
{
    HistoryRecord *r = NULL;
    size_t count = 0, len = 0;
    char text[16384] = "目前沒有紀錄";

    if (db_get_history(&r, &count) < 0) {
        gtk_label_set_text(GTK_LABEL(list), "讀取紀錄失敗");
        return;
    }
    for (size_t i = 0; i < count && i < 20; i++)
        len += snprintf(text + len, sizeof text - len,
            "%s  %s\n輸入：%s\n%s\n\n", r[i].created_at,
            r[i].calc_type, r[i].input_desc, r[i].result_desc);
    free(r);
    gtk_label_set_text(GTK_LABEL(list), text);
}

static void on_export(GtkButton *button, gpointer data)
{
    gtk_label_set_text(GTK_LABEL(status),
        db_export_csv("Data/history.csv") == 0 ?
        "已匯出到 Data/history.csv" : "匯出失敗");
}

static void on_clear(GtkButton *button, gpointer data)
{
    gtk_label_set_text(GTK_LABEL(status),
        db_clear_history() == 0 ? "紀錄已清除" : "清除失敗");
    refresh();
}

GtkWidget *create_history_page(void)
{
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    GtkWidget *export_btn = gtk_button_new_with_label("匯出 CSV");
    GtkWidget *clear_btn = gtk_button_new_with_label("清除紀錄");
    status = gtk_label_new("");
    list = gtk_label_new("");
    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), list);
    gtk_widget_set_vexpand(scroll, TRUE);

    g_signal_connect(export_btn, "clicked", G_CALLBACK(on_export), NULL);
    g_signal_connect(clear_btn, "clicked", G_CALLBACK(on_clear), NULL);
    g_signal_connect(box, "map", G_CALLBACK(refresh), NULL);

    gtk_box_append(GTK_BOX(box), export_btn);
    gtk_box_append(GTK_BOX(box), clear_btn);
    gtk_box_append(GTK_BOX(box), status);
    gtk_box_append(GTK_BOX(box), scroll);
    return box;
}