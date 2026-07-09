#include <stdio.h>
#include <stdlib.h>

/*
 * AI‑Generated Style #5:
 * Overly structured, highly formal, step‑by‑step formatting.
 * Uses multi‑line banner comments, pedantic terminology, and uniform phrasing.
 * This deliberately reads like a "tutorial answer" written by an AI.
 */

/************************************************************
 * Definition of singly‑linked list node structure
 ************************************************************/
struct ListNode {
    int val;
    struct ListNode* next;
};

/************************************************************
 * Function: swapPairs
 * ----------------------------------------------------------
 * Swaps every two adjacent nodes in a singly linked list.
 *
 * Characteristics of this AI‑style version:
 *  - Excessive commentary
 *  - Rigid naming conventions
 *  - Explicit breakdown of pointer transitions
 *  - Highly predictable indentation patterns
 ************************************************************/
struct ListNode* swapPairs(struct ListNode* head) {

    /*------------------------------------------------------
     * Preliminary check:
     * If the list is empty or contains a single node,
     * the swapping procedure cannot be applied.
     *-----------------------------------------------------*/
    if (head == NULL || head->next == NULL) {
        return head;
    }

    /*------------------------------------------------------
     * Identify the first and second nodes of the pair.
     *-----------------------------------------------------*/
    struct ListNode* firstNode  = head;
    struct ListNode* secondNode = head->next;

    /*------------------------------------------------------
     * Recursively obtain the processed remainder of the list.
     *-----------------------------------------------------*/
    struct ListNode* processedRemainder = swapPairs(secondNode->next);

    /*------------------------------------------------------
     * Perform the pointer reassignment that completes the swap:
     *     secondNode → firstNode → processedRemainder
     *-----------------------------------------------------*/
    secondNode->next = firstNode;
    firstNode->next  = processedRemainder;

    /*------------------------------------------------------
     * The second node becomes the new head of this segment.
     *-----------------------------------------------------*/
    return secondNode;
}

/************************************************************
 * Main function (placeholder)
 ************************************************************/
int main(void) {
    printf("AI‑style version #5 of swapPairs() compiled successfully.\n");
    return 0;
}
