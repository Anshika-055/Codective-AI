{\rtf1\ansi\ansicpg1252\cocoartf2822
\cocoatextscaling0\cocoaplatform0{\fonttbl\f0\fswiss\fcharset0 Helvetica;}
{\colortbl;\red255\green255\blue255;}
{\*\expandedcolortbl;;}
\paperw11900\paperh16840\margl1440\margr1440\vieww11520\viewh8400\viewkind0
\pard\tx720\tx1440\tx2160\tx2880\tx3600\tx4320\tx5040\tx5760\tx6480\tx7200\tx7920\tx8640\pardirnatural\partightenfactor0

\f0\fs24 \cf0 #include <stdio.h>\
#include <stdlib.h>\
\
/**\
 * Definition for singly-linked list.\
 */\
\
\
struct ListNode* swapPairs(struct ListNode* head) \{\
    struct ListNode dummy;\
    dummy.next = head;\
    struct ListNode* prev = &dummy;\
\
    while (head && head->next)\{\
        struct ListNode* first = head;\
        struct ListNode* second = head->next;\
\
        prev->next = second;\
        first->next = second->next;\
        second->next = first;\
\
        prev = first;\
        head = first->next;\
    \}\
    return dummy.next;\
\}\
\
int main() \{\
    // Example usage placeholder\
    return 0;\
\}\
}