#include<stdio.h>

#define MAX 20
#define INF 999999

int main(){
    int v, src;
    int g[MAX][MAX], dist[MAX], visited[MAX], parent[MAX];

    printf("Enter number of vertices: ");
    scanf("%d", &v);

    printf("Enter adjacency matrix (0 if no edge):\n");
    for(int i = 0; i < v; i++){
        for(int j = 0; j < v; j++){
            scanf("%d", &g[i][j]);
        }
    }

    printf("Enter source vertex (0 to %d): ", v - 1);
    scanf("%d", &src);

    for(int i = 0; i < v; i++){
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[src] = 0;

    for(int count = 0; count < v; count++){
        int u = -1, min_d = INF;
        for(int i = 0; i < v; i++){
            if(!visited[i] && dist[i] < min_d){
                min_d = dist[i];
                u = i;
            }
        }
        if(u == -1) break;
        visited[u] = 1;

        for(int w = 0; w < v; w++){
            if(g[u][w] > 0 && !visited[w] && dist[u] + g[u][w] < dist[w]){
                dist[w] = dist[u] + g[u][w];
                parent[w] = u;
            }
        }
    }

    printf("Vertex\tDistance\tPath\n");
    for(int i = 0; i < v; i++){
        printf("%d\t%d\t\t", i, dist[i]);
        int path[MAX], p_len = 0, curr = i;
        while(curr != -1){
            path[p_len++] = curr;
            curr = parent[curr];
        }
        for(int k = p_len - 1; k >= 0; k--){
            printf("%d", path[k]);
            if(k > 0) printf("->");
        }
        printf("\n");
    }

    return 0;
}
