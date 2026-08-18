// UDP chat. Sender

#include <netinet/ip.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>

#define MTU 10

typedef struct fragments {
    char fragments[100];
    int MF;
    int offset;
} fragment;

int main() {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed\n");
        return -1;
    } else {
        printf("Socket created successfully\n");
    }
    struct sockaddr_in process_addr;  // own socket
    process_addr.sin_family = AF_INET;
    process_addr.sin_port = htons(5000);
    process_addr.sin_addr.s_addr = INADDR_ANY;

    int bound = bind(sockfd, (const struct sockaddr*)&process_addr, sizeof(process_addr));  // binding own socket to 5000
    if (bound < 0) {
        printf("Binding failed\n");
        return -1;
    } else
        printf("Bound Successfully\n");

    struct sockaddr_in recv_sock;  // receiver socket details
    recv_sock.sin_family = AF_INET;
    recv_sock.sin_port = htons(5001);        // port of the receiver process
    recv_sock.sin_addr.s_addr = INADDR_ANY;  // auto assign devices ip in uint32 format. if on same device

    char msg[100];
    printf("Enter message: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\n")] = 0;
    printf("Accepted message [max size 100]: %s\n", msg);
    fragment f[100];
    int f_count = 0;
    for (int i = 0; i < 100; i++) {                  // iterate through the message
        if (msg[i] == '\0') {                        // if end of message
            f[f_count].fragments[i % MTU] = msg[i];  // add null character to fragment
            f[f_count].MF = 0;                       // set MF to 0
            f[f_count].offset = f_count * MTU;       // set offset
            f_count++;                               // increment fragment count
            break;                                   // break fragment creation
        } else {
            f[f_count].fragments[i % MTU] = msg[i];  // if not end of message, add to fragment
            if (i % MTU == MTU - 1) {                // if fragment is full
                f[f_count].MF = 1;                   // set MF to 1
                f[f_count].offset = i - MTU + 1;     // set offset
                f_count++;                           // next fragment
            }
        }
    }

    for (int i = 0; i < f_count; i++) {  // print the fragments
        printf("Fragment %d: ", i);
        for (int j = 0; j < MTU; j++) {
            if (f[i].fragments[j] == '\0') break;
            printf("%c", f[i].fragments[j]);
        }
        printf(" || MF: %d || Offset: %d\n", f[i].MF, f[i].offset);
    }

    int snd_size = sendto(sockfd, f, sizeof(f), 0, (const struct sockaddr*)(&recv_sock), sizeof(recv_sock));  // sending

    if (snd_size < 0) {
        printf("Send failed\n");
        return -1;
    } else {
        printf("Sent Fragment array successfully\n");
    }
    shutdown(sockfd, 2);
    printf("Session ended\n");
    return 0;
}