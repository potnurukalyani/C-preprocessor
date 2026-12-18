#include <stdio.h>
#include <stdlib.h>

// Simple Macros
#define PI 3.14
#define MAX_SIZE 100
#define GREETING "Hello"

// Function-like Macros
#define SQUARE(x) ((x)*(x))
#define CUBE(x) ((x)*(x)*(x))
#define DOUBLE(x) ((x)+(x))

/* This is a
   multi-line comment
   It should be removed */

// Single line comment - should also be removed

int main()
{
    int radius = 5;
    int side = 4;
    int num = 3;

    // Calculate area of circle
    float circle_area = PI * SQUARE(radius);

    // Calculate area of square
    int square_area = SQUARE(side);

    // Calculate volume of cube
    int volume = CUBE(side);

    // Double the number
    int double_num = DOUBLE(num);

    int arr[MAX_SIZE];

    printf("Circle Area = %f\n", circle_area);
    printf("Square Area = %d\n", square_area);
    printf("Cube Volume = %d\n", volume);
    printf("Double Number = %d\n", double_num);
    printf("Array Size = %d\n", MAX_SIZE);
    printf("%s\n", GREETING);

    return 0;
}
