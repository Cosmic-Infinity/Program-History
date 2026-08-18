/*
8.2 Aim of the program: Write a program to find out the Longest Common Subsequence of two
given strings. Calculate length of the LCS.
*/

#include <stdio.h>
#include <string.h>

typedef struct node {
    int data;
    char dir;
} node;

int max(int a, int b) {
    return (a > b) ? a : b;
}

void main() {
    char x[20], y[20];
    printf("Enter the first string: ");
    fgets(x, 20, stdin);
    printf("Enter the second string: ");
    fgets(y, 20, stdin);
    x[strcspn(x, "\n")] = '\0';
    y[strcspn(y, "\n")] = '\0';
    int lx = strlen(x), ly = strlen(y);
    node dp[21][21];
    int i = 0, j = 0;
    for (; i <= lx; i++) {
        for (j = 0; j <= ly; j++) {
            if (i == 0 || j == 0) {
                dp[i][j].data = 0;
                dp[i][j].dir = '0';
            } else if (x[i - 1] == y[j - 1]) {
                dp[i][j].data = 1 + dp[i - 1][j - 1].data;
                dp[i][j].dir = 't';
            } else {
                dp[i][j].data = max(dp[i - 1][j].data, dp[i][j - 1].data);
                if (dp[i - 1][j].data > dp[i][j - 1].data) {
                    dp[i][j].dir = 'u';  // up
                } else {
                    dp[i][j].dir = 'l';  // left
                }
            }
        }
    }
    printf("Length of LCS : %d\n", dp[i - 1][j - 1].data);
    char lcs[20];
    int index = dp[i - 1][j - 1].data;
    lcs[index--] = '\0';
    i = lx, j = ly;
    while (i > 0 && j > 0) {
        if (dp[i][j].dir == 't') {
            lcs[index--] = x[i - 1];
            i--;
            j--;
        } else if (dp[i][j].dir == 'l') {
            j--;
        } else {
            i--;
        }
    }
    printf("LCS string : %s\n", lcs);
}