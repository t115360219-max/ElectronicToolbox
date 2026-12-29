#pragma once
#include <stddef.h>

int db_init(const char *path);
int db_add_history(const char *type, const char *input, const char *result);
void db_get_history(char *out, size_t size);
int db_export_csv(const char *csv_path);
void db_close(void);