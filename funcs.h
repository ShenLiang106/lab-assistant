// Circuit Formula Library

#ifndef FUNCS_H
#define FUNCS_H
#include <stddef.h>

typedef enum { VOLTAGE, CURRENT, RESISTANCE, POWER_VI, POWER_IR, POWER_VR } Formula;
// Choose Ohm's law or power formula
double electrical_value(Formula formula, double first, double second);
double equivalent_resistance(const double values[], size_t count, int parallel);
// Calculate capacitor voltage based on time constant tau and elapsed seconds time
double rc_voltage(double tau, double voltage, double time, int charging);
#endif
