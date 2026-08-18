/*
2.1 Aim of the program: Write a program in C to convert the first 'n' decimal numbers of a disc
file to binary using recursion. Store the binary value in a separate disc file.

Note: Read the value of 'n', source file name and destination file name from command line
arguments. Display the decimal numbers and their equivalent binary numbers from the output file.

Give the contents of the input disc file "inDec.dat" as
30 75 2564 ...
Contents of the output disc file "outBin.dat" as
The binary equivalent of 30 is 0000000000011110
The binary equivalent of 75 is 0000000001001011
The binary equivalent of 2564 is 0000101000000100

Terminal Input:
$gcc lab2q1.c -o lab2q1
$./lab2q1 150 inDec.dat outBin.dat

Output: Content of the first 'n' decimal and their equivalent binary numbers
*/

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("use format: $ filename <n> <source_file> <destination_file>\n");
        return 1;
    }
    int n = atoi(argv[1]);
    FILE *src = fopen(argv[2], "r");
    FILE *dst = fopen(argv[3], "w");
    if (src == NULL)
    {
        printf("Source file not found\n");
        return 1;
    }
    if (dst == NULL)
    {
        printf("Destination file not found\n");
        return 1;
    }
    int num = 0, count = 0;
    while (fscanf(src, "%d", &num) == 1 && count < n)
    {
        char bin[17];
        bin[16] = '\0';
        int tmp = num;
        for (int i = 15; i >= 0; i--)
        {
            bin[i] = tmp % 2 + '0';
            tmp /= 2;
        }
        fprintf(dst, "The binary equivalent of %d is %s\n", num, bin);
        count++;
    }
    fclose(src);
    fclose(dst);
    return 0;
}