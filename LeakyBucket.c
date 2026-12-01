#include<stdio.h>

int main(){
    int cap, rate, n, pkt;
    int bucket = 0, sent, dropped;

    printf("Enter bucket capacity: ");
    scanf("%d", &cap);
    printf("Enter leak rate: ");
    scanf("%d", &rate);
    printf("Enter number of packets (max 5 recommended): ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++){
        printf("Enter packet %d size: ", i + 1);
        scanf("%d", &pkt);

        if(pkt > cap - bucket){
            dropped = pkt - (cap - bucket);
            bucket = cap;
        }else{
            dropped = 0;
            bucket += pkt;
        }

        sent = (bucket < rate) ? bucket : rate;
        bucket -= sent;

        printf("Step %d | Sent: %d | Dropped: %d | Remaining in bucket: %d\n",
               i + 1, sent, dropped, bucket);
    }

    while(bucket > 0){
        sent = (bucket < rate) ? bucket : rate;
        bucket -= sent;
        printf("Drain | Sent: %d | Dropped: 0 | Remaining in bucket: %d\n", sent, bucket);
    }

    return 0;
}
