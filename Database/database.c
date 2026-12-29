#include <stdio.h>
#include <sqlite3.h>
#include "database.h"

static sqlite3 *db;

int db_init(const char *path)
{
    if (sqlite3_open(path, &db) != SQLITE_OK) return 0;
    return sqlite3_exec(db,
        "CREATE TABLE IF NOT EXISTS history (id INTEGER PRIMARY KEY,"
        "type TEXT, input TEXT, result TEXT,"
        "created_at TEXT DEFAULT (datetime('now','localtime')));",
        NULL, NULL, NULL) == SQLITE_OK;
}

int db_add_history(const char *type, const char *input, const char *result)
{
    sqlite3_stmt *s;
    if (sqlite3_prepare_v2(db,
        "INSERT INTO history (type, input, result) VALUES (?, ?, ?);",
        -1, &s, NULL) != SQLITE_OK) return 0;
    sqlite3_bind_text(s, 1, type, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(s, 2, input, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(s, 3, result, -1, SQLITE_TRANSIENT);
    int ok = sqlite3_step(s) == SQLITE_DONE;
    sqlite3_finalize(s);
    return ok;
}

void db_get_history(char *out, size_t size)
{
    sqlite3_stmt *s;
    size_t len = 0;
    snprintf(out, size, "目前沒有紀錄");
    if (sqlite3_prepare_v2(db,
        "SELECT created_at, type, input, result FROM history "
        "ORDER BY id DESC LIMIT 20;", -1, &s, NULL) != SQLITE_OK) return;
    while (len < size && sqlite3_step(s) == SQLITE_ROW)
        len += snprintf(out + len, size - len, "%s  %s\n輸入：%s\n%s\n\n",
            sqlite3_column_text(s, 0), sqlite3_column_text(s, 1),
            sqlite3_column_text(s, 2), sqlite3_column_text(s, 3));
    sqlite3_finalize(s);
}

int db_export_csv(const char *csv_path)
{
    sqlite3_stmt *s;
    if (sqlite3_prepare_v2(db,
        "SELECT created_at, type, input, result FROM history ORDER BY id;",
        -1, &s, NULL) != SQLITE_OK) return 0;
    FILE *fp = fopen(csv_path, "w");
    if (fp == NULL) { sqlite3_finalize(s); return 0; }
    fputs("\xEF\xBB\xBF時間,類型,輸入,結果\n", fp);
    while (sqlite3_step(s) == SQLITE_ROW)
        for (int i = 0; i < 4; i++)
            fprintf(fp, "\"%s\"%c", sqlite3_column_text(s, i),
                    i == 3 ? '\n' : ',');
    fclose(fp);
    sqlite3_finalize(s);
    return 1;
}

void db_close(void)
{
    sqlite3_close(db);
}