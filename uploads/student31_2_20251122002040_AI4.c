#include <stdio.h>
#include <stdlib.h>

/*
 * AI‑Generated Style #4:
 * Recursive implementation of "swap nodes in pairs" for a singly linked list.
 * This version is deliberately explicit, heavily commented, and uses
 * descriptive names to resemble typical AI‑produced code patterns.
 */

struct ListNode {
    int val;
    struct ListNode* next;
};

/*
 * Recursively swaps every two adjacent nodes in the list.
 * If the list has an odd number of nodes, the last node remains in place.
 *
 * The algorithm works as follows:
 * 1. Base case: if there are zero or one nodes, nothing to swap.
 * 2. Identify the first and second node in the current pair.
 * 3. Recursively process the remainder of the list starting from node3.
 * 4. Rewire pointers so that: second -> first -> result_of_recursion.
 */
struct ListNode* swapPairs(struct ListNode* head) {
    // Base case: no node or a single node cannot be swapped.
    if (head == NULL || head->next == NULL) {
        return head;
    }

    // Identify the first two nodes in the current pair.
    struct ListNode* firstNode  = head;
    struct ListNode* secondNode = head->next;

    // Recursively swap the rest of the list starting from the third node.
    struct ListNode* remaining = swapPairs(secondNode->next);

    /*
     * After the recursive call returns, we know that "remaining" points
     * to the head of the processed sub‑list. We now connect:
     *   secondNode -> firstNode -> remaining
     */
    secondNode->next = firstNode;
    firstNode->next  = remaining;

    // The new head of this segment is the second node.
    return secondNode;
}

int main(void) {
    printf("AI‑style recursive implementation #4 of swapPairs() loaded.\n");
    return 0;
}
