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

    struct sockaddr_in server_addr;  // server details
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int connected = connect(sockfd, (const struct sockaddr*)&server_addr, sizeof(server_addr));
    if (connected < 0) {
        printf("Connection failed to server\n");
        return -1;
    } else
        printf("Connected to server successfully\n");

    // Receive the directory listing from the server
    printf("Receiving directory listing...\n");
    FILE* fp = fopen("c_dir.txt", "w");
    if (fp == NULL) {
        printf("Failed to open c_dir.txt\n");
        return -1;
    }

    char r_buf[100];
    int recv_size = 0;
    while ((recv_size = recv(sockfd, r_buf, sizeof(r_buf), 0)) > 0) {
        if (recv_size == 4 && r_buf[0] == 1 && r_buf[1] == 1 && r_buf[2] == 1 && r_buf[3] == 0) {
            break;  // EOF for directory list
        }
        fwrite(r_buf, sizeof(char), recv_size, fp);
    }
    fclose(fp);
    printf("Directory listing received. Available files:\n");

    // Display the received directory listing
    system("cat c_dir.txt");

    // Prompt user for a filename and send it to the server
    char s_buf[100];
    printf("\nEnter the filename to download: ");
    fgets(s_buf, sizeof(s_buf), stdin);
    s_buf[strcspn(s_buf, "\n")] = 0;  // Remove trailing newline

    if (send(sockfd, s_buf, strlen(s_buf), 0) < 0) {
        printf("Send failed\n");
        return -1;
    }

    // Create the new filename in "c_filename" format
    char new_filename[102];
    sprintf(new_filename, "c_%s", s_buf);

    // Open a new file to save the incoming file content
    fp = fopen(new_filename, "w");
    if (fp == NULL) {
        printf("Failed to create file %s\n", new_filename);
        return -1;
    }
    printf("Receiving file %s and saving as %s...\n", s_buf, new_filename);

    // Receive the requested file content
    while ((recv_size = recv(sockfd, r_buf, sizeof(r_buf), 0)) > 0) {
        if (recv_size == 4 && r_buf[0] == 1 && r_buf[1] == 1 && r_buf[2] == 1 && r_buf[3] == 0) {
            break;  // EOF for file transfer
        }
        fwrite(r_buf, sizeof(char), recv_size, fp);
    }
    fclose(fp);
    printf("File received successfully.\n");

    shutdown(sockfd, 2);
    printf("Session ended\n");
    return 0;
}