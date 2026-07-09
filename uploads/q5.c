#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode* next;
};

int** spiralMatrix(int m, int n, struct ListNode* head) {
    // Allocate matrix
    int** mat = (int**)malloc(m * sizeof(int*));
    for (int i = 0; i < m; i++) {
        mat[i] = (int*)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++)
            mat[i][j] = -1;  // default fill
    }

    // Directions: right, down, left, up
    int dirX[4] = {0, 1, 0, -1};
    int dirY[4] = {1, 0, -1, 0};
    int direction = 0;  // start by moving right

    int x = 0, y = 0;   // starting position

    struct ListNode* curr = head;

    while (curr != NULL) {
        mat[x][y] = curr->val;
        curr = curr->next;

        // Try next cell
        int nextX = x + dirX[direction];
        int nextY = y + dirY[direction];

        // If out of bounds or already filled -> change direction
        if (nextX < 0 || nextX >= m || nextY < 0 || nextY >= n || mat[nextX][nextY] != -1) {
            direction = (direction + 1) % 4;  // rotate direction
            nextX = x + dirX[direction];
            nextY = y + dirY[direction];
        }

        x = nextX;
        y = nextY;
    }

    return mat;
}

void printMatrix(int** mat, int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Example linked list: 10 -> 20 -> 30 -> 40 -> 50
    struct ListNode* head = malloc(sizeof(struct ListNode));
    head->val = 10;
    struct ListNode* t = head;

    int values[] = {20, 30, 40, 50, 60, 70};
    for (int i = 0; i < 6; i++) {
        t->next = malloc(sizeof(struct ListNode));
        t = t->next;
        t->val = values[i];
    }
    t->next = NULL;

    int m = 3, n = 4;

    int** ans = spiralMatrix(m, n, head);
    printMatrix(ans, m, n);

    return 0;
}
