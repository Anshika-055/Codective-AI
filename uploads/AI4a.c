{\rtf1\ansi\ansicpg1252\cocoartf2822
\cocoatextscaling0\cocoaplatform0{\fonttbl\f0\fswiss\fcharset0 Helvetica;}
{\colortbl;\red255\green255\blue255;}
{\*\expandedcolortbl;;}
\paperw11900\paperh16840\margl1440\margr1440\vieww11520\viewh8400\viewkind0
\pard\tx720\tx1440\tx2160\tx2880\tx3600\tx4320\tx5040\tx5760\tx6480\tx7200\tx7920\tx8640\pardirnatural\partightenfactor0

\f0\fs24 \cf0 #include <stdio.h>\
#include <stdlib.h>\
\
/*\
 * AI\uc0\u8209 Generated Style #4:\
 * Recursive implementation of "swap nodes in pairs" for a singly linked list.\
 * This version is deliberately explicit, heavily commented, and uses\
 * descriptive names to resemble typical AI\uc0\u8209 produced code patterns.\
 */\
/*\
 * Recursively swaps every two adjacent nodes in the list.\
 * If the list has an odd number of nodes, the last node remains in place.\
 *\
 * The algorithm works as follows:\
 * 1. Base case: if there are zero or one nodes, nothing to swap.\
 * 2. Identify the first and second node in the current pair.\
 * 3. Recursively process the remainder of the list starting from node3.\
 * 4. Rewire pointers so that: second -> first -> result_of_recursion.\
 */\
struct ListNode* swapPairs(struct ListNode* head) \{\
    // Base case: no node or a single node cannot be swapped.\
    if (head == NULL || head->next == NULL) \{\
        return head;\
    \}\
\
    // Identify the first two nodes in the current pair.\
    struct ListNode* firstNode  = head;\
    struct ListNode* secondNode = head->next;\
\
    // Recursively swap the rest of the list starting from the third node.\
    struct ListNode* remaining = swapPairs(secondNode->next);\
\
    /*\
     * After the recursive call returns, we know that "remaining" points\
     * to the head of the processed sub\uc0\u8209 list. We now connect:\
     *   secondNode -> firstNode -> remaining\
     */\
    secondNode->next = firstNode;\
    firstNode->next  = remaining;\
\
    // The new head of this segment is the second node.\
    return secondNode;\
\}\
\
int main(void) \{\
    printf("AI\uc0\u8209 style recursive implementation #4 of swapPairs() loaded.\\n");\
    return 0;\
\}\
}