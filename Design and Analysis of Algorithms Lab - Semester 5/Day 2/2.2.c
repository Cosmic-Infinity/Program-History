/*
2.3 Aim of the program: Write a program in C to find GCD of two numbers using recursion. Read
all pair of numbers from a file and store the result in a separate file.

Note: Source file name and destination file name taken from command line arguments. The source
file must contain at least 20 pairs of numbers.

Give the contents of the input disc file "inGcd.dat" as 8 12 20 45 30 80
Contents of the output disc file "outGcd.dat" as
The GCD of 8 and 12 is 4
The GCD of 20 and 45 is 5
The GCD of 30 and 80 is 10

Terminal Input:
$gcc lab2q2.c -o lab2q2
$./lab2q2 inGcd.dat outGcd.dat

Output: Display the gcd stored in the output file outGcd.dat
*/

#include <stdio.h>
#include <stdlib.h>

int gcd(int, int);
int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("use format: $ filename <source_file> <destination_file>\n");
        return 1;
    }
    FILE *src = fopen(argv[1], "r");
    FILE *dst = fopen(argv[2], "w+");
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
    int num1 = 0, num2 = 0;
    while (fscanf(src, "%d %d", &num1, &num2) != EOF)
    {
        int gcdn = gcd(num1, num2);
        fprintf(dst, "The GCD of %d and %d is %d\n", num1, num2, gcdn);
    }

    char s[100];
    rewind(dst); // reset file pointer to the beginning
    while (fscanf(dst, "%[^\n] ", s) != EOF)
        printf("%s\n", s);

    fclose(src);
    fclose(dst);
    return 0;
}

int gcd(int a, int b)
{
    if (b == 0)
        return a;
    return gcd(b, a % b);
}