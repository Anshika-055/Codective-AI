#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* swapPairs(struct ListNode* head) {
    struct ListNode root;
    root.next = head;
    struct ListNode *cur = &root;

    while (head && head->next) {
        struct ListNode *x = head;
        struct ListNode *y = head->next;

        cur->next = y;
        x->next = y->next;
        y->next = x;

        cur = x;
        head = x->next;
    }
    return root.next;
}

int main() {
    return 0;
}
