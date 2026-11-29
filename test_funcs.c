// Build as a separate executable to check the non-interactive functions.
#include "funcs.h"
#include <math.h>
#include <stdio.h>

static int failures;

static void check(const char *name, double expected, double actual)
{
    int passed = isnan(expected) ? isnan(actual) : fabs(actual - expected) < 1e-9;
    printf("%s | expected %.10g | actual %.10g | %s\n",
           name, expected, actual, passed ? "PASS" : "FAIL");
    // If failed, add +1
    if (!passed) ++failures;
}

int main(void)
{
    const double pair[] = {100.0, 300.0};
    const double invalid_pair[] = {100.0, 0.0};
    check("Voltage", 5, electrical_value(VOLTAGE, 0.01, 500));
    check("Current", 0.01, electrical_value(CURRENT, 5, 500));
    check("Resistance", 500, electrical_value(RESISTANCE, 5, 0.01));
    check("Power from V and I", 0.05, electrical_value(POWER_VI, 5, 0.01));
    check("Power from I and R", 0.05, electrical_value(POWER_IR, 0.01, 500));
    check("Power from V and R", 0.05, electrical_value(POWER_VR, 5, 500));
    check("Zero divisor", NAN, electrical_value(RESISTANCE, 5, 0));
    check("Series", 400, equivalent_resistance(pair, 2, 0));
    check("Parallel", 75, equivalent_resistance(pair, 2, 1));
    check("Nonpositive resistor", NAN, equivalent_resistance(invalid_pair, 2, 1));
    check("Charging at t=0", 0, rc_voltage(1, 5, 0, 1));
    check("Charging at t=RC", 3.160602794143, rc_voltage(1, 5, 1, 1));
    check("Discharging at t=RC", 1.839397205857, rc_voltage(1, 5, 1, 0));
    check("Negative time", NAN, rc_voltage(1, 5, -1, 0));
    return failures != 0;
}
