#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <stdio.h> //used for printf() and scanf()
#include <math.h>

//starts the scientific calculator menu
void calculator_start(void);

//reads a float value from user input safely
float read_value(void);

//prints the main calculator menu
void print_main_menu(void);

//processes basic arithmetic operations (+, -, *, /)
void process_arithmetic(char op);

//processes scientific functions (sin, cos, log, etc.)
void process_function(const char *func);

//processes determinant calculation for matrices
void process_determinant(void);

#endif