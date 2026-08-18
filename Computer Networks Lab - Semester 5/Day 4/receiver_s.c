
#include <netinet/ip.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed\n");
        return -1;
    } else
        printf("Socket created successfully\n");

    struct sockaddr_in process_addr;  // own socket
    process_addr.sin_family = AF_INET;
    process_addr.sin_port = 5001;
    process_addr.sin_addr.s_addr = INADDR_ANY;

    int bound = bind(sockfd, (const struct sockaddr *)&process_addr, sizeof(process_addr));  // binding own socket to 5001. necessary for server/receiver
    if (bound < 0) {
        printf("Binding failed\n");
        return -1;
    } else
        printf("Bound Successfully\n");

    printf("Server ON. Waiting for message...\n");

    char r_buf[100];
    listen(sockfd, 5);  // listening for incoming connections. backlog of 5 for example
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);  // accepting incoming connection
    // int len = sizeof(client_addr);

    while (1) {
        int recv_size = recv(client_sock, r_buf, sizeof(r_buf), 0);  // receiving
        if (recv_size < 0) {
            printf("Receive failed. Exiting\n");
            return -1;
        } else {
            if (r_buf[0] == 'q' && r_buf[1] == '\0')  // quit command received. quitting
            {
                printf("Quitting...\n");
                break;
            }
            printf("Received: %s\n", r_buf);
        }

        char s_buf[100] = "Receiver says Hi";  // dummy text
        printf("Enter message to send: ");
        fgets(s_buf, sizeof(s_buf), stdin);  // boilerplate to take input. use sacnf() at your own risk
        s_buf[strcspn(s_buf, "\n")] = 0;

        int snd_size = send(client_sock, s_buf, sizeof(s_buf), 0);  // sending

        if (snd_size < 0) {
            printf("Send failed\n");
            return -1;
        } else {
            if (s_buf[0] == 'q' && s_buf[1] == '\0')  // quit command detected
            {
                printf("Quitting...\n");
                break;  // Exit if no more data is received
            }
            printf("WAIT\n");
        }
    }

    shutdown(sockfd, 2);
    printf("Session ended\n");
    return 0;
}