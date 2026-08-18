/*
Write a connection oriented client and server program in C using command line arguments. 
At server side pass port number(to whom the server will bind to) in the commandline.
At client side pass IP address and port number of server (to whom the client will connect to) as commandline arguemnt.
carry out these tasks.

After establishing of connection print the IP address and port number of the client to whom the server is connected now.
Then exchange messages
After exchange is over the client sends a 'close' message to close the connection.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    char c[] = "172.25.223.28"; // server IP address
    if (argc != 2)
    {
        printf("Usage: %s <port_no.>\n", argv[0]);
        return -1;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Socket creation failed\n");
        return -1;
    }
    else
        printf("Socket created successfully\n");

    struct sockaddr_in process_addr; //own socket
    process_addr.sin_family = AF_INET;
    process_addr.sin_port = htons(atoi(argv[1])); //bind to this port specifically
    process_addr.sin_addr.s_addr = inet_addr(c);

    int bound = bind(sockfd, (const struct sockaddr *)&process_addr, sizeof(process_addr)); //binding own socket to command line port. necessary for server/receiver
    if (bound < 0)
    {
        printf("Binding failed\n");
        return -1;
    }
    else
        printf("Bound Successfully\n");

    

    printf("Server ON at %s:%d.\n Waiting for message...\n", inet_ntoa(process_addr.sin_addr), ntohs(process_addr.sin_port));

    char r_buf[100];
    if (listen(sockfd, 5) == 0) //listening for incoming connections. backlog of 5 for example
        printf("Listening...");
    else{
        printf("Listening failed!");
        return -1;
    }
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = 0;
    while(1){
        client_sock = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);  //accepting incoming connection
        if(client_sock < 0)
        {
            printf("Accept failed\n");
            return -1;
        }

        printf("Connected client:%s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while(1)
        {
            int recv_size = recv(client_sock, r_buf, sizeof(r_buf), 0); //receiving
            if (recv_size < 0)
            {
                printf("Receive failed. Exiting\n");
                return -1;
            }
            else
            {
                if(r_buf[0] == 'q' && r_buf[1] == '\0') //quit command received. quitting
                {
                    printf("Quitting connection to %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                    break;
                }
                printf("Received: %s\n", r_buf);

            }
        
            char s_buf[100] = "Receiver says Hi"; //dummy text
            printf("Enter message to send to %s:%d: ", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
            fgets(s_buf, sizeof(s_buf), stdin); //boilerplate to take input. use sacnf() at your own risk
            s_buf[strcspn(s_buf, "\n")] = 0;

            int snd_size =  send(client_sock, s_buf, sizeof(s_buf), 0); //sending

            if(snd_size < 0)
            {
                printf("Send failed\n");
                return -1;
            }
            else
                printf("WAIT\n");
        }
    }

    shutdown(sockfd, 2);
    printf("No more client connections. Server Offline\n");
    return 0;
}