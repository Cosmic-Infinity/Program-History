/*
we want to store a big binary counter in an array A.
 All the entries start at 0 and at each step we will be simply incrementing the counter.
  Let’s say our cost model is: whenever we increment the counter,
  we pay 1 for every bit we need to flip.
  Now we not only wish to increment a counter but also to reset it to 0
   (i.e., make all bits in it 0). Counting the time to examine or modify a bit as θ(1)
   show how to implement a counter as an array of bits so that any sequence of n
   INCREMENT and RESET operations takes O(n) time on an initially zero counter.
   (Hint: Keep a pointer to the high-order 1.)
Example:  A binary counter with 5 bits.
Bit 4	Bit 3	Bit 2	Bit 1	Bit 0	Operation	Cost
0       0	    0	    0	    0	    Initial	    0
0	    0	    0	    0	    1	    Increment	1
0	    0	    0	    1	    0	    Increment	2
0	    0	    0	    0	    0	    Reset	    3
0	    0	    0	    0	    1	    Increment	4
0	    0	    0	    0	    0	    Reset	    5

*/
#include <stdio.h>
#include <stdlib.h>

#define MAX_BITS 16  // Assuming 16 bits is sufficient for demonstration

int A[MAX_BITS];
int high = -1;
long long total_cost = 0;

// Function to increment the counter
void increment() {
    if (high == -1) {
        // Counter is 0, set least significant bit
        A[0] = 1;
        high = 0;
        total_cost += 1;
    } else {
        // Flip the current high bit to 0 and set the next bit to 1
        A[high] = 0;
        high++;
        if (high < MAX_BITS) {
            A[high] = 1;
        } else {
            // Overflow, but for simplicity, assume no overflow
            printf("Overflow!\n");
            return;
        }
        total_cost += 2;
    }
}

// Function to reset the counter to 0
void reset() {
    if (high != -1) {
        A[high] = 0;
        high = -1;
        total_cost += 1;
    }
}

// Function to print the current state of the counter
void print_counter() {
    printf("Counter: ");
    for (int i = MAX_BITS - 1; i >= 0; i--) {
        printf("%d", A[i]);
    }
    printf(" | High: %d | Total Cost: %lld\n", high, total_cost);
}

int main() {
    // Initialize array to 0
    for (int i = 0; i < MAX_BITS; i++) {
        A[i] = 0;
    }

    printf("Initial state:\n");
    print_counter();

    // Perform operations as in the example
    increment();
    print_counter();

    increment();
    print_counter();

    reset();
    print_counter();

    increment();
    print_counter();

    reset();
    print_counter();

    return 0;
}