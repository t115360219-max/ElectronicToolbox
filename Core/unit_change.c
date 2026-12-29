#include "unit_change.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SiPrefix unit_prefix_from_symbol(const char *symbol) {
    if (!symbol) return SI_INVALID;
    while (isspace((unsigned char)*symbol)) symbol++;

    if (*symbol == '\0') return SI_NONE;

    if (strcmp(symbol, "p") == 0) return SI_PICO;
    if (strcmp(symbol, "n") == 0) return SI_NANO;
    if (strcmp(symbol, "m") == 0) return SI_MILLI;
    if (strcmp(symbol, "k") == 0 || strcmp(symbol, "K") == 0) return SI_KILO;
    if (strcmp(symbol, "M") == 0) return SI_MEGA;
    if (strcmp(symbol, "G") == 0) return SI_GIGA;
    if (strcmp(symbol, "T") == 0) return SI_TERA;

    /* 支援 u / UTF-8 微米符號 (µ U+00B5, μ U+03BC) */
    if (strcmp(symbol, "u") == 0 ||
        strcmp(symbol, "\xC2\xB5") == 0 ||
        strcmp(symbol, "\xCE\xBC") == 0) {
        return SI_MICRO;
    }

    return SI_INVALID;
}

const char *unit_prefix_symbol(SiPrefix prefix) {
    switch (prefix) {
        case SI_PICO:  return "p";
        case SI_NANO:  return "n";
        case SI_MICRO: return "u";
        case SI_MILLI: return "m";
        case SI_NONE:  return "";
        case SI_KILO:  return "k";
        case SI_MEGA:  return "M";
        case SI_GIGA:  return "G";
        case SI_TERA:  return "T";
        default:       return "";
    }
}

double unit_prefix_factor(SiPrefix prefix) {
    switch (prefix) {
        case SI_PICO:  return 1e-12;
        case SI_NANO:  return 1e-9;
        case SI_MICRO: return 1e-6;
        case SI_MILLI: return 1e-3;
        case SI_NONE:  return 1.0;
        case SI_KILO:  return 1e3;
        case SI_MEGA:  return 1e6;
        case SI_GIGA:  return 1e9;
        case SI_TERA:  return 1e12;
        default:       return 0.0;
    }
}

double unit_convert(double value, SiPrefix from, SiPrefix to) {
    double from_factor = unit_prefix_factor(from);
    double to_factor = unit_prefix_factor(to);
    if (from_factor == 0.0 || to_factor == 0.0) return 0.0;
    return value * (from_factor / to_factor);
}

bool unit_parse_and_convert(const char *input, SiPrefix target,
                            double *out_value, SiPrefix *out_from) {
    if (!input || !out_value || unit_prefix_factor(target) == 0.0) return false;

    const char *p = input;
    while (isspace((unsigned char)*p)) p++;

    char *end = NULL;
    double num = strtod(p, &end);
    if (end == p) return false;

    while (isspace((unsigned char)*end)) end++;

    /* 擷取前綴（忽略常見單位尾碼如 ohm / Ω / V / A / F / H） */
    char prefix_buf[8] = {0};
    if (*end != '\0') {
        if (strncmp(end, "\xC2\xB5", 2) == 0 || strncmp(end, "\xCE\xBC", 2) == 0) {
            memcpy(prefix_buf, end, 2);
        } else if (strncmp(end, "Ohm", 3) == 0 || strncmp(end, "ohm", 3) == 0 ||
                   strncmp(end, "\xCE\xA9", 2) == 0) {
            prefix_buf[0] = '\0';
        } else {
            prefix_buf[0] = *end;
            prefix_buf[1] = '\0';
        }
    }

    SiPrefix from = unit_prefix_from_symbol(prefix_buf);
    if (from == SI_INVALID) return false;

    *out_value = unit_convert(num, from, target);
    if (out_from) *out_from = from;
    return true;
}

void unit_format_value(double value, SiPrefix prefix, const char *base_unit,
                       char *buf, size_t buf_size) {
    if (!buf || buf_size == 0) return;
    const char *sym = unit_prefix_symbol(prefix);
    const char *unit = base_unit ? base_unit : "";
    snprintf(buf, buf_size, "%.6g%s%s", value, sym, unit);
}