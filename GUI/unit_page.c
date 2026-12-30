#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "../Core/unit_converter.h"
#include "../Database/database.h"
#include "pages.h"

static GtkWidget *entry, *drop, *result;
static const char *names[] = {"V", "mV", "kV", "A", "mA", "μA",
    "Ω", "kΩ", "MΩ", "F", "μF", "nF", "pF", NULL};
static const int group[] = {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 3};
static const Prefix prefix[] = {
    PREFIX_NONE, PREFIX_MILLI, PREFIX_KILO,
    PREFIX_NONE, PREFIX_MILLI, PREFIX_MICRO,
    PREFIX_NONE, PREFIX_KILO, PREFIX_MEGA,
    PREFIX_NONE, PREFIX_MICRO, PREFIX_NANO, PREFIX_PICO};

static void on_convert(GtkButton *button, gpointer data)
{
    const char *text = gtk_editable_get_text(GTK_EDITABLE(entry));
    char *end, msg[512] = "", input[100];
    double value = strtod(text, &end);
    int from = gtk_drop_down_get_selected(GTK_DROP_DOWN(drop));
    size_t len = 0;

    if (end == text || *end != '\0' || !isfinite(value) || value < 0) {
        gtk_label_set_text(GTK_LABEL(result), "請輸入 0 以上的數字");
        return;
    }
    for (int i = 0; names[i] != NULL; i++) {
        if (group[i] != group[from] || i == from) continue;
        len += snprintf(msg + len, sizeof msg - len, "%g %s = %g %s\n",
            value, names[from],
            convert_unit(value, prefix[from], prefix[i]), names[i]);
    }
    gtk_label_set_text(GTK_LABEL(result), msg);
    snprintf(input, sizeof input, "%g %s", value, names[from]);
    db_insert_history("單位換算", input, msg);
}

GtkWidget *create_unit_page(void)
{
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_halign(box, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(box, GTK_ALIGN_CENTER);

    entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "輸入數值");
    drop = gtk_drop_down_new_from_strings(names);
    GtkWidget *button = gtk_button_new_with_label("換算");
    g_signal_connect(button, "clicked", G_CALLBACK(on_convert), NULL);
    result = gtk_label_new("");

    gtk_box_append(GTK_BOX(box), entry);
    gtk_box_append(GTK_BOX(box), drop);
    gtk_box_append(GTK_BOX(box), button);
    gtk_box_append(GTK_BOX(box), result);
    return box;
}