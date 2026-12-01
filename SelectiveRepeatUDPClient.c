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
    struct sockaddr_in server_addr;
    socklen_t len = sizeof(server_addr);
    char msgs[5][100];
    int acked[5] = {0}, win = 3, base = 0, next_seq = 0;
    ack_t reply;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(31313);

    for(int i = 0; i < 5; i++){
        printf("Enter frame %d data: ", i);
        fgets(msgs[i], sizeof(msgs[i]), stdin);
        msgs[i][strcspn(msgs[i], "\n")] = '\0';
    }

    while(base < 5){
        while(next_seq < 5 && next_seq < base + win){
            len = sizeof(server_addr);
            pkt_t pkt;
            pkt.seq = next_seq;
            pkt.retransmit = 0;
            strcpy(pkt.data, msgs[next_seq]);
            sendto(sockfd, &pkt, sizeof(pkt), 0, (struct sockaddr *)&server_addr, len);
            printf("Sent frame seq %d\n", next_seq);
            next_seq++;
        }

        len = sizeof(server_addr);
        n = recvfrom(sockfd, &reply, sizeof(reply), 0, (struct sockaddr *)&server_addr, &len);
        if(n <= 0) break;

        if(reply.status == 1){
            acked[reply.seq] = 1;
            printf("ACK received for seq %d\n", reply.seq);
            while(base < 5 && acked[base]) base++;
        }else{
            len = sizeof(server_addr);
            printf("NAK received for seq %d -> Selective Repeat retransmitting ONLY seq %d\n", reply.seq, reply.seq);
            pkt_t pkt;
            pkt.seq = reply.seq;
            pkt.retransmit = 1;
            strcpy(pkt.data, msgs[reply.seq]);
            sendto(sockfd, &pkt, sizeof(pkt), 0, (struct sockaddr *)&server_addr, len);
        }
    }

    close(sockfd);
    return 0;
}
