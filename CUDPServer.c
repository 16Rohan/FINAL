#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int sockfd, n;
    struct sockaddr_in server_addr, client_addr;
    socklen_t len;
    char buff[100];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(31313);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    printf("UDP Server is bound and waiting.\n");

    for (int count = 0; count < 5; count++)
    {
        len = sizeof(client_addr);
        n = recvfrom(sockfd, buff, sizeof(buff) - 1, 0, (struct sockaddr *)&client_addr, &len);
        if (n <= 0)
            continue;

        if (fork() == 0)
        {
            buff[n] = '\0';
            sendto(sockfd, buff, n, 0, (struct sockaddr *)&client_addr, len);
            close(sockfd);
            exit(0);
        }
    }

    close(sockfd);
    return 0;
}