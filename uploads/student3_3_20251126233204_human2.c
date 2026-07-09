#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* swapPairs(struct ListNode* head) {
    struct ListNode helper;
    helper.next = head;
    struct ListNode *ptr = &helper;

    while (head && head->next) {
        struct ListNode *n1 = head;
        struct ListNode *n2 = head->next;

        ptr->next = n2;
        n1->next = n2->next;
        n2->next = n1;

        ptr = n1;
        head = n1->next;
    }
    return helper.next;
}

int main() {
    return 0;
}
