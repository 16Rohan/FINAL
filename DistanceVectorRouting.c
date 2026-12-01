#include<stdio.h>

#define MAX 20
#define INF 999999

int main(){
    int n, cost[MAX][MAX], dist[MAX][MAX], via[MAX][MAX];

    printf("Enter number of routers: ");
    scanf("%d", &n);

    printf("Enter cost matrix (%d for no direct link):\n", INF);
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            scanf("%d", &cost[i][j]);
            dist[i][j] = cost[i][j];
            if(i == j){
                dist[i][j] = 0;
                via[i][j] = i;
            }else if(cost[i][j] < INF){
                via[i][j] = j;
            }else{
                via[i][j] = -1;
            }
        }
    }

    int updated = 1, iter = 0;
    while(updated){
        updated = 0;
        iter++;
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                for(int k = 0; k < n; k++){
                    if(cost[i][k] < INF && dist[k][j] < INF){
                        if(dist[i][j] > cost[i][k] + dist[k][j]){
                            dist[i][j] = cost[i][k] + dist[k][j];
                            via[i][j] = via[i][k];
                            updated = 1;
                        }
                    }
                }
            }
        }
        printf("After iteration %d:\n", iter);
        for(int i = 0; i < n; i++){
            printf("Router %d table (Dest | Cost | NextHop): ", i);
            for(int j = 0; j < n; j++){
                printf("[%d: %d, %d] ", j, dist[i][j], via[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}
