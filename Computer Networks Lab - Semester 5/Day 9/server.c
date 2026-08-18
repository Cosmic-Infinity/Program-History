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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <port_no.>\n", argv[0]);
        return -1;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed\n");
        return -1;
    } else
        printf("Socket created successfully\n");

    struct sockaddr_in process_addr;  // own socket
    process_addr.sin_family = AF_INET;
    process_addr.sin_port = htons(atoi(argv[1]));  // bind to this port specifically
    process_addr.sin_addr.s_addr = INADDR_ANY;     // Bind to any available interface

    int bound = bind(sockfd, (const struct sockaddr*)&process_addr, sizeof(process_addr));  // binding own socket to command line port. necessary for server/receiver
    if (bound < 0) {
        printf("Binding failed\n");
        return -1;
    } else
        printf("Bound Successfully\n");

    printf("Server ON. Waiting for connections...\n");

    if (listen(sockfd, 10) < 0) {  // listening for incoming connections. backlog of 10 for example
        printf("Listening failed!\n");
        return -1;
    }
    printf("Listening...\n");

    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = 0;
    while (1) {
        client_sock = accept(sockfd, (struct sockaddr*)&client_addr, &client_addr_len);  // accepting incoming connection. parent
        if (client_sock < 0) {
            printf("Accept failed\n");
            continue;  // Don't kill server on one failed accept
        }

        int ret = fork();

        if (ret == 0) {
            // CHILD PROCESS
            close(sockfd);  // Child doesn't need the listener socket.
            printf("Connected to client: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
            char r_buf[100];
            char s_buf[100];

            while (1) {
                memset(r_buf, 0, sizeof(r_buf));
                int recv_size = recv(client_sock, r_buf, sizeof(r_buf) - 1, 0);

                if (recv_size <= 0) {
                    if (recv_size == 0) {
                        printf("Client %s:%d disconnected.\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                    } else {
                        printf("Receive failed\n");
                    }
                    break;  // Exit loop on error or disconnect
                }

                r_buf[recv_size] = '\0';  // Null-terminate the received data

                if (strcmp(r_buf, "close") == 0) {
                    printf("Close command received. Closing connection to %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                    break;
                }
                printf("Received from %s:%d: %s\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), r_buf);

                printf("Enter message to send to %s:%d: ", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                fgets(s_buf, sizeof(s_buf), stdin);
                s_buf[strcspn(s_buf, "\n")] = 0;

                if (send(client_sock, s_buf, strlen(s_buf), 0) < 0) {
                    printf("Send failed\n");
                    break;
                }
            }
            close(client_sock);  // Close the socket for this specific client
            exit(0);             // IMPORTANT: Terminate the child process
        } else if (ret < 0) {
            printf("Fork failed\n");
            close(client_sock);
            continue;
        }
        close(client_sock);  // Parent closes its copy of the client socket and loops back to accept()
    }

    close(sockfd);  // This is unreachable in an infinite loop server
    printf("Server Offline\n");
    return 0;
}