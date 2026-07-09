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
 * Definition for singly-linked list node.\
 */\
\
/*\
 * This function swaps every two adjacent nodes in a linked list.\
 * It does not modify the node values, only the pointers.\
 * The implementation uses a dummy head node to simplify pointer handling.\
 */\
struct ListNode* swapPairs(struct ListNode* head) \{\
    // Create a dummy node that points to the head of the list\
    struct ListNode dummy;\
    dummy.next = head;\
\
    // Pointer used to track the node before the current pair\
    struct ListNode* prev = &dummy;\
\
    // Iterate while there are at least two nodes available to swap\
    while (head != NULL && head->next != NULL) \{\
        // Identify the two nodes that will be swapped\
        struct ListNode* firstNode = head;\
        struct ListNode* secondNode = head->next;\
\
        // Perform the swap by rearranging pointers\
        prev->next = secondNode;\
        firstNode->next = secondNode->next;\
        secondNode->next = firstNode;\
\
        // Move pointers forward for the next pair\
        prev = firstNode;\
        head = firstNode->next;\
    \}\
\
    // The new head of the list is dummy.next\
    return dummy.next;\
\}\
\
int main() \{\
    printf("AI\uc0\u8209  detectable swapPairs() implementation loaded.\\n");\
    return 0;\
\}\
}