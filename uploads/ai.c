/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        // Edge case: if the list is empty or has only one node,
        // no swapping is required.
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        // Create a dummy node to simplify pointer manipulation
        ListNode* dummy = new ListNode(0);
        dummy->next = head;

        // Pointer that will track the node before the pair being swapped
        ListNode* prev = dummy;

        // Traverse the list while there are at least two nodes ahead
        while (prev->next != nullptr && prev->next->next != nullptr) {

            // Identify the two nodes to be swapped
            ListNode* first = prev->next;
            ListNode* second = prev->next->next;

            // Perform the swap by adjusting pointers
            first->next = second->next;
            second->next = first;
            prev->next = second;

            // Move prev pointer two nodes ahead
            prev = first;
        }

        // Return the new head of the modified list
        return dummy->next;
    }
};