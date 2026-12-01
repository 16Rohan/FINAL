#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int sockfd, newsockfd, n;
    struct sockaddr_in server_addr, client_addr;
    char buff[100];

    socklen_t len;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(30303);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    printf("Server has been bound!.\n");

    listen(sockfd, 5);
    printf("Server is waiting.\n");

    for (int count = 0; count < 5; count++)
    {
        len = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &len);
        if (newsockfd < 0)
            continue;

        printf("Client %d connected.\n", count);
        if (fork() == 0)
        {
            close(sockfd);
            // Talk to the client, and shut down safely
            for (int msg = 0; msg < 5; msg++) {
                n = recv(newsockfd, buff, sizeof(buff), 0);

                if (n <= 0) break;

                send(newsockfd, buff, n, 0);
            }
            close(newsockfd);
            printf("Client %d disonnected.\n", count);
            printf("Server fork %d has completed operation.\n", count);
            exit(0);
        }
        else
        {
            close(newsockfd);
            continue;
        }
    }
    close(sockfd);
    return 0;
}