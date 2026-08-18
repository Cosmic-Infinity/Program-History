/*
1.5 Let A be n*n square matrix array. WAP by using appropriate user defined functions for
the following:

a) Find the number of nonzero elements in A
b) Find the sum of the elements above the leading diagonal.
c) Display the elements below the minor diagonal.
d) Find the product of the diagonal elements.
*/

#include <stdio.h>

int main()
{
    int a[3][3] = {{1, 2, 3}, {0, 5, 6}, {7, 8, 9}};
    int n = 3;
    int nonzero = 0;
    int above_diagonal = 0;
    int product_diagonal = 1;

    printf("Matrix:\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%d ", a[i][j]);
            if (a[i][j] != 0)
                nonzero++;

            if (i < j)
                above_diagonal += a[i][j];

            if (i == j)
                product_diagonal *= a[i][j];
        }
        printf("\n");
    }
    printf("Number of nonzero elements: %d\n", nonzero);
    printf("Sum of elements above the leading diagonal: %d\n", above_diagonal);
    printf("Product of diagonal elements: %d\n", product_diagonal);
    printf("Elements below the minor diagonal:");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i > n - j - 1)
                printf("%d ", a[i][j]);
        }
        printf("\n");
    }
    return 0;
}