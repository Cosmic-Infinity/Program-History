
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int ret = fork();
    if (ret == 0) {
        printf("Child Process: %p\n", (void*)&arr);
        arr[0] = 10;  // Modify the array in child process
        printf("Child(after): %p\n", (void*)&arr);
    } else {
        printf("Parent (before): %p\n", (void*)&arr);
        sleep(1);  // Ensure child runs first
        printf("Parent (after): %p\n", (void*)&arr);
    }
    return 0;
}