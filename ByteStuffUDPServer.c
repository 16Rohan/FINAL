#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define FLAG 'F'
#define ESC 'E'

int main()
{
    int sockfd, n;
    struct sockaddr_in server_addr, client_addr;
    socklen_t len;
    char buff[300], msg[250];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(31313);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    for (int i = 0; i < 5; i++)
    {
        len = sizeof(client_addr);
        n = recvfrom(sockfd, buff, sizeof(buff) - 1, 0, (struct sockaddr *)&client_addr, &len);
        if (n <= 0)
            continue;
        buff[n] = '\0';

        int start = (buff[0] == FLAG) ? 1 : 0;
        int end = (n > start && buff[n - 1] == FLAG) ? n - 1 : n;
        int k = 0;

        for (int j = start; j < end; j++)
        {
            if (buff[j] == ESC && j + 1 < end)
            {
                j++;
            }
            msg[k++] = buff[j];
        }
        msg[k] = '\0';

        printf("Stuffed: %s\nDestuffed: %s\n", buff, msg);
        sendto(sockfd, msg, strlen(msg), 0, (struct sockaddr *)&client_addr, len);
    }

    close(sockfd);
    return 0;
}