#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* swapPairs(struct ListNode* head) {
    struct ListNode temp;
    temp.next = head;
    struct ListNode *p = &temp;

    while (head && head->next) {
        struct ListNode *a = head;
        struct ListNode *b = head->next;

        p->next = b;
        a->next = b->next;
        b->next = a;

        p = a;
        head = a->next;
    }
    return temp.next;
}

int main() {
    return 0;
}
