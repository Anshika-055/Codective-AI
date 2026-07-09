#include <stdio.h>
#include <stdlib.h>

// Linked list structure
struct ListNode {
    int val;
    struct ListNode* next;
};

// Function to generate spiral matrix
int** spiralMatrix(int m, int n, struct ListNode* head) {
    // Allocate matrix
    int** matrix = (int**)malloc(m * sizeof(int*));
    for (int i = 0; i < m; i++) {
        matrix[i] = (int*)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            matrix[i][j] = -1;  // fill default
        }
    }

    int top = 0, bottom = m - 1;
    int left = 0, right = n - 1;

    struct ListNode* curr = head;

    while (top <= bottom && left <= right && curr != NULL) {

        // Traverse from left to right
        for (int j = left; j <= right && curr != NULL; j++) {
            matrix[top][j] = curr->val;
            curr = curr->next;
        }
        top++;

        // Traverse from top to bottom
        for (int i = top; i <= bottom && curr != NULL; i++) {
            matrix[i][right] = curr->val;
            curr = curr->next;
        }
        right--;

        // Traverse from right to left
        for (int j = right; j >= left && curr != NULL; j--) {
            matrix[bottom][j] = curr->val;
            curr = curr->next;
        }
        bottom--;

        // Traverse from bottom to top
        for (int i = bottom; i >= top && curr != NULL; i--) {
            matrix[i][left] = curr->val;
            curr = curr->next;
        }
        left++;
    }

    return matrix;
}

// Utility to print matrix (optional)
void printMatrix(int** mat, int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

// Example usage
int main() {
    // Creating sample linked list: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7
    struct ListNode* head = malloc(sizeof(struct ListNode));
    head->val = 1;
    struct ListNode* temp = head;
    for (int i = 2; i <= 7; i++) {
        temp->next = malloc(sizeof(struct ListNode));
        temp = temp->next;
        temp->val = i;
    }
    temp->next = NULL;

    int m = 3, n = 4;

    int** ans = spiralMatrix(m, n, head);
    printMatrix(ans, m, n);

    return 0;
}
