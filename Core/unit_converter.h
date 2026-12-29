#pragma once
typedef enum { PREFIX_PICO, PREFIX_NANO, PREFIX_MICRO, PREFIX_MILLI,
               PREFIX_NONE, PREFIX_KILO, PREFIX_MEGA } Prefix;
double convert_unit(double value, Prefix from, Prefix to);