#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/socket.h>

#define MAX 100

typedef struct {
    int len;
    char data[MAX + 1];
} frame_t;

char * OK = "OK";
frame_t * frame;
int n;

int main(){
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;

    socklen_t socklen = sizeof(client_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(30303);

    bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr));

    listen(sockfd, 5);

    frame = (frame_t *)malloc(sizeof(frame_t));

    for(int c = 0; c < 5; c++){
        socklen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &client_addr, &socklen);

        for(int m = 0; m < 5; m++){
            memset(frame, 0, sizeof(frame_t));
            n = recv(newsockfd, frame, sizeof(frame_t), 0);
            if(n <= 0) break;
            if(frame->len < 0 || frame->len > MAX) continue;
            frame->data[frame->len] = '\0';
            printf("DATA RECIEVED: %d BYTES\n DATA STRING: %.*s\n", frame->len, frame->len, frame->data);
            send(newsockfd, OK, strlen(OK) + 1, 0);
        }

        // After 5 clients are completed.
        close(newsockfd);
    }
    close(sockfd);
    free(frame);
    return 0;
}