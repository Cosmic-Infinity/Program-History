// UDP chat. Receiver

#include <netinet/ip.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>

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
    process_addr.sin_port = 5001;
    process_addr.sin_addr.s_addr = INADDR_ANY;

    int bound = bind(sockfd, (const struct sockaddr *)&process_addr, sizeof(process_addr));  // binding own socket to 5001
    if (bound < 0) {
        printf("Binding failed\n");
        return -1;
    } else
        printf("Bound Successfully\n");

    printf("Waiting for message...\n");
    char r_buf[100];
    struct sockaddr_in sender_sock;  // to hold details of sender process
    int len = sizeof(sender_sock);
    while (1) {
        int recv_size = recvfrom(sockfd, r_buf, sizeof(r_buf), 0, (struct sockaddr *)(&sender_sock), &len);  // receiving
        if (recv_size < 0) {
            printf("Receive failed\n");
            return -1;
        } else {
            printf("Received: %s\n", r_buf);
            if (r_buf[0] == 'q' && r_buf[1] == '\0')  // quit command received. quitting
            {
                printf("Quitting...\n");
                break;
            }
        }

        struct sockaddr_in recv_sock;  // holding sender details
        recv_sock.sin_family = AF_INET;
        recv_sock.sin_port = sender_sock.sin_port;  // we now know the sender now
        recv_sock.sin_addr.s_addr = INADDR_ANY;     // auto assign your devices ip in uint32 format. if on same device

        char s_buf[100] = "Receiver says Hi";  // dummy text
        printf("Enter message to send: ");
        fgets(s_buf, sizeof(s_buf), stdin);  // boilerplate to take input. use sacnf() at your own risk
        s_buf[strcspn(s_buf, "\n")] = 0;

        int snd_size = sendto(sockfd, s_buf, sizeof(s_buf), 0, (const struct sockaddr *)(&recv_sock), sizeof(recv_sock));  // sending

        if (snd_size < 0) {
            printf("Send failed\n");
            return -1;
        } else {
            printf("WAIT\n");
            if (s_buf[0] == 'q' && s_buf[1] == '\0')  // quit command detected
            {
                printf("Quitting...\n");
                break;  // Exit if no more data is received
            }
        }
    }

    shutdown(sockfd, 2);
    printf("Session ended\n");
    return 0;
}