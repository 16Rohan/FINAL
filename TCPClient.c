
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/socket.h>

int main(){
    int sockfd, n;
    char buff[100];

    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(30303);

    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    printf("Connected to server.\n");

    for(int i = 0; i < 5; i++){
        // Types a message
        printf("Enter a message: ");
        fgets(buff, sizeof(buff), stdin);
        printf("Client said: %s", buff);

        // Sends the message
        send(sockfd, buff, strlen(buff), 0);

        // Receives the message
        n = recv(sockfd, buff, sizeof(buff) - 1, 0);

        if(n <= 0) break;

        buff[n] = '\0';
        printf("Server echoed: %s", buff);
    }

    close(sockfd);
    return 0;
}
