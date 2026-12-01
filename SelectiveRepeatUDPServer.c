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
    int sockfd, n;
    struct sockaddr_in server_addr, client_addr;
    socklen_t len;
    pkt_t pkt;
    char buf[5][100];
    int rcvd[5] = {0}, expected = 0;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(31313);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    for(int i = 0; i < 10; i++){
        len = sizeof(client_addr);
        n = recvfrom(sockfd, &pkt, sizeof(pkt), 0, (struct sockaddr *)&client_addr, &len);
        if(n <= 0) continue;
        pkt.data[sizeof(pkt.data) - 1] = '\0';

        ack_t reply;
        reply.seq = pkt.seq;

        if(pkt.seq == 1 && pkt.retransmit == 0){
            printf("SR UDP: Simulated drop on seq %d -> sending NAK\n", pkt.seq);
            reply.status = 0;
        }else if(pkt.seq >= 0 && pkt.seq < 5){
            strcpy(buf[pkt.seq], pkt.data);
            rcvd[pkt.seq] = 1;
            printf("SR UDP: Buffered/received seq %d (%s) -> sending ACK\n", pkt.seq, pkt.data);
            reply.status = 1;
            while(expected < 5 && rcvd[expected]){
                printf("SR UDP: Delivering in-order frame seq %d (%s)\n", expected, buf[expected]);
                expected++;
            }
        }else{
            reply.status = 0;
        }

        sendto(sockfd, &reply, sizeof(reply), 0, (struct sockaddr *)&client_addr, len);
        if(expected >= 5){
            memset(rcvd, 0, sizeof(rcvd));
            expected = 0;
        }
    }

    close(sockfd);
    return 0;
}
