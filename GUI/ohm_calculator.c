#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "../Core/electronics.h"
#include "ohm_calculator.h"
#include <string.h>
#include "../Database/database.h"

static GtkWidget *entry[3], *result;   /* 0=V, 1=I, 2=R */

/* 回傳 0=空白, 1=正確, -1=格式錯誤 */
static int read_value(GtkWidget *e, double *out)
{
    const char *text = gtk_editable_get_text(GTK_EDITABLE(e));
    char *end;
    if (*text == '\0') return 0;
    *out = strtod(text, &end);
    return (end != text && *end == '\0' && isfinite(*out) && *out >= 0) ? 1 : -1;
}

static void on_calculate(GtkButton *button, gpointer data)
{
    double v[3], ans;
    int state[3], filled = 0;
    char msg[200] = "請剛好填兩個欄位";

    for (int i = 0; i < 3; i++) {
        state[i] = read_value(entry[i], &v[i]);
        if (state[i] < 0) {
            gtk_label_set_text(GTK_LABEL(result), "請輸入 0 以上的數字");
            return;
        }
        filled += state[i];
    }

    if (filled == 2) {
        if (!state[0])
            snprintf(msg, sizeof msg, "V = I × R\nV = %g × %g\nV = %g V",
                     v[1], v[2], calc_voltage(v[1], v[2]));
        else if (!state[1]) {
            if (calc_current(v[0], v[2], &ans))
                snprintf(msg, sizeof msg, "I = V / R\nI = %g / %g\nI = %g A",
                         v[0], v[2], ans);
            else
                snprintf(msg, sizeof msg, "電阻不能是 0");
        } else {
            if (calc_resistance(v[0], v[1], &ans))
                snprintf(msg, sizeof msg, "R = V / I\nR = %g / %g\nR = %g Ω",
                         v[0], v[1], ans);
            else
                snprintf(msg, sizeof msg, "電流不能是 0");
        }
    }
    gtk_label_set_text(GTK_LABEL(result), msg);
    if (strchr(msg, '=')) {
        char input[200];
        snprintf(input, sizeof input, "V=%s I=%s R=%s",
            gtk_editable_get_text(GTK_EDITABLE(entry[0])),
            gtk_editable_get_text(GTK_EDITABLE(entry[1])),
            gtk_editable_get_text(GTK_EDITABLE(entry[2])));
        db_insert_history("歐姆定律", input, msg);
    }
}

GtkWidget *create_ohm_page(void)
{
    const char *names[3] = {"電壓 V (V)", "電流 I (A)", "電阻 R (Ω)"};
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);

    for (int i = 0; i < 3; i++) {
        entry[i] = gtk_entry_new();
        gtk_grid_attach(GTK_GRID(grid), gtk_label_new(names[i]), 0, i, 1, 1);
        gtk_grid_attach(GTK_GRID(grid), entry[i], 1, i, 1, 1);
    }

    GtkWidget *button = gtk_button_new_with_label("計算");
    g_signal_connect(button, "clicked", G_CALLBACK(on_calculate), NULL);
    gtk_grid_attach(GTK_GRID(grid), button, 0, 3, 2, 1);

    result = gtk_label_new("填兩個欄位，留一個空白");
    gtk_grid_attach(GTK_GRID(grid), result, 0, 4, 2, 1);
    return grid;
}