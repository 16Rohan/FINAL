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
    int sockfd, n;
    struct sockaddr_in server_addr;
    socklen_t len = sizeof(server_addr);
    char data[150], gen[50], rem[50], cw[250], msg[320], reply[100];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(31313);

    for (int i = 0; i < 5; i++)
    {
        len = sizeof(server_addr);
        printf("Enter data bits: ");
        fgets(data, sizeof(data), stdin);
        data[strcspn(data, "\n")] = '\0';

        printf("Enter generator bits: ");
        fgets(gen, sizeof(gen), stdin);
        gen[strcspn(gen, "\n")] = '\0';

        compute_crc(data, gen, rem);
        snprintf(cw, sizeof(cw), "%s%s", data, rem);
        printf("Transmitted codeword: %s (CRC=%s)\n", cw, rem);

        snprintf(msg, sizeof(msg), "%s:%s", gen, cw);
        sendto(sockfd, msg, strlen(msg), 0, (struct sockaddr *)&server_addr, len);

        n = recvfrom(sockfd, reply, sizeof(reply) - 1, 0, (struct sockaddr *)&server_addr, &len);
        if (n <= 0)
            break;
        reply[n] = '\0';
        printf("Server check: %s", reply);
    }

    close(sockfd);
    return 0;
}