// Module 1: Use circuit parameters to calculate theoretical values for future comparison with measured results.

#include "module1.h"
#include "funcs.h"
#include "input.h"
#include <math.h>
#include <stdio.h>

// Select Ω or kΩ, and convert to Ω uniformly; re-read if there is an error.
static double resistance(void)
{
    int unit = menu_choice("Resistance unit: 1 ohm, 2 kohm: ", 1, 2);
    for (;;) {
        double r = read_number("Resistance: ");
        if (unit == 2) r *= 1000.0;  
        if (isfinite(r) && r > 0) return r;
        puts("Enter a positive resistance within range.");
    }
}

// Select F, uF, or nF as the unit and return the positive capacitance in F.
static double capacitance(void)
{
    const double scale[] = {1.0, 1e-6, 1e-9};
    int unit = menu_choice("Capacitance unit: 1 F, 2 uF, 3 nF: ", 1, 3);
    for (;;) {
        double c = read_number("Capacitance: ") * scale[unit - 1];
        if (isfinite(c) && c > 0) return c;
        puts("Enter a positive capacitance within range.");
    }
}

static void display_result(const CircuitResult *r)
{
    printf("%s = %.9g %s\n  %s\n", r->quantity, r->value, r->unit, r->conditions);
}

// Check the results, display the results, and ask the user if they want to remember this result
static void finish(CircuitResult result, CircuitSession *session)
{
    if (!isfinite(result.value)) {
        puts("Undefined or outside the numeric range.");
        return;
    }
    display_result(&result);
    if (menu_choice("Keep as reference for this session? 1 yes, 0 no: ", 0, 1)){
        session->reference = result;
    }
}

// Read two known quantities and call the formula to calculate
static void run_basic_calculation(CircuitSession *session)
{
    puts("1 V=IR   2 I=V/R   3 R=V/I   4 P=VI   5 P=I^2 R   6 P=V^2/R   0 Back");
    int choice = menu_choice("> ", 0, 6);
    CircuitResult result = {0};
    double voltage, current, ohms;

    switch (choice) {
        case 0:
            return;
        case 1:
            current = read_number("Current (A): ");
            ohms = resistance();
            result.quantity = "Voltage";
            result.unit = "V";
            result.value = electrical_value(VOLTAGE, current, ohms);
            snprintf(result.conditions, sizeof result.conditions, "I=%.9g A, R=%.9g ohm", current, ohms);
            break;
        case 2:
            voltage = read_number("Voltage (V): ");
            ohms = resistance();
            result.quantity = "Current";
            result.unit = "A";
            result.value = electrical_value(CURRENT, voltage, ohms);
            snprintf(result.conditions, sizeof result.conditions, "V=%.9g V, R=%.9g ohm", voltage, ohms);
            break;
        case 3:
            voltage = read_number("Voltage (V): ");
            current = read_number("Current (A): ");
            result.quantity = "Resistance";
            result.unit = "ohm";
            result.value = electrical_value(RESISTANCE, voltage, current);
            snprintf(result.conditions, sizeof result.conditions, "V=%.9g V, I=%.9g A", voltage, current);
            break;
        case 4:
            voltage = read_number("Voltage (V): ");
            current = read_number("Current (A): ");
            result.quantity = "Power";
            result.unit = "W";
            result.value = electrical_value(POWER_VI, voltage, current);
            snprintf(result.conditions, sizeof result.conditions, "V=%.9g V, I=%.9g A", voltage, current);
            break;
        case 5:
            current = read_number("Current (A): ");
            ohms = resistance();
            result.quantity = "Power";
            result.unit = "W";
            result.value = electrical_value(POWER_IR, current, ohms);
            snprintf(result.conditions, sizeof result.conditions, "I=%.9g A, R=%.9g ohm", current, ohms);
            break;
        case 6:
            voltage = read_number("Voltage (V): ");
            ohms = resistance();
            result.quantity = "Power";
            result.unit = "W";
            result.value = electrical_value(POWER_VR, voltage, ohms);
            snprintf(result.conditions, sizeof result.conditions, "V=%.9g V, R=%.9g ohm", voltage, ohms);
            break;
    }
    finish(result, session);
}

// Calculate the equivalent resistance of series/parallel circuits
static void run_resistor_network(CircuitSession *session)
{
    double values[64];
    int mode = menu_choice("1 Series, 2 parallel, 0 back: ", 0, 2);
    if (!mode) return;
    int count = menu_choice("Number of resistors (1-64): ", 1, 64);
    for (int i = 0; i < count; ++i) {
        printf("R%d\n", i + 1);
        values[i] = resistance();
    }
    CircuitResult r = {"Equivalent resistance", "ohm", equivalent_resistance(values, count, mode == 2), ""};
    snprintf(r.conditions, sizeof r.conditions, "%d resistors in %s", count, mode == 1 ? "series" : "parallel");
    finish(r, session);
}

// Calculate the voltage across a capacitor in an RC circuit at different time points.
static void run_rc_calculation(CircuitSession *session)
{
    int mode = menu_choice("1 Time constant, 2 charging, 3 discharging, 0 back: ", 0, 3);
    if (!mode) return;
    double r, c;
    if (session->resistance > 0 &&
        menu_choice("Reuse the last R and C? 1 yes, 0 no: ", 0, 1)) {
        r = session->resistance;
        c = session->capacitance;
    } else {
        r = resistance();
        c = capacitance();
    }
    //Calculate time constant
    double tau = r * c;
    if (!isfinite(tau) || tau <= 0) {
        puts("RC time constant outside the numeric range.");
        return;
    }
    session->resistance = r;
    session->capacitance = c;
    CircuitResult result = {"Time constant", "s", tau, ""};
    snprintf(result.conditions, sizeof result.conditions, "R=%.9g ohm, C=%.9g F", r, c);
    if (mode == 1) {
        finish(result, session);
        return;
    }
    printf("Time constant = %.9g s\n", tau);
    // Charging input power supply voltage
    // Discharging input the initial voltage
    double supply = read_number(mode == 2 ? "Supply voltage (V), initially uncharged: " : "Initial capacitor voltage (V): ");
    int count = menu_choice("Number of time points (1-64): ", 1, 64);
    int ms = menu_choice("Time unit: 1 s, 2 ms: ", 1, 2);
    // Storage time and corresponding voltage
    double times[64], volts[64];
    for (int i = 0; i < count; ++i) {
        do {
            printf("Point %d. ", i + 1);
            times[i] = read_number(ms == 2 ? "Time (ms, >=0): " : "Time (s, >=0): ");
            if (times[i] < 0) puts("Input error: time must be zero or positive.");
        } while (times[i] < 0);
        if (ms == 2) times[i] *= 0.001;
        volts[i] = rc_voltage(tau, supply, times[i], mode == 2);
    }
    puts("Point    Time (s)       Voltage (V)");
    for (int i = 0; i < count; ++i)
        printf("%5d    %-14.9g %.9g\n", i + 1, times[i], volts[i]);
    int point = menu_choice("Save row as reference (0 skip): ", 0, count);
    if (point) {
        // Maintain the specified time and voltage
        int i = point - 1;
        result.quantity = "Capacitor voltage";
        result.unit = "V";
        result.value = volts[i];
        snprintf(result.conditions, sizeof result.conditions, "%s, R=%.9g ohm, C=%.9g F, %s=%.9g V, t=%.9g s",
                 mode == 2 ? "Charging" : "Discharging", r, c, mode == 2 ? "Vs" : "V0", supply, times[i]);
        // Save the result
        session->reference = result;
    }
}


void run_module1(CircuitSession *session)
{
    for (;;)
    {
        puts("\nModule 1 - Basic circuit calculations");
        puts("1. Ohm's law and power");
        puts("2. Series or parallel resistors");
        puts("3. RC time constant and capacitor voltage");
        puts("4. View selected theoretical result");
        puts("0. Return to main menu");

        switch (menu_choice("Select calculation: ", 0, 4))
        {
            case 1:
                run_basic_calculation(session);
                break;
            case 2:
                run_resistor_network(session);
                break;
            case 3:
                run_rc_calculation(session);
                break;
            case 4:
                if (session->reference.quantity)
                    display_result(&session->reference);
                else
                    puts("No theoretical result selected yet.");
                break;
            case 0:
                return;
        }
    }
}
