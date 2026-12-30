#include <stdio.h>
#include "../Core/resistor_color.h"
#include "resistor_calculator.h"
#include <string.h>
#include "../Database/database.h"

static GtkWidget *count, *label[5], *drop[5], *result;

static void on_count_changed(GObject *obj, GParamSpec *spec, gpointer data)
{
    gboolean five = gtk_drop_down_get_selected(GTK_DROP_DOWN(count)) == 1;
    gtk_widget_set_visible(label[2], five);
    gtk_widget_set_visible(drop[2], five);
    gtk_label_set_text(GTK_LABEL(result), "請選擇顏色後按計算");
}

static void on_calculate(GtkButton *button, gpointer data)
{
    int colors[5], n = 0;
    int bands = gtk_drop_down_get_selected(GTK_DROP_DOWN(count)) == 1 ? 5 : 4;
    double ohms, tolerance;
    char msg[200] = "這個顏色組合無效";

    for (int i = 0; i < 5; i++) {
        if (i == 2 && bands == 4) continue;
        colors[n++] = gtk_drop_down_get_selected(GTK_DROP_DOWN(drop[i]));
    }

    if (resistor_decode(colors, bands, &ohms, &tolerance)) {
        int digits = 0;
        for (int i = 0; i < bands - 2; i++) digits = digits * 10 + colors[i];
        snprintf(msg, sizeof msg,
                 "有效數字 = %d\n倍率 = %g\nR = %d × %g = %g Ω\n誤差 ±%g%%",
                 digits, ohms / digits, digits, ohms / digits, ohms, tolerance);
    }
    gtk_label_set_text(GTK_LABEL(result), msg);
    if (strchr(msg, '=')) {
        char input[100] = "";
        size_t len = 0;
        for (int i = 0; i < 5; i++) {
            if (i == 2 && bands == 4) continue;
            GtkStringObject *item = gtk_drop_down_get_selected_item(
                GTK_DROP_DOWN(drop[i]));
            len += snprintf(input + len, sizeof input - len, "%s ",
                gtk_string_object_get_string(item));
        }
        db_insert_history("電阻色碼", input, msg);
    }
}

GtkWidget *create_resistor_page(void)
{
    const char *colors[] = {"黑", "棕", "紅", "橙", "黃", "綠",
                            "藍", "紫", "灰", "白", "金", "銀", NULL};
    const char *types[] = {"四環", "五環", NULL};
    const char *names[5] = {"第 1 環", "第 2 環", "第 3 環", "倍率", "誤差"};
    const int start[5] = {1, 0, 0, 2, 10};

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);

    count = gtk_drop_down_new_from_strings(types);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("類型"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), count, 1, 0, 1, 1);

    for (int i = 0; i < 5; i++) {
        label[i] = gtk_label_new(names[i]);
        drop[i] = gtk_drop_down_new_from_strings(colors);
        gtk_drop_down_set_selected(GTK_DROP_DOWN(drop[i]), start[i]);
        gtk_grid_attach(GTK_GRID(grid), label[i], 0, i + 1, 1, 1);
        gtk_grid_attach(GTK_GRID(grid), drop[i], 1, i + 1, 1, 1);
    }

    GtkWidget *button = gtk_button_new_with_label("計算");
    g_signal_connect(button, "clicked", G_CALLBACK(on_calculate), NULL);
    gtk_grid_attach(GTK_GRID(grid), button, 0, 6, 2, 1);

    result = gtk_label_new("");
    gtk_grid_attach(GTK_GRID(grid), result, 0, 7, 2, 1);

    g_signal_connect(count, "notify::selected", G_CALLBACK(on_count_changed), NULL);
    on_count_changed(NULL, NULL, NULL);
    return grid;
}