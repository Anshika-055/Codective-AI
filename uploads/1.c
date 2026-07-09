#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

Node* addEdge(Node* head, int v) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = v;
    newNode->next = head;
    return newNode;
}

int dfs(int v, int parent, int visited[], Node* graph[]) {
    visited[v] = 1;

    Node* temp = graph[v];
    while (temp != NULL) {
        int adj = temp->vertex;

        if (!visited[adj]) {
            if (dfs(adj, v, visited, graph))
                return 1;
        }
        else if (adj != parent) {
            return 1;   // found cycle
        }

        temp = temp->next;
    }

    return 0;
}

int containsCycle(int n, Node* graph[]) {
    int visited[n];
    for (int i = 0; i < n; i++)
        visited[i] = 0;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            if (dfs(i, -1, visited, graph))
                return 1;
        }
    }
    return 0;
}

int main() {
    int N, M;
    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &N, &M);

    Node* graph[N];
    for (int i = 0; i < N; i++)
        graph[i] = NULL;

    printf("Enter %d edges (u v):\n", M);
    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, v);

        graph[u] = addEdge(graph[u], v);
        graph[v] = addEdge(graph[v], u); // because UNDIRECTED
    }

    if (containsCycle(N, graph))
        printf("Graph contains a cycle.\n");
    else
        printf("Graph does NOT contain a cycle.\n");

    return 0;
}

