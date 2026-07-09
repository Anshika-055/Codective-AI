#include <stdio.h>
#include <stdlib.h>

// Definition for singly-linked list.
struct ListNode {
    int val;
    struct ListNode *next;
};

// Helper function to create a new node
struct ListNode* newNode(int val) {
    struct ListNode* node = (struct ListNode*)malloc(sizeof(struct ListNode));
    node->val = val;
    node->next = NULL;
    return node;
}

// Function to generate spiral matrix from linked list
int** spiralMatrix(int m, int n, struct ListNode* head) {
    // Allocate the matrix
    int **matrix = (int**)malloc(m * sizeof(int*));
    for (int i = 0; i < m; i++) {
        matrix[i] = (int*)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++)
            matrix[i][j] = -1; // default fill
    }

    int top = 0, bottom = m - 1;
    int left = 0, right = n - 1;

    struct ListNode* curr = head;

    // Spiral filling
    while (top <= bottom && left <= right && curr) {
        // Move right
        for (int j = left; j <= right && curr; j++) {
            matrix[top][j] = curr->val;
            curr = curr->next;
        }
        top++;

        // Move down
        for (int i = top; i <= bottom && curr; i++) {
            matrix[i][right] = curr->val;
            curr = curr->next;
        }
        right--;

        // Move left
        if (top <= bottom) {
            for (int j = right; j >= left && curr; j--) {
                matrix[bottom][j] = curr->val;
                curr = curr->next;
            }
            bottom--;
        }

        // Move up
        if (left <= right) {
            for (int i = bottom; i >= top && curr; i--) {
                matrix[i][left] = curr->val;
                curr = curr->next;
            }
            left++;
        }
    }

    return matrix;
}

// Utility function to print matrix
void printMatrix(int **matrix, int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Example usage
int main() {
    int m = 3, n = 5;

    // Create a linked list: 3 -> 0 -> 2 -> 6 -> 8 -> 1 -> 7 -> 9 -> 4 -> 2 -> 5 -> 5 -> 0
    int arr[] = {3, 0, 2, 6, 8, 1, 7, 9, 4, 2, 5, 5, 0};
    int len = sizeof(arr) / sizeof(arr[0]);

    struct ListNode *head = newNode(arr[0]);
    struct ListNode *temp = head;
    for (int i = 1; i < len; i++) {
        temp->next = newNode(arr[i]);
        temp = temp->next;
    }

    int **result = spiralMatrix(m, n, head);

    printf("Spiral Matrix:\n");
    printMatrix(result, m, n);

    // Free memory
    for (int i = 0; i < m; i++)
        free(result[i]);
    free(result);

    return 0;
}
