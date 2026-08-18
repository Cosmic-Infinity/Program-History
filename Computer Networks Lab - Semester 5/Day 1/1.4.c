/*
4. Write a C program to enter a number and store the number
 across the following structure and print the content of each member of the structure.
Then aggregate each member of the structure to form the original number and print and print the same.

struct pkt{
	char ch1; //LSB
	char ch2[2];
	char ch3; //MSB
}
*/

#include <stdio.h>

typedef struct PKT{
	char ch1; //LSB
	char ch2[2];
	char ch3; //MSB
} pkt;

int main()
{
    int num = 258; //initial number

    pkt p;
    char *ptr = (char *)&num;

    p.ch1 = *ptr; // LSB
    p.ch2[0] = *(ptr + 1);
    p.ch2[1] = *(ptr + 2);
    p.ch3 = *(ptr + 3); // MSB

    printf("Contents of structure:\n");
    printf("ch1 (LSB): %d\n", p.ch1);
    printf("ch2[0]: %d\n", p.ch2[0]);
    printf("ch2[1]: %d\n", p.ch2[1]);
    printf("ch3 (MSB): %d\n", p.ch3);
    
    //recreating the original number
    int rec = (p.ch3 << 24) | (p.ch2[1] << 16) | (p.ch2[0] << 8) | p.ch1;
    printf("Original number was: %d\n", rec);


    return 0;
}