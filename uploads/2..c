#include <stdio.h>

int find(int parent[], int x) {
    if (parent[x] == x)
        return x;
    return parent[x] = find(parent, parent[x]);
}

void unionSet(int parent[], int rank[], int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);

    if (rootX != rootY) {
        if (rank[rootX] < rank[rootY])
            parent[rootX] = rootY;
        else if (rank[rootX] > rank[rootY])
            parent[rootY] = rootX;
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}

int main() {
    int N, M;
    scanf("%d %d", &N, &M);

    int parent[N], rank[N];

    for (int i = 0; i < N; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, v);

        int pu = find(parent, u);
        int pv = find(parent, v);

        if (pu == pv) {
            printf("Graph contains a cycle.\n");
            return 0;
        }

        unionSet(parent, rank, u, v);
    }

    printf("Graph does NOT contain a cycle.\n");
    return 0;
}
