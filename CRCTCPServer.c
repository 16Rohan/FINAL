#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

static void compute_crc(const char *bits, const char *gen, char *rem)
{
    int m = strlen(bits);
    int g = strlen(gen);
    char temp[300];
    int total = m + g - 1;

    strcpy(temp, bits);
    for (int i = 0; i < g - 1; i++)
    {
        temp[m + i] = '0';
    }
    temp[total] = '\0';

    for (int i = 0; i < m; i++)
    {
        if (temp[i] == '1')
        {
            for (int j = 0; j < g; j++)
            {
                temp[i + j] = (temp[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }

    strncpy(rem, temp + m, g - 1);
    rem[g - 1] = '\0';
}

int main()
{
    int sockfd, newsockfd, n;
    struct sockaddr_in server_addr, client_addr;
    socklen_t len;
    char buff[300], gen[50], cw[250], rem[50], reply[100];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(30303);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sockfd, 5);

    for (int c = 0; c < 5; c++)
    {
        len = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &len);
        if (newsockfd < 0)
            continue;

        for (int i = 0; i < 5; i++)
        {
            n = recv(newsockfd, buff, sizeof(buff) - 1, 0);
            if (n <= 0)
                break;
            buff[n] = '\0';

            if (sscanf(buff, "%49[^:]:%249s", gen, cw) == 2)
            {
                compute_crc(cw, gen, rem);
                int err = 0;
                for (int k = 0; rem[k] != '\0'; k++)
                {
                    if (rem[k] != '0')
                    {
                        err = 1;
                        break;
                    }
                }
                if (err)
                {
                    snprintf(reply, sizeof(reply), "ERROR (rem=%s)\n", rem);
                }
                else
                {
                    snprintf(reply, sizeof(reply), "NO ERROR (rem=%s)\n", rem);
                }
                printf("Gen: %s | Codeword: %s | %s", gen, cw, reply);
                send(newsockfd, reply, strlen(reply), 0);
            }
        }
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}