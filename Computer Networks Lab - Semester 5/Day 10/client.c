#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[100] = {0};
    char message[100];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        return printf("Socket creation failed\n"), -1;
    printf("Socket created successfully\n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(5000);

    // Connect to server
    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection failed\n");
        return -1;
    }

    printf("Connected to server!\n");
    printf("Type messages to send (type 'exit' to quit):\n\n");

    while (1) {
        printf("Sent: ");
        fgets(message, 100, stdin);

        // Check for exit command
        if (strncmp(message, "exit", 4) == 0) {
            send(sock, message, strlen(message), 0);
            printf("Closing connection...\n");
            break;
        }

        // Send message to server
        send(sock, message, strlen(message), 0);

        // Receive echo from server
        memset(buffer, 0, 100);
        int valread = read(sock, buffer, 100);

        if (valread > 0) {
            printf("Server: %s\n", buffer);
        } else {
            printf("Server disconnected\n");
            break;
        }
    }

    close(sock);
    return 0;
}
