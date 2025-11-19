#include "HashTable.h"
#include <iostream>

using namespace std;

struct HTNode {
    std::string key;
    std::string value;
    HTNode* next;
};

struct HTLinkedList {
    HTNode* head;
    size_t size;
};

void HCREATE(HashTable& ht) {
    ht.buckets = new SinglyLinkedList[HASH_TABLE_SIZE];
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        ht.buckets[i].head = nullptr;
        ht.buckets[i].size = 0;
    }
    ht.size = 0;
}

int hashFunction(const string& key) {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 31 + c) % HASH_TABLE_SIZE;
    }
    return hash < 0 ? hash + HASH_TABLE_SIZE : hash;
}

void HINSERT(HashTable& ht, const string& key, const string& value) {
    int index = hashFunction(key);

    HTNode* current = static_cast<HTNode*>(ht.buckets[index].head);
    while (current != nullptr) {
        if (current->key == key) {
            current->value = value;
            return;
        }
        current = current->next;
    }
    
    HTNode* newNode = new HTNode{key, value, static_cast<HTNode*>(ht.buckets[index].head)};
    ht.buckets[index].head = static_cast<void*>(newNode);
    ht.buckets[index].size++;
    ht.size++;
}

string HGET(HashTable& ht, const string& key) {
    int index = hashFunction(key);
    HTNode* current = static_cast<HTNode*>(ht.buckets[index].head);
    
    while (current != nullptr) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }
    
    return "";
}

bool HCONTAINS(HashTable& ht, const string& key) {
    int index = hashFunction(key);
    HTNode* current = static_cast<HTNode*>(ht.buckets[index].head);
    
    while (current != nullptr) {
        if (current->key == key) {
            return true;
        }
        current = current->next;
    }
    
    return false;
}

void HDEL(HashTable& ht, const string& key) {
    int index = hashFunction(key);
    HTNode* current = static_cast<HTNode*>(ht.buckets[index].head);
    HTNode* prev = nullptr;
    
    while (current != nullptr) {
        if (current->key == key) {
            if (prev == nullptr) {
                ht.buckets[index].head = static_cast<void*>(current->next);
            } else {
                prev->next = current->next;
            }
            delete current;
            ht.buckets[index].size--;
            ht.size--;
            return;
        }
        prev = current;
        current = current->next;
    }
}

void HCLEAR(HashTable& ht) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        HTNode* current = static_cast<HTNode*>(ht.buckets[i].head);
        while (current != nullptr) {
            HTNode* next = current->next;
            delete current;
            current = next;
        }
        ht.buckets[i].head = nullptr;
        ht.buckets[i].size = 0;
    }
    delete[] ht.buckets;
    ht.size = 0;
}
