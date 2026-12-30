#include "resistance.h"

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static int equals_ignore_case(const char *a, const char *b) {
    if (!a || !b) return 0;
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

ResistorColor res_color_from_name(const char *name) {
    if (!name) return RES_COLOR_INVALID;
    while (isspace((unsigned char)*name)) name++;

    if (equals_ignore_case(name, "none") || equals_ignore_case(name, "無")) return RES_COLOR_NONE;
    if (equals_ignore_case(name, "black") || equals_ignore_case(name, "黑")) return RES_COLOR_BLACK;
    if (equals_ignore_case(name, "brown") || equals_ignore_case(name, "棕") || equals_ignore_case(name, "褐")) return RES_COLOR_BROWN;
    if (equals_ignore_case(name, "red") || equals_ignore_case(name, "紅")) return RES_COLOR_RED;
    if (equals_ignore_case(name, "orange") || equals_ignore_case(name, "橙") || equals_ignore_case(name, "橘")) return RES_COLOR_ORANGE;
    if (equals_ignore_case(name, "yellow") || equals_ignore_case(name, "黃")) return RES_COLOR_YELLOW;
    if (equals_ignore_case(name, "green") || equals_ignore_case(name, "綠")) return RES_COLOR_GREEN;
    if (equals_ignore_case(name, "blue") || equals_ignore_case(name, "藍")) return RES_COLOR_BLUE;
    if (equals_ignore_case(name, "violet") || equals_ignore_case(name, "purple") || equals_ignore_case(name, "紫")) return RES_COLOR_VIOLET;
    if (equals_ignore_case(name, "gray") || equals_ignore_case(name, "grey") || equals_ignore_case(name, "灰")) return RES_COLOR_GRAY;
    if (equals_ignore_case(name, "white") || equals_ignore_case(name, "白")) return RES_COLOR_WHITE;
    if (equals_ignore_case(name, "gold") || equals_ignore_case(name, "金")) return RES_COLOR_GOLD;
    if (equals_ignore_case(name, "silver") || equals_ignore_case(name, "銀")) return RES_COLOR_SILVER;

    return RES_COLOR_INVALID;
}

const char *res_color_name(ResistorColor color) {
    switch (color) {
        case RES_COLOR_NONE:   return "None";
        case RES_COLOR_BLACK:  return "Black";
        case RES_COLOR_BROWN:  return "Brown";
        case RES_COLOR_RED:    return "Red";
        case RES_COLOR_ORANGE: return "Orange";
        case RES_COLOR_YELLOW: return "Yellow";
        case RES_COLOR_GREEN:  return "Green";
        case RES_COLOR_BLUE:   return "Blue";
        case RES_COLOR_VIOLET: return "Violet";
        case RES_COLOR_GRAY:   return "Gray";
        case RES_COLOR_WHITE:  return "White";
        case RES_COLOR_GOLD:   return "Gold";
        case RES_COLOR_SILVER: return "Silver";
        default:               return "Invalid";
    }
}

const char *res_color_name_zh(ResistorColor color) {
    switch (color) {
        case RES_COLOR_NONE:   return "無";
        case RES_COLOR_BLACK:  return "黑";
        case RES_COLOR_BROWN:  return "棕";
        case RES_COLOR_RED:    return "紅";
        case RES_COLOR_ORANGE: return "橙";
        case RES_COLOR_YELLOW: return "黃";
        case RES_COLOR_GREEN:  return "綠";
        case RES_COLOR_BLUE:   return "藍";
        case RES_COLOR_VIOLET: return "紫";
        case RES_COLOR_GRAY:   return "灰";
        case RES_COLOR_WHITE:  return "白";
        case RES_COLOR_GOLD:   return "金";
        case RES_COLOR_SILVER: return "銀";
        default:               return "無效";
    }
}

static int digit_value(ResistorColor color) {
    switch (color) {
        case RES_COLOR_BLACK:  return 0;
        case RES_COLOR_BROWN:  return 1;
        case RES_COLOR_RED:    return 2;
        case RES_COLOR_ORANGE: return 3;
        case RES_COLOR_YELLOW: return 4;
        case RES_COLOR_GREEN:  return 5;
        case RES_COLOR_BLUE:   return 6;
        case RES_COLOR_VIOLET: return 7;
        case RES_COLOR_GRAY:   return 8;
        case RES_COLOR_WHITE:  return 9;
        default:               return -1;
    }
}

static bool multiplier_value(ResistorColor color, double *out_mult) {
    switch (color) {
        case RES_COLOR_BLACK:  *out_mult = 1.0; return true;
        case RES_COLOR_BROWN:  *out_mult = 10.0; return true;
        case RES_COLOR_RED:    *out_mult = 100.0; return true;
        case RES_COLOR_ORANGE: *out_mult = 1e3; return true;
        case RES_COLOR_YELLOW: *out_mult = 1e4; return true;
        case RES_COLOR_GREEN:  *out_mult = 1e5; return true;
        case RES_COLOR_BLUE:   *out_mult = 1e6; return true;
        case RES_COLOR_VIOLET: *out_mult = 1e7; return true;
        case RES_COLOR_GRAY:   *out_mult = 1e8; return true;
        case RES_COLOR_WHITE:  *out_mult = 1e9; return true;
        case RES_COLOR_GOLD:   *out_mult = 0.1; return true;
        case RES_COLOR_SILVER: *out_mult = 0.01; return true;
        default:               return false;
    }
}

static bool tolerance_value(ResistorColor color, double *out_tol) {
    switch (color) {
        case RES_COLOR_BROWN:  *out_tol = 1.0; return true;
        case RES_COLOR_RED:    *out_tol = 2.0; return true;
        case RES_COLOR_GREEN:  *out_tol = 0.5; return true;
        case RES_COLOR_BLUE:   *out_tol = 0.25; return true;
        case RES_COLOR_VIOLET: *out_tol = 0.1; return true;
        case RES_COLOR_GRAY:   *out_tol = 0.05; return true;
        case RES_COLOR_GOLD:   *out_tol = 5.0; return true;
        case RES_COLOR_SILVER: *out_tol = 10.0; return true;
        case RES_COLOR_NONE:   *out_tol = 20.0; return true;
        default:               return false;
    }
}

static ResistorColor tolerance_to_color(double tolerance_pct) {
    if (fabs(tolerance_pct - 1.0) < 1e-6)   return RES_COLOR_BROWN;
    if (fabs(tolerance_pct - 2.0) < 1e-6)   return RES_COLOR_RED;
    if (fabs(tolerance_pct - 0.5) < 1e-6)   return RES_COLOR_GREEN;
    if (fabs(tolerance_pct - 0.25) < 1e-6)  return RES_COLOR_BLUE;
    if (fabs(tolerance_pct - 0.1) < 1e-6)   return RES_COLOR_VIOLET;
    if (fabs(tolerance_pct - 0.05) < 1e-6)  return RES_COLOR_GRAY;
    if (fabs(tolerance_pct - 5.0) < 1e-6)   return RES_COLOR_GOLD;
    if (fabs(tolerance_pct - 10.0) < 1e-6)  return RES_COLOR_SILVER;
    if (fabs(tolerance_pct - 20.0) < 1e-6)  return RES_COLOR_NONE;
    return RES_COLOR_GOLD;
}

void res_format_ohms(double ohms, char *buf, size_t buf_size) {
    if (!buf || buf_size == 0) return;

    if (ohms >= 1e9) {
        snprintf(buf, buf_size, "%.2f GΩ", ohms / 1e9);
    } else if (ohms >= 1e6) {
        snprintf(buf, buf_size, "%.2f MΩ", ohms / 1e6);
    } else if (ohms >= 1e3) {
        snprintf(buf, buf_size, "%.2f kΩ", ohms / 1e3);
    } else {
        snprintf(buf, buf_size, "%.2f Ω", ohms);
    }
}

bool res_decode_4band(ResistorColor b1, ResistorColor b2,
                      ResistorColor mult, ResistorColor tol,
                      ResistorDecodeResult *out) {
    if (!out) return false;
    memset(out, 0, sizeof(*out));

    int d1 = digit_value(b1);
    int d2 = digit_value(b2);
    double m = 0.0;
    double t = 0.0;

    if (d1 < 0 || d2 < 0 || !multiplier_value(mult, &m) || !tolerance_value(tol, &t)) {
        return false;
    }

    out->ohms = (d1 * 10.0 + d2) * m;
    out->tolerance_pct = t;
    out->valid = true;
    res_format_ohms(out->ohms, out->formatted, sizeof(out->formatted));
    return true;
}

bool res_decode_5band(ResistorColor b1, ResistorColor b2, ResistorColor b3,
                      ResistorColor mult, ResistorColor tol,
                      ResistorDecodeResult *out) {
    if (!out) return false;
    memset(out, 0, sizeof(*out));

    int d1 = digit_value(b1);
    int d2 = digit_value(b2);
    int d3 = digit_value(b3);
    double m = 0.0;
    double t = 0.0;

    if (d1 < 0 || d2 < 0 || d3 < 0 || !multiplier_value(mult, &m) || !tolerance_value(tol, &t)) {
        return false;
    }

    out->ohms = (d1 * 100.0 + d2 * 10.0 + d3) * m;
    out->tolerance_pct = t;
    out->valid = true;
    res_format_ohms(out->ohms, out->formatted, sizeof(out->formatted));
    return true;
}

static bool encode_n_band(double ohms, double tolerance_pct, int sig_digits, ResistorColorResult *out) {
    if (!out || ohms <= 0.0 || !isfinite(ohms)) return false;
    memset(out, 0, sizeof(*out));

    double min_mantissa = (sig_digits == 3) ? 100.0 : 10.0;
    double max_mantissa = (sig_digits == 3) ? 999.999 : 99.999;

    int exp10 = (int)floor(log10(ohms)) - (sig_digits - 1);
    double mult = pow(10.0, (double)exp10);
    double mantissa = ohms / mult;

    long digits = lround(mantissa);
    if (digits > (long)max_mantissa) {
        exp10 += 1;
        mult = pow(10.0, (double)exp10);
        digits = lround(ohms / mult);
    }
    if (digits < (long)min_mantissa) {
        exp10 -= 1;
        mult = pow(10.0, (double)exp10);
        digits = lround(ohms / mult);
    }

    /* 對應色碼倍率範圍：-2 (0.01) ~ +9 (1e9) */
    if (exp10 < -2 || exp10 > 9) {
        return false;
    }

    ResistorColor mult_color = RES_COLOR_INVALID;
    switch (exp10) {
        case -2: mult_color = RES_COLOR_SILVER; break;
        case -1: mult_color = RES_COLOR_GOLD; break;
        case  0: mult_color = RES_COLOR_BLACK; break;
        case  1: mult_color = RES_COLOR_BROWN; break;
        case  2: mult_color = RES_COLOR_RED; break;
        case  3: mult_color = RES_COLOR_ORANGE; break;
        case  4: mult_color = RES_COLOR_YELLOW; break;
        case  5: mult_color = RES_COLOR_GREEN; break;
        case  6: mult_color = RES_COLOR_BLUE; break;
        case  7: mult_color = RES_COLOR_VIOLET; break;
        case  8: mult_color = RES_COLOR_GRAY; break;
        case  9: mult_color = RES_COLOR_WHITE; break;
        default: return false;
    }

    ResistorColor tol_color = tolerance_to_color(tolerance_pct);
    double tol_val = 0.0;
    tolerance_value(tol_color, &tol_val);

    if (sig_digits == 2) {
        int d1 = (int)(digits / 10);
        int d2 = (int)(digits % 10);
        out->band_count = 4;
        out->bands[0] = (ResistorColor)(RES_COLOR_BLACK + d1);
        out->bands[1] = (ResistorColor)(RES_COLOR_BLACK + d2);
        out->bands[2] = mult_color;
        out->bands[3] = tol_color;
        out->actual_ohms = (d1 * 10.0 + d2) * mult;
    } else {
        int d1 = (int)(digits / 100);
        int d2 = (int)((digits / 10) % 10);
        int d3 = (int)(digits % 10);
        out->band_count = 5;
        out->bands[0] = (ResistorColor)(RES_COLOR_BLACK + d1);
        out->bands[1] = (ResistorColor)(RES_COLOR_BLACK + d2);
        out->bands[2] = (ResistorColor)(RES_COLOR_BLACK + d3);
        out->bands[3] = mult_color;
        out->bands[4] = tol_color;
        out->actual_ohms = (d1 * 100.0 + d2 * 10.0 + d3) * mult;
    }

    out->tolerance_pct = tol_val;
    out->valid = true;
    return true;
}

bool res_encode_4band(double ohms, double tolerance_pct, ResistorColorResult *out) {
    return encode_n_band(ohms, tolerance_pct, 2, out);
}

bool res_encode_5band(double ohms, double tolerance_pct, ResistorColorResult *out) {
    return encode_n_band(ohms, tolerance_pct, 3, out);
}