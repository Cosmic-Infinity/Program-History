#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
    int listen_fd;
    struct sockaddr_in myaddress;
    fd_set all_fd, read_fds;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) return printf("Socket failed"), -1;

    myaddress.sin_family = AF_INET;
    myaddress.sin_addr.s_addr = INADDR_ANY;
    myaddress.sin_port = htons(5000);

    bind(listen_fd, (struct sockaddr*)&myaddress, sizeof(myaddress));
    listen(listen_fd, 1);

    printf("Server listening on port %d...\n", 5000);

    FD_ZERO(&all_fd);  // Initialize fd_set
    FD_SET(listen_fd, &all_fd);
    int maxfd = listen_fd + 1, data_fd = -1;  // No client yet
    char buffer[100];
    while (1) {
        read_fds = all_fd;  // Keep a copy since select modifies it

        int ret = select(maxfd, &read_fds, NULL, NULL, NULL);

        if (ret < 0) {
            printf("Select error");
            continue;
        }

        if (FD_ISSET(listen_fd, &read_fds)) {  // if listen_fd is ready (new connection)
            int addrlen = sizeof(myaddress);
            data_fd = accept(listen_fd, (struct sockaddr*)&myaddress, (socklen_t*)&addrlen);

            printf("Client connected! IP: %s\n", inet_ntoa(myaddress.sin_addr));

            FD_SET(data_fd, &all_fd);  // Add client to master set
            if (data_fd > maxfd - 1)
                maxfd = data_fd + 1;
        }

        if (data_fd > 0 && FD_ISSET(data_fd, &read_fds)) {  // if data_fd is ready (client sent message)
            memset(buffer, 0, 100);
            int valread = recv(data_fd, buffer, 100, 0);

            if (valread <= 0) {
                printf("Receive failed\n");
                close(data_fd);
                FD_CLR(data_fd, &all_fd);  // Remove from master set
                data_fd = -1;
            } else {
                printf("Received: %s", buffer);
                if (strncmp(buffer, "exit", 4) == 0) {
                    printf("Closing connection...\n");
                    break;
                }
                send(data_fd, buffer, strlen(buffer), 0);
                printf("Echoed back to client\n\n");
            }
        }
    }

    close(listen_fd);
    return 0;
}
