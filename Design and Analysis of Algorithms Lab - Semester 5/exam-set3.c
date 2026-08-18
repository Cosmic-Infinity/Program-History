
/*
Two arrays are give, x of size m with elements in descending order and y of size n with elements in ascending order.
Merge them into a single array z in ascending order, with time complexity O(nlogm)
*/

// better time complexity than O(nlogm) -> O(m+n)

#include <stdio.h>

int main() {
    int x[] = {9, 7, 5, 3, 1};
    int y[] = {-13, -8, -3, -2, 0, 1, 2, 4, 6, 8, 10};
    int m = 5, n = 11;
    int lenz = m + n;
    int z[lenz];

    int px = m - 1, py = 0;

    for (int i = 0; i < lenz; i++) {
        if (px > -1 && py < n) {
            if (x[px] <= y[py])
                z[i] = x[px--];
            else
                z[i] = y[py++];
        } else {
            if (px > -1) {
                z[i] = x[px--];
            } else {
                z[i] = y[py++];
            }
        }
    }

    for (int i = 0; i < lenz; i++) {
        printf("%d ", z[i]);
    }
}