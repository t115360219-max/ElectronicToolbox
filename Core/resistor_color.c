#include "resistor_color.h"

int resistor_decode(const int colors[], int bands,
                    double *ohms, double *tolerance)
{
    /* 黑棕紅橙黃綠藍紫灰白金銀；0 代表不能當誤差環 */
    static const double tol[12] = {0, 1, 2, 0, 0, 0.5, 0.25, 0.1, 0.05, 0, 5, 10};
    if (bands != 4 && bands != 5) return 0;

    int digits = bands - 2;
    double value = 0;
    for (int i = 0; i < digits; i++) {
        if (colors[i] < 0 || colors[i] > 9) return 0;
        value = value * 10 + colors[i];
    }

    int m = colors[digits], t = colors[digits + 1];
    if (colors[0] == 0 || m < 0 || m > 11 || t < 0 || t > 11 || tol[t] == 0)
        return 0;

    switch (m) {
    case 10: value *= 0.1; break;
    case 11: value *= 0.01; break;
    default:
        for (int i = 0; i < m; i++) value *= 10;
    }
    *ohms = value;
    *tolerance = tol[t];
    return 1;
}