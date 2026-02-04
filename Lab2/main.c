/*
 ============================================================================
 Name        : Lab2.c
 Author      : Jonathan Oluchi Akabuike
 Version     :
 Copyright   : Copyright 2026
 Description : Signed number and unsigned numbers, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define SIZE 32   // maximum size of the binary number is 32 bit.
#define number1 "11000001010010000000000000000000"
#define number2 "01000001010101000000000000000000"


// Converts an 8-bit two's complement binary string (e.g., "11111111")
// into its signed decimal value and prints the result
void convert_binary_to_signed(const char *binary) {
    int len = strlen(binary);
    if (len != 8) {
        printf("Error: input must be exactly 8 bits.\n");
        return;
    }

    // check valid bits
    for (int i = 0; i < len; i++) {
        if (binary[i] != '0' && binary[i] != '1') {
            printf("Error: input must contain only 0 or 1.\n");
            return;
        }
    }

    int value = 0;
    // Build the 8-bit value by shifting left and adding the next bit
    for (int i = 0; i < 8; i++) {
        value = (value << 1) | (binary[i] - '0');
    }

 // If the most significant bit is 1, interpret as negative two's complement
    if (value & 0x80) {          // sign bit set
        value = value - 256;     // subtract 2^8
    }

    printf("Signed decimal value: %d\n", value);
}



// Interprets a 32-bit binary string as an IEEE-754 single-precision
// floating-point number and prints the decimal value
void convert_binary_to_float(const char *binary) {
    int len = strlen(binary);
    if (len != 32) {
        printf("Error: input must be exactly 32 bits.\n");
        return;
    }

    for (int i = 0; i < len; i++) {
        if (binary[i] != '0' && binary[i] != '1') {
            printf("Error: input must contain only 0 or 1.\n");
            return;
        }
    }

    unsigned int bits = 0;

    // Pack the 32 input bits into an unsigned int for easier bit operations
    for (int i = 0; i < 32; i++) {
        bits = (bits << 1) | (binary[i] - '0');
    }

    // Extract sign (1 bit), exponent (8 bits), and fraction (23 bits)
    unsigned int sign     = (bits >> 31) & 0x1;
    unsigned int exponent = (bits >> 23) & 0xFF;
    unsigned int fraction = bits & 0x7FFFFF;

    float value;

    if (exponent == 0 && fraction == 0) {
        value = 0.0f;
    } else if (exponent == 0) {
        // denormalized
        float mantissa = fraction / (float)(1u << 23);
        int e = -126;                // exponent = 1 - bias
        value = mantissa * powf(2.0f, e);
    } else {

        float mantissa = 1.0f + fraction / (float)(1u << 23);
        int e = (int)exponent - 127;
        value = mantissa * powf(2.0f, e);
    }

    if (sign) {
        value = -value;
    }

    printf("Floating-point value: %f\n", value);
}


char *menu =    "\n" \
                "\n" \
                "===================================================================\n" \
                "************Please select the following options********************\n" \
                " *    1. Binary number to signed decimal number conversion.(Lab 2) *\n" \
                " *    2. Binary number to Floating number conversion (Lab 2)       *\n" \
                " *******************************************************************\n" \
                " *    e. To Exit, Type 'e'                                         *\n" \
                " *******************************************************************\n";

int main(void) {
	    char options;  // the option should only be a byte
        char inputs[33] = {0};  // 32-bit string plus a ending indicator.
        do{
            puts(menu); /* prints Memory Simulation */
            fflush(stdin);  // clear the input buffer before getchar.
            options = getchar();
            switch (options)
            {
                case '1': /* lab 2. Convert binary number into a SIGNED decimal
                           number and display */
                    puts("Please input your BINARY number, "\
                            "I will convert it to signed decimal:");
                    scanf("%s", &inputs[0]);  // Input must be a string with 0/1
                    // Finish function convert_binary_to_signed to convert the 8-bit binary inputs to signed decimal number.
                    convert_binary_to_signed(inputs);
                    continue;
                case '2':/* lab 2. Convert 32-bit binary number into a floating
                          *  point number number and display */
                    puts("Please input your 32-bit floating point number " \
                            "in binary, I will convert it to decimal");
                    scanf("%s", &inputs[0]);  // Input must be a string with 0/1
                    // Finish function convert_binary_to_float to convert the 32-bit binary inputs to floating point number.
                     convert_binary_to_float(inputs);
                    continue;
                case 'e':
                    puts("Code finished, exit now");
                    return EXIT_SUCCESS;
                default:
                    puts("Not a valid entry, exit now");
                    continue;
            }
        }while (1);
}

