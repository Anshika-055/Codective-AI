#include <stdio.h>
#include <stdlib.h>

/*
 * Definition for singly-linked list node.
 */
struct ListNode {
    int val;
    struct ListNode* next;
};

/*
 * This function swaps every two adjacent nodes in a linked list.
 * It does not modify the node values, only the pointers.
 * The implementation uses a dummy head node to simplify pointer handling.
 */
struct ListNode* swapPairs(struct ListNode* head) {
    // Create a dummy node that points to the head of the list
    struct ListNode dummy;
    dummy.next = head;

    // Pointer used to track the node before the current pair
    struct ListNode* prev = &dummy;

    // Iterate while there are at least two nodes available to swap
    while (head != NULL && head->next != NULL) {
        // Identify the two nodes that will be swapped
        struct ListNode* firstNode = head;
        struct ListNode* secondNode = head->next;

        // Perform the swap by rearranging pointers
        prev->next = secondNode;
        firstNode->next = secondNode->next;
        secondNode->next = firstNode;

        // Move pointers forward for the next pair
        prev = firstNode;
        head = firstNode->next;
    }

    // The new head of the list is dummy.next
    return dummy.next;
}

int main() {
    printf("AI‑ detectable swapPairs() implementation loaded.\n");
    return 0;
}
