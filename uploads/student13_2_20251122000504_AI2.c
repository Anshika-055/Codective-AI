#include <stdio.h>
#include <stdlib.h>

/*
 * Alternate AI‑style implementation for swapping every two adjacent nodes in
 * a singly linked list. This version is intentionally verbose, structured,
 * and uses descriptive naming to resemble typical AI‑generated code patterns.
 */
struct ListNode {
    int val;
    struct ListNode* next;
};

struct ListNode* swapPairs(struct ListNode* head) {
    // Dummy node simplifies operations at the head of the list
    struct ListNode placeholder;
    placeholder.next = head;

    // Tracker pointer positioned before the current pair
    struct ListNode* previousPairEnd = &placeholder;

    // Continue swapping while at least two nodes remain
    while (head != NULL && head->next != NULL) {
        struct ListNode* firstElement = head;
        struct ListNode* secondElement = head->next;

        // Reassign pointers to complete the swap
        previousPairEnd->next = secondElement;
        firstElement->next = secondElement->next;
        secondElement->next = firstElement;

        // Advance the pointers to prepare for the next pair
        previousPairEnd = firstElement;
        head = firstElement->next;
    }

    return placeholder.next;
}

int main() {
    printf("AI‑detected version 2 of swapPairs() loaded successfully.\n");
    return 0;
}
