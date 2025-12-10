#include <stdio.h>     // used for printf() and fgets()
#include <stdlib.h>    // used for exit()
#include <string.h>    // used for strlen() and strcmp()

#include "menu.h"       // header for main menu function
#include "calculator.h" // header for scientific calculator functions
#include "signals.h"    // header for signal analysis functions
#include "resistor.h"   // header for resistor decoder functions

#define INPUT_SIZE 100

void main_menu(void)
{
    // Displays main menu and handles user selection
    while (1)
    {
        printf("\n*=≈=≈=≈=≈=≈|MAIN MENU|=≈=≈=≈=≈=≈*\n");
        printf("1. Scientific Calculator\n");
        printf("2. Signal Frequency Analyser\n");
        printf("3. Resistor Decoder\n");
        printf("4. Exit Program\n");
        printf("***=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈***\n");

        char input[INPUT_SIZE];

        printf("Enter your choice: ");
        fgets(input, sizeof(input), stdin);

        // Remove trailing newline
        if (input[strlen(input) - 1] == '\n')
        {
            input[strlen(input) - 1] = '\0';
        }

        if (strcmp(input, "1") == 0)
        {
            calculator_start();
        }
        else if (strcmp(input, "2") == 0)
        {
            signalanalysis_start();
        }
        else if (strcmp(input, "3") == 0)
        {
            resistordecode_start();
        }
        else if (strcmp(input, "4") == 0)
        {
            printf("Goodbye!\n");
            exit(0);
        }
        else
        {
            printf("Invalid choice, try again.\n"); //handles invalid input
        }
    }
}