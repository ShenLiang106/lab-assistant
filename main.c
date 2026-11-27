#include "input.h"
#include "module1.h"
#include <stdio.h>

typedef enum
{
    STATE_MAIN_MENU, 
    STATE_CIRCUIT_CALCULATIONS,  
    STATE_EXPERIMENT_MANAGER, 
    STATE_DATA_ANALYSIS,  
    STATE_ERROR_ANALYSIS,  
    STATE_EXPORT_REPORT,  
    STATE_EXIT  
} AppState;

static AppState run_main_menu(void)
{
    printf("\n+------------------------------------+\n");
    printf("|      Engineering Lab Assistant     |\n");
    printf("+------------------------------------+\n");
    printf("|  1. Basic circuit calculations     |\n");
    printf("|  2. Experiment manager (planned)   |\n");
    printf("|  3. Data analysis (planned)        |\n");
    printf("|  4. Error analysis (planned)       |\n");
    printf("|  5. Report export (planned)        |\n");
    printf("|  6. Exit                           |\n");
    switch (menu_choice("Select item: ", 1, 6))
    {
        case 1:
            return STATE_CIRCUIT_CALCULATIONS;
        case 2:
            return STATE_EXPERIMENT_MANAGER;
        case 3:
            return STATE_DATA_ANALYSIS;
        case 4:
            return STATE_ERROR_ANALYSIS;
        case 5:
            return STATE_EXPORT_REPORT;
        case 6:
            return STATE_EXIT;
        default:
            printf("Invalid menu selection.\n");
            return STATE_MAIN_MENU;
    }
}

int main(void)
{
    CircuitSession circuit = {0};
    AppState state = STATE_MAIN_MENU;

    while (state != STATE_EXIT)
    {
        switch (state)
        {
            case STATE_MAIN_MENU:
                state = run_main_menu();
                break;
            case STATE_CIRCUIT_CALCULATIONS:
                run_module1(&circuit);
                state = STATE_MAIN_MENU;
                break;
            case STATE_EXPERIMENT_MANAGER:
                puts("Module 2 - Component and experiment manager is planned.");
                state = STATE_MAIN_MENU;
                break;
            case STATE_DATA_ANALYSIS:
                puts("Module 3 - Data analysis is planned.");
                state = STATE_MAIN_MENU;
                break;
            case STATE_ERROR_ANALYSIS:
                puts("Module 4 - Experimental error analysis is planned.");
                state = STATE_MAIN_MENU;
                break;
            case STATE_EXPORT_REPORT:
                puts("Module 5 - Report export and visualisation is planned.");
                state = STATE_MAIN_MENU;
                break;
            case STATE_EXIT:
                break;
        }
    }
    puts("Exiting application.");
    return 0;
}
