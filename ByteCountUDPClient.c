#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAX 100

typedef struct
{
    int len;
    char data[MAX + 1];
} frame_t;

int main()
{
    int sockfd, n;
    struct sockaddr_in server_addr;
    socklen_t len = sizeof(server_addr);
    frame_t f;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(31313);

    for (int i = 0; i < 5; i++)
    {
        len = sizeof(server_addr);
        memset(&f, 0, sizeof(f));
        printf("Enter message: ");
        fgets(f.data, MAX, stdin);
        f.data[strcspn(f.data, "\n")] = '\0';
        f.len = strlen(f.data);

        sendto(sockfd, &f, sizeof(f), 0, (struct sockaddr *)&server_addr, len);
        n = recvfrom(sockfd, &f, sizeof(f), 0, (struct sockaddr *)&server_addr, &len);
        if (n <= 0)
            break;
        f.data[MAX] = '\0';
        printf("Server echoed (%d): %s\n", f.len, f.data);
    }

    close(sockfd);
    return 0;
}