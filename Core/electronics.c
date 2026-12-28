#include "electronics.h"

double calc_voltage(double current, double resistance)
{
    return current * resistance;
}

int calc_current(double voltage, double resistance, double *current)
{
    if (resistance == 0) return 0;
    *current = voltage / resistance;
    return 1;
}

int calc_resistance(double voltage, double current, double *resistance)
{
    if (current == 0) return 0;
    *resistance = voltage / current;
    return 1;
}