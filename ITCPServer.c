
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int sockfd, newsockfd, n;
    char buff[100];

    struct sockaddr_in server_addr, client_addr;
    socklen_t len = sizeof(client_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(30303);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(sockfd, 1);
    printf("Server is waiting for connections.\n");

    for(int count = 0; count < 5; count++)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &len);

        if (newsockfd < 0)
            continue;

        printf("Client connected.\n");

        for (int i = 0; i < 5; i++)
        {
            // 5 Messages is standard practise in the lab
            n = recv(newsockfd, buff, sizeof(buff), 0);

            if (n <= 0)
                break;

            // Echoes the received message
            send(newsockfd, buff, n, 0);
        }

        close(newsockfd);
        printf("Client disconnected.\n");
    }

    close(sockfd);
    return 0;
}
