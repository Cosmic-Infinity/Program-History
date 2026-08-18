/*
10.2 We represent integers as the sum of Fibonacci numbers. In other words, instead of an array of bits,
we keep an array of fits, where the ith least significant fit indicates
whether the sum includes the ith Fibonacci number Fi.
For example, the fitstring 101110 represents the number
 F6 + F4 + F3 + F2 = 8 + 3 + 2 + 1 = 14.
 Write a program to increment and decrement a single fitstring in constant amortized time.
[Hint: Most numbers can be represented by more than one fitstring]
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 64

long long fib[MAX_LEN];

void init_fib() {
    fib[0] = 1;
    fib[1] = 1;
    for (int i = 2; i < MAX_LEN; i++) fib[i] = fib[i - 1] + fib[i - 2];
}

long long get_number(char* s, int len) {
    long long num = 0;
    for (int i = 0; i < len; i++)
        if (s[i] == '1') num += fib[i];
    return num;
}

int get_fitstring(long long num, char* s) {
    if (num == 0) {
        s[0] = '0';
        return 1;
    }
    int i = 0;
    while (fib[i] <= num) i++;
    i--;
    int len = i + 1;
    for (int j = i; j >= 0; j--) {
        if (fib[j] <= num) {
            s[j] = '1';
            num -= fib[j];
        } else {
            s[j] = '0';
        }
    }
    return len;
}

void increment(char* s, int* len) {
    long long num = get_number(s, *len);
    num++;
    *len = get_fitstring(num, s);
}

void decrement(char* s, int* len) {
    long long num = get_number(s, *len);
    if (num == 0) {
        // cannot decrement
        return;
    }
    num--;
    *len = get_fitstring(num, s);
}

int main() {
    init_fib();
    char s[MAX_LEN];
    int len;
    // example
    strcpy(s, "101110");
    len = 6;
    printf("Original: %s\n", s);
    increment(s, &len);
    printf("Increment: %s\n", s);
    decrement(s, &len);
    printf("Decrement: %s\n", s);
    return 0;
}
