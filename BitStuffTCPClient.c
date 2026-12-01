#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define FLAG "01111110"

int main()
{
    int sockfd, n;
    struct sockaddr_in server_addr;
    char input[100], framed[300], reply[250];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(30303);

    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    for (int i = 0; i < 5; i++)
    {
        printf("Enter bit string (0s and 1s): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        int k = 0, ones = 0;
        strcpy(framed, FLAG);
        k = 8;

        for (int j = 0; input[j] != '\0'; j++)
        {
            framed[k++] = input[j];
            if (input[j] == '1')
            {
                ones++;
                if (ones == 5)
                {
                    framed[k++] = '0';
                    ones = 0;
                }
            }
            else
            {
                ones = 0;
            }
        }
        strcpy(framed + k, FLAG);

        send(sockfd, framed, strlen(framed), 0);
        n = recv(sockfd, reply, sizeof(reply) - 1, 0);
        if (n <= 0)
            break;
        reply[n] = '\0';
        printf("Server destuffed: %s\n", reply);
    }

    close(sockfd);
    return 0;
}