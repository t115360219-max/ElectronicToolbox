#ifndef ELECTRONICS_H
#define ELECTRONICS_H

double calc_voltage(double current, double resistance);
int calc_current(double voltage, double resistance, double *current);
int calc_resistance(double voltage, double current, double *resistance);

#endif