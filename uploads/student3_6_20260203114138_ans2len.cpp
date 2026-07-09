#include <bits/stdc++.h>
using namespace std;

/*
    Node stores:
    key, value
    frequency of usage
    prev/next pointers for DLL
*/
struct Node {
    int key, val, freq;
    Node *prev, *next;

    Node(int k, int v) {
        key = k;
        val = v;
        freq = 1;           // new node starts with freq = 1
        prev = next = NULL;
    }
};

/*
    Doubly linked list for LRU ordering
    for nodes with SAME frequency
*/
struct List {
    Node *head, *tail;
    int sz;

    List() {
        head = new Node(-1, -1);   // dummy head
        tail = new Node(-1, -1);   // dummy tail
        head->next = tail;
        tail->prev = head;
        sz = 0;
    }

    // add node just after head (most recent)
    void addFront(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
        sz++;
    }

    // remove a given node
    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        sz--;
    }

    // remove least recently used node
    Node* removeLast() {
        if (sz == 0) return NULL;
        Node* node = tail->prev;
        remove(node);
        return node;
    }
};

class LFUCache {
    int cap;
    int currSize;
    int minFreq;

    unordered_map<int, Node*> mp;          // key -> node
    unordered_map<int, List*> freqList;    // freq -> list

public:
    LFUCache(int capacity) {
        cap = capacity;
        currSize = 0;
        minFreq = 0;
    }

    // helper to update frequency of a node
    void increaseFreq(Node* node) {
        int f = node->freq;
        freqList[f]->remove(node);

        // if this was the only node with minFreq
        if (f == minFreq && freqList[f]->sz == 0)
            minFreq++;

        node->freq++;

        if (freqList.find(node->freq) == freqList.end())
            freqList[node->freq] = new List();

        freqList[node->freq]->addFront(node);
    }

    int get(int key) {
        if (mp.find(key) == mp.end())
            return -1;

        Node* node = mp[key];
        increaseFreq(node);
        return node->val;
    }

    void put(int key, int value) {
        if (cap == 0) return;

        // key already exists
        if (mp.find(key) != mp.end()) {
            Node* node = mp[key];
            node->val = value;
            increaseFreq(node);
            return;
        }

        // cache full → evict LFU
        if (currSize == cap) {
            List* lst = freqList[minFreq];
            Node* delNode = lst->removeLast();
            mp.erase(delNode->key);
            currSize--;
        }

        // insert new node
        Node* newNode = new Node(key, value);
        minFreq = 1;

        if (freqList.find(1) == freqList.end())
            freqList[1] = new List();

        freqList[1]->addFront(newNode);
        mp[key] = newNode;
        currSize++;
    }
};
