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
    char msgs[5][100];
    int acked[5] = {0}, win = 3, base = 0, next_seq = 0;
    ack_t reply;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(30303);

    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    for(int i = 0; i < 5; i++){
        printf("Enter frame %d data: ", i);
        fgets(msgs[i], sizeof(msgs[i]), stdin);
        msgs[i][strcspn(msgs[i], "\n")] = '\0';
    }

    while(base < 5){
        while(next_seq < 5 && next_seq < base + win){
            pkt_t pkt;
            pkt.seq = next_seq;
            pkt.retransmit = 0;
            strcpy(pkt.data, msgs[next_seq]);
            send(sockfd, &pkt, sizeof(pkt), 0);
            printf("Sent frame seq %d\n", next_seq);
            next_seq++;
        }

        n = recv(sockfd, &reply, sizeof(reply), 0);
        if(n <= 0) break;

        if(reply.status == 1){
            acked[reply.seq] = 1;
            printf("ACK received for seq %d\n", reply.seq);
            while(base < 5 && acked[base]) base++;
        }else{
            printf("NAK received for seq %d -> Selective Repeat retransmitting ONLY seq %d\n", reply.seq, reply.seq);
            pkt_t pkt;
            pkt.seq = reply.seq;
            pkt.retransmit = 1;
            strcpy(pkt.data, msgs[reply.seq]);
            send(sockfd, &pkt, sizeof(pkt), 0);
        }
    }

    close(sockfd);
    return 0;
}
