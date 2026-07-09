#include <bits/stdc++.h>
using namespace std;

/* Node structure for doubly linked list */
struct Node {
    int key, value, freq;
    Node *prev, *next;

    Node(int k, int v) {
        key = k;
        value = v;
        freq = 1;
        prev = next = nullptr;
    }
};

/* Doubly Linked List for each frequency */
struct DLL {
    Node *head, *tail;
    int size;

    DLL() {
        head = new Node(-1, -1);
        tail = new Node(-1, -1);
        head->next = tail;
        tail->prev = head;
        size = 0;
    }

    void addFront(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
        size++;
    }

    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        size--;
    }

    Node* removeLast() {
        if(size == 0) return nullptr;
        Node* node = tail->prev;
        removeNode(node);
        return node;
    }
};

class LFUCache {
private:
    int capacity;
    int currSize;
    int minFreq;

    unordered_map<int, Node*> keyNode;   // key → node
    unordered_map<int, DLL*> freqList;   // freq → DLL

    void updateFreq(Node* node) {
        int freq = node->freq;
        freqList[freq]->removeNode(node);

        if(freq == minFreq && freqList[freq]->size == 0)
            minFreq++;

        node->freq++;

        if(freqList.find(node->freq) == freqList.end())
            freqList[node->freq] = new DLL();

        freqList[node->freq]->addFront(node);
    }

public:
    LFUCache(int capacity) {
        this->capacity = capacity;
        currSize = 0;
        minFreq = 0;
    }

    int get(int key) {
        if(keyNode.find(key) == keyNode.end())
            return -1;

        Node* node = keyNode[key];
        updateFreq(node);
        return node->value;
    }

    void put(int key, int value) {
        if(capacity == 0)
            return;

        if(keyNode.find(key) != keyNode.end()) {
            Node* node = keyNode[key];
            node->value = value;
            updateFreq(node);
            return;
        }

        if(currSize == capacity) {
            DLL* list = freqList[minFreq];
            Node* toRemove = list->removeLast();
            keyNode.erase(toRemove->key);
            currSize--;
        }

        Node* newNode = new Node(key, value);
        minFreq = 1;

        if(freqList.find(1) == freqList.end())
            freqList[1] = new DLL();

        freqList[1]->addFront(newNode);
        keyNode[key] = newNode;
        currSize++;
    }
};
