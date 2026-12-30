#ifndef CORE_RESISTANCE_H
#define CORE_RESISTANCE_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    RES_COLOR_INVALID = -1,
    RES_COLOR_NONE = 0,
    RES_COLOR_BLACK,
    RES_COLOR_BROWN,
    RES_COLOR_RED,
    RES_COLOR_ORANGE,
    RES_COLOR_YELLOW,
    RES_COLOR_GREEN,
    RES_COLOR_BLUE,
    RES_COLOR_VIOLET,
    RES_COLOR_GRAY,
    RES_COLOR_WHITE,
    RES_COLOR_GOLD,
    RES_COLOR_SILVER
} ResistorColor;

typedef enum {
    RES_BANDS_4 = 4,
    RES_BANDS_5 = 5
} ResistorBandCount;

typedef struct {
    bool valid;
    double ohms;
    double tolerance_pct;
    char formatted[64];
} ResistorDecodeResult;

typedef struct {
    bool valid;
    int band_count;
    ResistorColor bands[5]; /* 4環用 [0..3]，5環用 [0..4] */
    double actual_ohms;
    double tolerance_pct;
} ResistorColorResult;

/* 顏色名稱解析與顯示 */
ResistorColor res_color_from_name(const char *name);
const char *res_color_name(ResistorColor color);
const char *res_color_name_zh(ResistorColor color);

/* 色碼 -> 電阻值 */
bool res_decode_4band(ResistorColor b1, ResistorColor b2,
                      ResistorColor mult, ResistorColor tol,
                      ResistorDecodeResult *out);

bool res_decode_5band(ResistorColor b1, ResistorColor b2, ResistorColor b3,
                      ResistorColor mult, ResistorColor tol,
                      ResistorDecodeResult *out);

/* 電阻值 -> 色碼 */
bool res_encode_4band(double ohms, double tolerance_pct, ResistorColorResult *out);
bool res_encode_5band(double ohms, double tolerance_pct, ResistorColorResult *out);

/* 格式化電阻值（例如 4700 -> "4.70 kΩ"） */
void res_format_ohms(double ohms, char *buf, size_t buf_size);

#ifdef __cplusplus
}
#endif

#endif /* CORE_RESISTANCE_H */