#ifndef CORE_UNIT_CHANGE_H
#define CORE_UNIT_CHANGE_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SI_INVALID = -1,
    SI_PICO,   /* p : 1e-12 */
    SI_NANO,   /* n : 1e-9  */
    SI_MICRO,  /* u / µ / μ : 1e-6 */
    SI_MILLI,  /* m : 1e-3  */
    SI_NONE,   /* "" : 1.0  */
    SI_KILO,   /* k / K : 1e3 */
    SI_MEGA,   /* M : 1e6   */
    SI_GIGA,   /* G : 1e9   */
    SI_TERA    /* T : 1e12  */
} SiPrefix;

/* 前綴查詢與倍率 */
SiPrefix unit_prefix_from_symbol(const char *symbol);
const char *unit_prefix_symbol(SiPrefix prefix);
double unit_prefix_factor(SiPrefix prefix);

/* 單位換算：例如 unit_convert(1.0, SI_KILO, SI_MEGA) == 0.001 */
double unit_convert(double value, SiPrefix from, SiPrefix to);

/* 解析字串並換算：例如 "1k" 轉成 SI_MEGA -> 0.001 */
bool unit_parse_and_convert(const char *input, SiPrefix target,
                            double *out_value, SiPrefix *out_from);

/* 格式化輸出：例如 (0.001, SI_MEGA, "Ω") -> "0.001MΩ" */
void unit_format_value(double value, SiPrefix prefix, const char *base_unit,
                       char *buf, size_t buf_size);

#ifdef __cplusplus
}
#endif

#endif /* CORE_UNIT_CHANGE_H */