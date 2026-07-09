#include <stdio.h>
#include <stdlib.h>

// Definition for singly-linked list.
struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* swapPairs(struct ListNode* head) {
    // Dummy node to simplify head handling
    struct ListNode dummy;
    dummy.next = head;

    struct ListNode *prev = &dummy;
    struct ListNode *curr = head;

    while (curr != NULL && curr->next != NULL) {
        // Identify the two nodes to swap
        struct ListNode *first = curr;
        struct ListNode *second = curr->next;

        // Swapping
        prev->next = second;
        first->next = second->next;
        second->next = first;

        // Move pointers forward
        prev = first;
        curr = first->next;
    }

    return dummy.next;
}
