
#include <stdio.h>

int graph[100][100];
int visited[100];

int dfs(int u, int parent, int n) {
    visited[u] = 1;

    for (int v = 0; v < n; v++) {
        if (graph[u][v]) {
            if (!visited[v]) {
                if (dfs(v, u, n))
                    return 1;
            } else if (v != parent) {
                return 1; // cycle found
            }
        }
    }
    return 0;
}

int main() {
    int N, M;
    scanf("%d %d", &N, &M);

    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, v);
        graph[u][v] = graph[v][u] = 1;
    }

    for (int i = 0; i < N; i++)
        if (!visited[i] && dfs(i, -1, N)) {
            printf("Graph contains a cycle.\n");
            return 0;
        }

    printf("Graph does NOT contain a cycle.\n");
    return 0;
}
