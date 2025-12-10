#include "resistor.h"
#include <ctype.h>   // to use tolower()
#include <string.h>  // to use strcmp()
#include <stdio.h>   // for printf() and scanf()

#define MAX_BANDS 5   // max bands on the resistor

typedef struct
{
    // struct to represent each colour's properties
    const char *name;     // colour's name
    int value;            // the value of resistance for 'digit' bands
    float multiplier;     // multiplier for calculating resistance
    float tolerance;      // tolerance percentage (-1 if not applicable)
} ColorCode;

// colour table that mainly follows convention
static const ColorCode colour_table[] =
{
    {"black",  0, 1.0f,       -1},
    {"brown",  1, 10.0f,       1.0f},
    {"red",    2, 100.0f,      2.0f},
    {"orange", 3, 1000.0f,    -1},
    {"yellow", 4, 10000.0f,   -1},
    {"green",  5, 100000.0f,  -1},
    {"blue",   6, 1000000.0f, -1},
    {"violet", 7, 10000000.0f,-1},
    {"grey",   8, 100000000.0f,-1},
    {"white",  9, 1000000000.0f,-1},
    {"gold",  -1, 0.1f,        5.0f},
    {"silver",-1, 0.01f,      10.0f},
    {"none",  -1, 1.0f,       20.0f}
};

#define COLOUR_COUNT (sizeof(colour_table) / sizeof(colour_table[0]))

// converts a string to lowercase (for case-insensitive comparison)
static void to_lower(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = (char)tolower(str[i]);
    }
}

// finds index of colour in colour table, returns -1 if not found
static int find_colour_index(char name[])
{
    for (int i = 0; i < COLOUR_COUNT; i++)
    {
        if (strcmp(name, colour_table[i].name) == 0)
        {
            return i;
        }
    }
    return -1;
}

// print resistance in MOhms/KOhms/Ohms along with tolerance
static void print_resistance(float resistance, float tolerance)
{
    if (resistance >= 1000000.0f)
    {
        printf("Resistance: %.2f M Ohms\n", resistance / 1000000.0f);
    }
    else if (resistance >= 1000.0f)
    {
        printf("Resistance: %.2f K Ohms\n", resistance / 1000.0f);
    }
    else
    {
        printf("Resistance: %.2f Ohms\n", resistance);
    }

    printf("Tolerance: +-%.2f%%\n", tolerance);
}

// reads colour from user for a given band
// band_number: which band we are asking for
// is_tolerance: whether this band is the tolerance band
static int read_band_colour(int band_number, int is_tolerance)
{
    char input[20]; //buffer to store user input
    int index;

    while (1)
    {
        if (is_tolerance)
        {
            printf("Enter tolerance colour (Gold, Silver, None and Brown, Red): \n");
        }
        else
        {
            printf("Band %d colour: ", band_number);
        }

        if (scanf("%19s", input) != 1) //read user input safely
        {
            while (getchar() != '\n'); // clear invalid input from buffer
            continue;
        }

        to_lower(input); //convert input to lowercase
        index = find_colour_index(input); //lookup colour index in table

        if (index == -1)
        {
            printf("Invalid colour, please enter again.\n");
            continue;
        }

        if (!is_tolerance && colour_table[index].value < 0) //tolerance colour in value band
        {
            printf("Gold, Silver or None cannot be used in this band, please try again.\n");
            continue;
        }

        if (is_tolerance && colour_table[index].tolerance < 0) //invalid tolerance colour
        {
            printf("Invalid tolerance colour, please try again.\n");
            continue;
        }

        break; //valid input, exit loop
    }

    return index; //return table index of selected colour
}

void resistordecode_start(void) //main function to decode resistors
{
    int band_count; //number of bands on the resistor
    int indexes[MAX_BANDS]; //store table indexes for each band

    printf("\n*=≈=≈=≈=≈=≈|Resistor Decoder|=≈=≈=≈=≈=≈*\n");
    printf("Colours to choose from:\n");
    printf("Black, Brown, Red, Orange, Yellow, Green, Blue, Violet, Grey, White\n");
    printf("Gold, Silver, None (and optionally Brown, Red for tighter tolerances)\n");

    while (1) //prompt for number of bands until valid input
    {
        printf("How many bands does your resistor have? (4 or 5)\n");

        if (scanf("%d", &band_count) != 1)
        {
            while (getchar() != '\n');
            continue;
        }

        if (band_count == 4 || band_count == 5)
        {
            break; //valid band count
        }

        printf("Error: only 4-band and 5-band resistors are supported.\n");
    }

    int value_bands = (band_count == 4) ? 2 : 3; //number of bands user for significant digits (actual values, not for tolerance)

    for (int i = 0; i < band_count; i++) //read all band colours
    {
        int is_tolerance = (i == band_count - 1); //last band is tolerance
        indexes[i] = read_band_colour(i + 1, is_tolerance);
    }

    int base = 0;

    for (int i = 0; i < value_bands; i++) //calculate base value from digit bands
    {
        base = (base * 10) + colour_table[indexes[i]].value; 
    }

    float resistance = base * colour_table[indexes[value_bands]].multiplier; //apply multiplier
    float tolerance = colour_table[indexes[band_count - 1]].tolerance; //get tolerance

    print_resistance(resistance, tolerance); //display results
    int c;
    while ( (c = getchar()) != '\n') {} //flush input buffer to prevent leftover characters
}