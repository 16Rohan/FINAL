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

typedef struct {
    int status;
    int seq;
} ack_t;

int main(){
    int sockfd, newsockfd, n;
    struct sockaddr_in server_addr, client_addr;
    socklen_t len;
    pkt_t pkt;
    char buf[5][100];
    int rcvd[5], expected;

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

        memset(rcvd, 0, sizeof(rcvd));
        expected = 0;

        for(int i = 0; i < 10; i++){
            n = recv(newsockfd, &pkt, sizeof(pkt), 0);
            if(n <= 0) break;
            pkt.data[sizeof(pkt.data) - 1] = '\0';

            ack_t reply;
            reply.seq = pkt.seq;

            if(pkt.seq == 1 && pkt.retransmit == 0){
                printf("SR TCP: Simulated drop on seq %d -> sending NAK\n", pkt.seq);
                reply.status = 0;
            }else if(pkt.seq >= 0 && pkt.seq < 5){
                strcpy(buf[pkt.seq], pkt.data);
                rcvd[pkt.seq] = 1;
                printf("SR TCP: Buffered/received seq %d (%s) -> sending ACK\n", pkt.seq, pkt.data);
                reply.status = 1;
                while(expected < 5 && rcvd[expected]){
                    printf("SR TCP: Delivering in-order frame seq %d (%s)\n", expected, buf[expected]);
                    expected++;
                }
            }else{
                reply.status = 0;
            }

            send(newsockfd, &reply, sizeof(reply), 0);
            if(expected >= 5) break;
        }
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}
