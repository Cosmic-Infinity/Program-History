/*
Aim of the program: Write a program to implement the matrix chain multiplication problem using M-table & S-table
to find optimal parenthesization of a matrix-chain product. Print the number of scalar multiplications required for the given input.
Note: Dimensions of the matrices can be inputted as row and column values. Validate the dimension compatibility.
Input:
Enter number of matrices: 4
Enter row and col size of A1: 30  35
Enter row and col size of A2: 35  15
Enter row and col size of A3: 15  5
Enter row and col size of A4: 5  10
*/

#include <limits.h>
#include <stdio.h>

#define MAX_MATRICES 50

int m[MAX_MATRICES][MAX_MATRICES];
int s[MAX_MATRICES][MAX_MATRICES];

void print_optimal_parens(int i, int j) {
    if (i == j) {
        printf("A%d", i);
    } else {
        printf("(");
        print_optimal_parens(i, s[i][j]);
        print_optimal_parens(s[i][j] + 1, j);
        printf(")");
    }
}

void matrix_chain_order(int p[], int n) {
    int i, j, k, l, q;

    for (i = 1; i <= n; i++) {
        m[i][i] = 0;
    }

    for (l = 2; l <= n; l++) {
        for (i = 1; i <= n - l + 1; i++) {
            j = i + l - 1;
            m[i][j] = INT_MAX;
            for (k = i; k <= j - 1; k++) {
                q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (q < m[i][j]) {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }
}

int main() {
    int n;
    printf("Enter number of matrices: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX_MATRICES) {
        printf("Invalid number of matrices.\n");
        return 1;
    }

    int p[MAX_MATRICES + 1];
    int r, c, prev_c;

    for (int i = 0; i < n; i++) {
        printf("Enter row and col size of A%d: ", i + 1);
        scanf("%d %d", &r, &c);

        if (i == 0) {
            p[i] = r;
            p[i + 1] = c;
            prev_c = c;
        } else {
            if (r != prev_c) {
                printf("Error: Incompatible dimensions. Column of A%d must match row of A%d.\n", i, i + 1);
                return 1;
            }
            p[i + 1] = c;
            prev_c = c;
        }
    }

    matrix_chain_order(p, n);

    printf("\nM-table:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (j >= i) {
                printf("\t%d", m[i][j]);
            } else {
                printf("\t");
            }
        }
        printf("\n");
    }

    printf("\nS-table:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (j > i) {
                printf("\t%d", s[i][j]);
            } else {
                printf("\t");
            }
        }
        printf("\n");
    }

    printf("\nMinimum number of multiplications: %d\n", m[1][n]);
    printf("Optimal brackets: ");
    print_optimal_parens(1, n);
    printf("\n");

    return 0;
}