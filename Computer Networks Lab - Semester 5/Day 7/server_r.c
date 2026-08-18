#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed\n");
        return -1;
    } else
        printf("Socket created successfully\n");

    struct sockaddr_in process_addr;  // own socket
    process_addr.sin_family = AF_INET;
    process_addr.sin_port = htons(12345);  // bind to this port specifically
    process_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int bound = bind(sockfd, (const struct sockaddr*)&process_addr, sizeof(process_addr));  // binding own socket to command line port. necessary for server/receiver
    if (bound < 0) {
        printf("Binding failed\n");
        return -1;
    } else
        printf("Bound Successfully\n");

    printf("Server ON at %s:%d.\n Waiting for message...\n", inet_ntoa(process_addr.sin_addr), ntohs(process_addr.sin_port));

    char r_buf[100];
    if (listen(sockfd, 5) == 0)  // listening for incoming connections. backlog of 5 for example
        printf("Listening...");
    else {
        printf("Listening failed!");
        return -1;
    }
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = 0;
    client_sock = accept(sockfd, (struct sockaddr*)&client_addr, &client_addr_len);  // accepting incoming connection
    if (client_sock < 0) {
        printf("Accept failed\n");
        return -1;
    }

    printf("Connected client:%s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    system("ls > dir.txt");  // ran ls on server current directory
    FILE* fp = fopen("dir.txt", "r");
    if (fp == NULL) {
        printf("Failed to open dir.txt\n");
        return -1;
    }
    printf("Created file\n");

    // Send the directory listing first
    char s_buf[100];
    int read_size = 0;
    while ((read_size = fread(s_buf, sizeof(char), sizeof(s_buf), fp)) > 0) {
        if (send(client_sock, s_buf, read_size, 0) < 0) {
            printf("Send failed\n");
            fclose(fp);
            return -1;
        }
    }
    fclose(fp);

    // Send EOF indicator for the directory list
    sleep(1);  // Give client time to process
    s_buf[0] = 1;
    s_buf[1] = 1;
    s_buf[2] = 1;
    s_buf[3] = 0;
    send(client_sock, s_buf, 4, 0);
    printf("Directory list sent.\n");

    // Now, wait for the client to request a file
    printf("Waiting for filename from client...\n");
    int recv_size = recv(client_sock, r_buf, sizeof(r_buf) - 1, 0);
    if (recv_size < 0) {
        printf("Receive failed. Exiting\n");
        return -1;
    }
    r_buf[recv_size] = '\0';  // Null-terminate the received filename
    printf("Client requested file: %s\n", r_buf);

    // Open and send the requested file
    fp = fopen(r_buf, "r");
    if (fp == NULL) {
        printf("Failed to open requested file: %s\n", r_buf);
        // might want to send an error message to the client here
    } else {
        printf("Sending file %s...\n", r_buf);
        while ((read_size = fread(s_buf, sizeof(char), sizeof(s_buf), fp)) > 0) {
            if (send(client_sock, s_buf, read_size, 0) < 0) {
                printf("Send failed\n");
                fclose(fp);
                return -1;
            }
        }
        fclose(fp);
    }

    // Send a final EOF indicator for the file transfer
    sleep(1);
    s_buf[0] = 1;
    s_buf[1] = 1;
    s_buf[2] = 1;
    s_buf[3] = 0;
    send(client_sock, s_buf, 4, 0);

    shutdown(sockfd, 2);
    printf("File sent. Server Offline\n");
    return 0;
}