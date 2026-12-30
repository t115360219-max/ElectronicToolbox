#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <stddef.h>

typedef struct {
    int id;
    char calc_type[64];   /* 例如: Ohm, ColorCode, UnitConvert */
    char input_desc[256]; /* 輸入摘要 */
    char result_desc[256];/* 計算結果 */
    char created_at[64];  /* 時間戳記 */
} HistoryRecord;

int db_init(const char *db_path);
void db_close(void);

int db_insert_history(const char *calc_type,
                      const char *input_desc,
                      const char *result_desc);

/* 回傳筆數；若失敗回傳 -1。呼叫端需負責 free(*out_records) */
int db_get_history(HistoryRecord **out_records, size_t *out_count);

int db_clear_history(void);

int db_export_csv(const char *csv_path);

const char *db_last_error(void);

#endif
