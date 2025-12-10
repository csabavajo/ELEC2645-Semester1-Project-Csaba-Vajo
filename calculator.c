#include "calculator.h"
#include <string.h>
#include <math.h>

float ans = 0.0f;

void calculator_start(void)
{
    printf("Enter a value to start with: \n");
    scanf("%f", &ans);

    while (1)
    {
        print_main_menu();

        char input[10];
        scanf("%s", input);

        // Arithmetic operations
        if (input[1] == '\0' && (input[0] == '+' || input[0] == '-' || input[0] == '*' || input[0] == '/'))
        {
            process_arithmetic(input[0]);
            continue;
        }

        // Scientific functions
        if (strcmp(input, "log") == 0 || strcmp(input, "exp") == 0 ||
            strcmp(input, "sqrt") == 0 || strcmp(input, "sin") == 0 ||
            strcmp(input, "cos") == 0 || strcmp(input, "tan") == 0)
        {
            process_function(input);
            continue;
        }

        // Matrix determinant
        if (strcmp(input, "det") == 0)
        {
            process_determinant();
            continue;
        }

        // Exit program
        if (strcmp(input, "exit") == 0)
        {
            printf("Exiting program!\n");
            while (getchar() != '\n'); //flush leftover newline
            return;
        }

        printf("Invalid input, try again.\n");
    }
}

float read_value(void)
{
    float input;
    printf("\nEnter a value: ");
    scanf("%f", &input); // could add further validation if needed
    return input;
}

void print_main_menu(void)
{
    printf("\n*=≈=≈=≈=≈=≈|Scientific Calculator|=≈=≈=≈=≈=≈*\n");
    printf("|\tCurrent ANS = %.2f \t|\n", ans);
    printf("|\tEnter an operation: \t|\n");
    printf("|\t+ Addition            \t|\n");
    printf("|\t- Subtraction         \t|\n");
    printf("|\t* Multiplication      \t|\n");
    printf("|\t/ Division            \t|\n");
    printf("|\tlog Log base 10       \t|\n");
    printf("|\texp e^x               \t|\n");
    printf("|\tsqrt Square Root      \t|\n");
    printf("|\tsin Sine              \t|\n");
    printf("|\tcos Cosine            \t|\n");
    printf("|\ttan Tangent           \t|\n");
    printf("|\tdet Matrix Determinant\t|\n");
    printf("|\texit Exit Program     \t|\n");
    printf("***=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈***\n");
}

void process_arithmetic(char op)
{
    float v = read_value();

    switch (op)
    {
        case '+': ans += v; break;
        case '-': ans -= v; break;
        case '*': ans *= v; break;
        case '/':
            if (v == 0)
            {
                printf("Error, division by zero.\n");
                return;
            }
            ans /= v;
            break;
    }

    printf("ANS = %.4f\n", ans);
}

void process_function(const char *func)
{
    if (strcmp(func, "log") == 0)
    {
        if (ans <= 0)
        {
            printf("Error: log undefined for ans <= 0.\n"); //handle invalid input for log
            return;
        }
        ans = log10(ans); //log base 10
    }
    else if (strcmp(func, "exp") == 0) //e^x
    {
        ans = exp(ans);
    }
    else if (strcmp(func, "sqrt") == 0) //square root
    {
        if (ans >= 0)
        {
            ans = sqrt(ans);
        }
        else
        {
            float magnitude = sqrt(-ans);
            printf("Complex result: 0 + %.4fi\n", magnitude); //complex number square root
            ans = 0;
            return;
        }
    }
    else if (strcmp(func, "sin") == 0) //trigonometric functions
    {
        ans = sin(ans);
    }
    else if (strcmp(func, "cos") == 0)
    {
        ans = cos(ans);
    }
    else if (strcmp(func, "tan") == 0)
    {
        ans = tan(ans);
    }

    printf("ANS = %.4f\n", ans);
}

void process_determinant(void)
{
    int n; //size of matrix (2 or 3)
    float m[3][3]; // store matrix values (max 3x3)

    printf("Enter a matrix size (2 or 3):\n");
    scanf("%d", &n);

    if (n != 2 && n != 3) //validate supported sizes
    {
        printf("Error: only 2x2 and 3x3 matrices are supported.\n");
        return;
    }

    printf("Enter matrix values:\n");
    for (int i = 0; i < n; i++) //read matrix values row by row
    {
        for (int j = 0; j < n; j++)
        {
            printf("Row %d Column %d: ", i + 1, j + 1);
            scanf("%f", &m[i][j]);
        }
    }
    //compute determinant
    if (n == 2)
    {
        ans = (m[0][0] * m[1][1]) - (m[0][1] * m[1][0]); //2x2 determinant formula det([[a,b],[c,d]]) = ad - bc
    }
    else
    {
        ans = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) //3x3 determinant formula using cofactor expansion along first row
            - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
            + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
    }

    printf("ANS (Determinant) = %.4f\n", ans);
}