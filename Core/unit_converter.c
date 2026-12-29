#include "unit_converter.h"

double convert_unit(double value, Prefix from, Prefix to)
{
    static const double f[] = {1e-12, 1e-9, 1e-6, 1e-3, 1, 1e3, 1e6};
    return value * f[from] / f[to];
}