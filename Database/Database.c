#include "database.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static sqlite3 *g_db = NULL;
static char g_last_err[512] = {0};

static void set_err(const char *msg) {
    if (!msg) return;
    snprintf(g_last_err, sizeof(g_last_err), "%s", msg);
}

static void write_csv_field(FILE *fp, const char *s) {
    if (!s) s = "";
    int need_quotes = 0;
    for (const char *p = s; *p; ++p) {
        if (*p == ',' || *p == '"' || *p == '\n' || *p == '\r') {
            need_quotes = 1;
            break;
        }
    }
    if (!need_quotes) {
        fputs(s, fp);
        return;
    }
    fputc('"', fp);
    for (const char *p = s; *p; ++p) {
        if (*p == '"') fputc('"', fp);
        fputc(*p, fp);
    }
    fputc('"', fp);
}

int db_init(const char *db_path) {
    if (g_db) {
        db_close();
    }

    int rc = sqlite3_open(db_path, &g_db);
    if (rc != SQLITE_OK) {
        set_err(g_db ? sqlite3_errmsg(g_db) : "無法開啟 SQLite 資料庫");
        if (g_db) {
            sqlite3_close(g_db);
            g_db = NULL;
        }
        return -1;
    }

    const char *sql =
        "CREATE TABLE IF NOT EXISTS history ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  calc_type TEXT NOT NULL,"
        "  input_desc TEXT NOT NULL,"
        "  result_desc TEXT NOT NULL,"
        "  created_at TEXT NOT NULL DEFAULT (datetime('now', 'localtime'))"
        ");";

    char *err_msg = NULL;
    rc = sqlite3_exec(g_db, sql, NULL, NULL, &err_msg);
    if (rc != SQLITE_OK) {
        set_err(err_msg ? err_msg : "建立資料表失敗");
        sqlite3_free(err_msg);
        db_close();
        return -1;
    }

    return 0;
}

void db_close(void) {
    if (g_db) {
        sqlite3_close(g_db);
        g_db = NULL;
    }
}

int db_insert_history(const char *calc_type,
                      const char *input_desc,
                      const char *result_desc) {
    if (!g_db) {
        set_err("資料庫尚未初始化");
        return -1;
    }

    const char *sql =
        "INSERT INTO history (calc_type, input_desc, result_desc) "
        "VALUES (?, ?, ?);";

    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(g_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        set_err(sqlite3_errmsg(g_db));
        return -1;
    }

    sqlite3_bind_text(stmt, 1, calc_type ? calc_type : "", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, input_desc ? input_desc : "", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, result_desc ? result_desc : "", -1, SQLITE_TRANSIENT);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        set_err(sqlite3_errmsg(g_db));
        return -1;
    }
    return 0;
}

int db_get_history(HistoryRecord **out_records, size_t *out_count) {
    if (!g_db || !out_records || !out_count) {
        set_err("參數無效或資料庫未初始化");
        return -1;
    }

    *out_records = NULL;
    *out_count = 0;

    const char *sql =
        "SELECT id, calc_type, input_desc, result_desc, created_at "
        "FROM history ORDER BY id DESC;";

    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(g_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        set_err(sqlite3_errmsg(g_db));
        return -1;
    }

    size_t cap = 16;
    size_t count = 0;
    HistoryRecord *arr = (HistoryRecord *)calloc(cap, sizeof(HistoryRecord));
    if (!arr) {
        sqlite3_finalize(stmt);
        set_err("記憶體配置失敗");
        return -1;
    }

    int rc;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        if (count == cap) {
            cap *= 2;
            HistoryRecord *tmp = (HistoryRecord *)realloc(arr, cap * sizeof(HistoryRecord));
            if (!tmp) {
                free(arr);
                sqlite3_finalize(stmt);
                set_err("記憶體擴充失敗");
                return -1;
            }
            arr = tmp;
        }

        HistoryRecord *r = &arr[count];
        r->id = sqlite3_column_int(stmt, 0);

        const unsigned char *t1 = sqlite3_column_text(stmt, 1);
        const unsigned char *t2 = sqlite3_column_text(stmt, 2);
        const unsigned char *t3 = sqlite3_column_text(stmt, 3);
        const unsigned char *t4 = sqlite3_column_text(stmt, 4);

        snprintf(r->calc_type, sizeof(r->calc_type), "%s", t1 ? (const char *)t1 : "");
        snprintf(r->input_desc, sizeof(r->input_desc), "%s", t2 ? (const char *)t2 : "");
        snprintf(r->result_desc, sizeof(r->result_desc), "%s", t3 ? (const char *)t3 : "");
        snprintf(r->created_at, sizeof(r->created_at), "%s", t4 ? (const char *)t4 : "");
        count++;
    }

    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        free(arr);
        set_err(sqlite3_errmsg(g_db));
        return -1;
    }

    *out_records = arr;
    *out_count = count;
    return (int)count;
}

int db_clear_history(void) {
    if (!g_db) {
        set_err("資料庫尚未初始化");
        return -1;
    }

    char *err_msg = NULL;
    int rc = sqlite3_exec(g_db, "DELETE FROM history;", NULL, NULL, &err_msg);
    if (rc != SQLITE_OK) {
        set_err(err_msg ? err_msg : "清除紀錄失敗");
        sqlite3_free(err_msg);
        return -1;
    }
    return 0;
}

int db_export_csv(const char *csv_path) {
    if (!g_db || !csv_path) {
        set_err("參數無效或資料庫未初始化");
        return -1;
    }

    HistoryRecord *records = NULL;
    size_t count = 0;
    if (db_get_history(&records, &count) < 0) {
        return -1;
    }

    FILE *fp = fopen(csv_path, "wb");
    if (!fp) {
        free(records);
        set_err("無法建立或開啟 CSV 檔案");
        return -1;
    }

    /* UTF-8 BOM，讓 Windows Excel 直接開中文不易亂碼 */
    const unsigned char bom[3] = {0xEF, 0xBB, 0xBF};
    fwrite(bom, 1, sizeof(bom), fp);

    fprintf(fp, "id,calc_type,input_desc,result_desc,created_at\n");
    for (size_t i = 0; i < count; ++i) {
        fprintf(fp, "%d,", records[i].id);
        write_csv_field(fp, records[i].calc_type);
        fputc(',', fp);
        write_csv_field(fp, records[i].input_desc);
        fputc(',', fp);
        write_csv_field(fp, records[i].result_desc);
        fputc(',', fp);
        write_csv_field(fp, records[i].created_at);
        fputc('\n', fp);
    }

    fclose(fp);
    free(records);
    return 0;
}

const char *db_last_error(void) {
    return g_last_err;
}
