
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int v;
    struct Node* next;
} Node;

Node* addEdge(Node* head, int v) {
    Node* newNode = malloc(sizeof(Node));
    newNode->v = v;
    newNode->next = head;
    return newNode;
}

int bfs(int start, int n, int visited[], Node* graph[]) {
    int parent[n];
    for (int i = 0; i < n; i++)
        parent[i] = -1;

    int queue[n], front = 0, back = 0;
    visited[start] = 1;
    queue[back++] = start;

    while (front < back) {
        int u = queue[front++];

        Node* temp = graph[u];
        while (temp) {
            int v = temp->v;

            if (!visited[v]) {
                visited[v] = 1;
                parent[v] = u;
                queue[back++] = v;
            }
            else if (parent[u] != v) {
                return 1; // cycle found
            }

            temp = temp->next;
        }
    }
    return 0;
}

int main() {
    int N, M;
    scanf("%d %d", &N, &M);

    Node* graph[N];
    for (int i = 0; i < N; i++)
        graph[i] = NULL;

    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, v);
        graph[u] = addEdge(graph[u], v);
        graph[v] = addEdge(graph[v], u);
    }

    int visited[N];
    for (int i = 0; i < N; i++)
        visited[i] = 0;

    for (int i = 0; i < N; i++) {
        if (!visited[i] && bfs(i, N, visited, graph)) {
            printf("Graph contains a cycle.\n");
            return 0;
        }
    }

    printf("Graph does NOT contain a cycle.\n");
    return 0;
}
