#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/socket.h>

typedef struct {
    int seq;
    int retransmit;
    char data[100];
} pkt_t;

int main(){
    int sockfd, newsockfd, n;
    struct sockaddr_in server_addr, client_addr;
    socklen_t len;
    pkt_t pkt;
    int expected = 0, ack;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(30303);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sockfd, 5);

    for(int c = 0; c < 5; c++){
        len = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &len);
        if(newsockfd < 0) continue;
        expected = 0;

        for(int i = 0; i < 10; i++){
            n = recv(newsockfd, &pkt, sizeof(pkt), 0);
            if(n <= 0) break;
            pkt.data[sizeof(pkt.data) - 1] = '\0';

            if(pkt.seq == 2 && pkt.retransmit == 0){
                printf("GBN TCP: Simulated drop on seq %d\n", pkt.seq);
                ack = -1;
            }else if(pkt.seq == expected){
                printf("GBN TCP: Accepted seq %d (%s)\n", pkt.seq, pkt.data);
                expected++;
                ack = expected - 1;
            }else{
                printf("GBN TCP: Discarded out-of-order seq %d (expected %d)\n", pkt.seq, expected);
                ack = expected - 1;
            }

            send(newsockfd, &ack, sizeof(ack), 0);
            if(expected >= 5) break;
        }
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}
