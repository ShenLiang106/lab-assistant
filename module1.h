// Module 1: Use circuit parameters to calculate theoretical values for future comparison with measured results.

#ifndef MODULE1_H
#define MODULE1_H

typedef struct {
    // The name of the physical quantity being calculated
    const char *quantity;
    const char *unit;
    double value;
    // Record inputs used for calculation
    char conditions[240];
} CircuitResult;

typedef struct {
    double resistance;
    double capacitance;
    CircuitResult reference;
} CircuitSession;

void run_module1(CircuitSession *session);
#endif
