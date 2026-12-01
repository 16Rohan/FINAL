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

char *OK = "OK";
frame_t *frames;
int n;

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(30303);

    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    printf("Enter number of frames: ");
    scanf("%d", &n);
    getchar();
    if (n <= 0)
        return 0;
    if (n > 5)
        n = 5;

    frames = (frame_t *)malloc(n * sizeof(frame_t));

    for (int i = 0; i < n; i++)
    {
        memset(&frames[i], 0, sizeof(frame_t));
        printf("Enter frame %d data: ", i + 1);
        char temp[MAX + 1];
        fgets(temp, MAX, stdin);
        temp[strcspn(temp, "\n")] = '\0';

        frames[i].len = strlen(temp);
        strncpy(frames[i].data, temp, frames[i].len);
        frames[i].data[frames[i].len] = '\0';

        send(sockfd, &frames[i], sizeof(frame_t), 0);
        printf("Sent frame %d\n", i + 1);
        int bytes = recv(sockfd, temp, MAX, 0);
        if (bytes <= 0)
        {
            printf("FAILED SENDING.\n");
        }
        else
        {
            printf("ACKNOWLEDGEMENT FOR FRAME %d RECIEVED.\n", i + 1);
        }
    }

    close(sockfd);
    free(frames);
    return 0;
}