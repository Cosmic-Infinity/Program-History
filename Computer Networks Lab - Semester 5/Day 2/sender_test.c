
#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/ip.h>

int main()
{

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
        printf("Socket creation failed\n");
        return -1;
    }
    struct sockaddr_in process_addr;
    process_addr.sin_family = AF_INET;
    process_addr.sin_port = 9999;
    process_addr.sin_addr.s_addr = INADDR_ANY;

    int bound = bind(sockfd, (const struct sockaddr *)&process_addr, sizeof(process_addr));
    if (bound < 0)
    {
        printf("Binding failed\n");
        return -1;
    }
    printf("Run Success\n");
    return 0;
}