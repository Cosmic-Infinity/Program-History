#include <netinet/ip.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#define MTU 10
typedef struct {
    char data[100];
    int mf, off;
} frag_t;
int search(frag_t* f, int o) {
    for (int i = 0; i < 100; i++)
        if (f[i].off == o) return i;
    return -1;
}
int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0) {
        printf("Socket creation failed\n");
        return -1;
    }
    printf("Socket created successfully\n");
    struct sockaddr_in a = {AF_INET, htons(5001), INADDR_ANY}, snd;
    if (bind(s, (struct sockaddr*)&a, sizeof(a)) < 0) {
        printf("Binding failed\n");
        return -1;
    }
    printf("Bound Successfully\n");
    printf("Waiting for message...\n");
    frag_t f[100];
    int len = sizeof(snd);
    if (recvfrom(s, f, sizeof(f), 0, (struct sockaddr*)&snd, &len) < 0) {
        printf("Receive failed\n");
        return -1;
    }
    printf("Received fragment array successfully\n");
    printf("Simulating reassembly...\n");
    int o = 0, i;
    for (i = 0; i < 100; i++) {
        int idx = search(f, o);
        printf("\nFragment: %d || Offset: %d\n", f[idx].off / MTU, f[idx].off);
        printf("%s", f[idx].data);
        if (!f[idx].mf) break;
        o += MTU;
    }
    printf("\n");
    shutdown(s, 2);
    printf("Session ended\n");
    return 0;
}