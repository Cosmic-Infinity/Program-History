/*
Write a connection oriented client and server program in C using command line arguments.
At server side pass port number(to whom the server will bind to) in the commandline.
At client side pass IP address and port number of server (to whom the client will connect to) as commandline arguemnt.
carry out these tasks.

After establishing of connection print the IP address and port number of the client to whom the server is connected now.
Then exchange messages
After exchange is over the client sends a 'close' message to close the connection.
*/

#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <server_ip> <server_port>\n", argv[0]);
        return -1;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed\n");
        return -1;
    } else
        printf("Socket created successfully\n");

    struct sockaddr_in server_addr;  // server details
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(argv[2]));
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    int connected = connect(sockfd, (const struct sockaddr *)&server_addr, sizeof(server_addr));
    if (connected < 0) {
        printf("Connection failed to server\n");
        return -1;
    } else
        printf("Connected to server successfully\n");

    while (1) {
        char s_buf[100] = "Sender says Hello";  // dummy text
        printf("Enter message to send: ");
        fgets(s_buf, sizeof(s_buf), stdin);  // boilerplate to take input. use sacnf() at your own risk
        s_buf[strcspn(s_buf, "\n")] = 0;

        int snd_size = send(sockfd, s_buf, sizeof(s_buf), 0);  // sending

        if (snd_size < 0) {
            printf("Send failed\n");
            return -1;
        } else {
            if (s_buf[0] == 'q' && s_buf[1] == '\0')  // quit command sent. will quit after forwarding the same
            {
                printf("Quitting...\n");
                break;
            }
            printf("WAIT\n");  // taking turns for waiting
        }

        char r_buf[100];                                        // receiver buffer empty
        int recv_size = recv(sockfd, r_buf, sizeof(r_buf), 0);  // received
        if (recv_size < 0) {
            printf("Receive failed\n");
            return -1;
        } else {
            printf("Received: %s\n", r_buf);
        }
    }

    shutdown(sockfd, 2);
    printf("Session ended\n");
    return 0;
}