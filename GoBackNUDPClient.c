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
    int sockfd, n;
    struct sockaddr_in server_addr;
    socklen_t len = sizeof(server_addr);
    char msgs[5][100];
    int win = 3, base = 0, next_seq = 0, ack;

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
        n = recvfrom(sockfd, &ack, sizeof(ack), 0, (struct sockaddr *)&server_addr, &len);
        if(n <= 0) break;

        if(ack >= base){
            printf("Cumulative ACK received for seq %d\n", ack);
            base = ack + 1;
        }else{
            printf("Frame lost/NAK -> Go-Back-N retransmitting from seq %d to %d\n", base, next_seq - 1);
            for(int k = base; k < next_seq; k++){
                len = sizeof(server_addr);
                pkt_t pkt;
                pkt.seq = k;
                pkt.retransmit = 1;
                strcpy(pkt.data, msgs[k]);
                sendto(sockfd, &pkt, sizeof(pkt), 0, (struct sockaddr *)&server_addr, len);
                printf("Retransmitted frame seq %d\n", k);
            }
        }
    }

    close(sockfd);
    return 0;
}
