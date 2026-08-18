/*
5. Write a C program to check whether the Host machine is in Little Endian or Big endian.
Enter a number, print the contents of each byte location and convert the endianness of the same,
i.e. Little endian to Big-Endian and vice versa.
*/

#include <stdio.h>

int main() {
    int num = 258;  // initial number

    // extracted bytes using bitwise operations
    int LSB = num & 0x000000FF;
    int nLSB = (num >> 8) & 0x000000FF;
    int nnLSB = (num >> 16) & 0x000000FF;
    int MSB = (num >> 24) & 0x000000FF;
    /* //OR
    int LSB = num & 0x000000FF;
    int nLSB = (num & 0x0000FF00)>>8;
    int nnLSB = (num & 0x00FF0000)>>16;
    int MSB = (num & 0xFF000000)>>24;
    */

    printf("Bitwise values extracted [LHS = LSB]%d%d%d%d\n", LSB, nLSB, nnLSB, MSB);

    // extracted the same number using memory pointer arithmetic
    char* ptr = (char*)&num;
    int cLSB = *ptr;
    ptr++;
    int cnLSB = *ptr;
    ptr++;
    int cnnLSB = *ptr;
    ptr++;
    int cMSB = *ptr;
    printf("Values extracted from memory [LHS = LSB]%d%d%d%d\n", cLSB, cnLSB, cnnLSB, cMSB);
    // checked endianness
    if (cLSB == LSB && cnLSB == nLSB && cnnLSB == nnLSB && cMSB == MSB)
        printf("Little Endian Host\n");
    else
        printf("Big Endian Host\n");

    // swapping endianness in memory as we sweep backwards using the charcter pointer
    *ptr = cLSB;
    ptr--;
    *ptr = cnLSB;
    ptr--;
    *ptr = cnnLSB;
    ptr--;
    *ptr = cMSB;
    printf("Endianness Swapped in memory:\n");
    // varifying the swapped values
    cLSB = *ptr;
    ptr++;
    cnLSB = *ptr;
    ptr++;
    cnnLSB = *ptr;
    ptr++;
    cMSB = *ptr;
    printf("Swapped values: %d%d%d%d\n", cLSB, cnLSB, cnnLSB, cMSB);

    printf("Reading back original number:");  // verifying the original number has changed after swapping endianness
    printf("%d\n", num);

    return 0;
}