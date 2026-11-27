// Circuit Formula Library

#include "funcs.h"
#include <math.h>

double electrical_value(Formula formula, double first, double second)
{
    switch (formula) {
        case VOLTAGE: case POWER_VI: return first * second;
        case CURRENT: case RESISTANCE: return second == 0 ? NAN : first / second;
        case POWER_IR: return first * (first * second);
        case POWER_VR: return second == 0 ? NAN : first * (first / second);
    }
    return NAN;
}

double equivalent_resistance(const double values[], size_t count, int parallel)
{
    if (!values || !count) return NAN;
    double smallest = values[0]; 
    /*When calculating the parallel equivalent resistance, 
    multiply both the numerator and denominator of the original formula by the minimum resistance to prevent overflow*/
    for (size_t i = 0; i < count; ++i) {
        if (!isfinite(values[i]) || values[i] <= 0) return NAN;
        if (values[i] < smallest) smallest = values[i];
    }
    double sum = 0;
    for (size_t i = 0; i < count; ++i)
        sum += parallel ? smallest / values[i] : values[i];
    return parallel ? smallest / sum : sum;
}

double rc_voltage(double tau, double voltage, double time, int charging)
{
    if (!isfinite(tau) || tau <= 0 || !isfinite(time) || time < 0) return NAN;
    double exponent = -time / tau;
    // The charging ratio: 1−exp(−t/τ)
    // The discharging ratio: exp(−t/τ)
    return voltage * (charging ? -expm1(exponent) : exp(exponent));
}
