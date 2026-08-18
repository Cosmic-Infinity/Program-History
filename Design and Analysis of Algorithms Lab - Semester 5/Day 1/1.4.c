// 1.4 Write a program that takes three variable (a, b, c) as separate parameters and rotates the
// values stored so that value a goes to be, b, b to c and c to a by using SWAP(x,y)
// function that swaps/exchanges the numbers x & y.

#include <stdio.h>

void swap(int *x, int *y);

int main()
{
    int a, b, c;
    printf("Enter three integers (a, b, c): ");
    scanf("%d %d %d", &a, &b, &c);
    printf("Before rotation: a = %d, b = %d, c = %d\n", a, b, c);
    swap(&a, &b);
    swap(&b, &c);
    swap(&c, &a);
    swap(&a, &b);
    printf("After rotation: a = %d, b = %d, c = %d\n", a, b, c);

    return 0;
}

void swap(int *x, int *y)
{
    int temp = *x;
    *x = *y;
    *y = temp;
}