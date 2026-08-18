/*
3. Write a C program to extract each byte from a given number 
and store them in separate character variables
and print the contents of those variables.
*/

#include <stdio.h>


int main()
{
    int num = 258; //initial number
    char *ptr = (char *)&num;

    char ch1 = *ptr; // LSB
    char ch2 = *(ptr + 1);
    char ch3 = *(ptr + 2);
    char ch4 = *(ptr + 3); // MSB

    printf("Contents of structure:\n");
    printf("ch1 (LSB): %d\n", ch1);
    printf("ch2: %d\n", ch2);
    printf("ch3: %d\n", ch3);
    printf("ch4 (MSB): %d\n", ch4);

    return 0;
}