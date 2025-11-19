#include "SinglyList.h"
#include <iostream>

using namespace std;

void FPRINT(const SinglyLinkedList& list) {
    FNode* nd = static_cast<FNode*>(list.head);
    while (nd != nullptr) {
        cout << "\"" << nd->key << "\" ";
        nd = nd->next;
    }
    cout << endl;
}

void FPRINT_REC(void* nd) {
    if (nd == nullptr) {
        cout << endl;
        return;
    }
    
    FNode* f_nd = static_cast<FNode*>(nd);
    cout << "\"" << f_nd->key << "\" ";
    FPRINT_REC(static_cast<void*>(f_nd->next));
}

void FPUSH_HEAD(SinglyLinkedList& list, const string& key) {
    FNode* newNode = new FNode{key, static_cast<FNode*>(list.head)};
    list.head = static_cast<void*>(newNode);
    list.size++;
}

void FPUSH(SinglyLinkedList& list, const string& key) {
    FNode* newNode = new FNode{key, nullptr};
    if (!list.head) {
        list.head = static_cast<void*>(newNode);
        list.size++;
        return;
    }
    FNode* temp = static_cast<FNode*>(list.head);
    while (temp->next != nullptr)
        temp = temp->next;
    temp->next = newNode;
    list.size++;
}

void FPUSH_AFTER(void* nd, const string& key) {
    FNode* f_nd = static_cast<FNode*>(nd);
    if (!f_nd) return;
    FNode* newNode = new FNode{key, f_nd->next};
    f_nd->next = newNode;
}

void FPUSH_BEFORE(SinglyLinkedList& list, const string& target, const string& key) {
    FNode* head = static_cast<FNode*>(list.head);
    if (!head) return;
    if (head->key == target) {
        FPUSH_HEAD(list, key);
        return;
    }
    FNode* prev = head;
    FNode* curr = head->next;
    while (curr && curr->key != target) {
        prev = curr;
        curr = curr->next;
    }
    if (!curr) return;
    FNode* newNode = new FNode{key, curr};
    prev->next = newNode;
    list.size++;
}

void FDEL_HEAD(SinglyLinkedList& list) {
    if (!list.head) return;
    FNode* temp = static_cast<FNode*>(list.head);
    list.head = static_cast<void*>(temp->next);
    delete temp;
    list.size--;
}

void FDEL_TAIL(SinglyLinkedList& list) {
    if (!list.head) return;
    FNode* head = static_cast<FNode*>(list.head);
    if (!head->next) {
        delete head;
        list.head = nullptr;
        list.size--;
        return;
    }
    FNode* temp = head;
    while (temp->next->next)
        temp = temp->next;
    delete temp->next;
    temp->next = nullptr;
    list.size--;
}

void FDEL_AFTER(void* nd) {
    FNode* f_nd = static_cast<FNode*>(nd);
    if (!f_nd || !f_nd->next) return;
    FNode* del = f_nd->next;
    f_nd->next = del->next;
    delete del;
}

void FDEL_BEFORE(SinglyLinkedList& list, const string& target) {
    FNode* head = static_cast<FNode*>(list.head);
    if (!head || head->key == target) return;
    
    FNode* prevPrev = nullptr;
    FNode* prev = head;
    FNode* curr = head->next;
    while (curr && curr->key != target) {
        prevPrev = prev;
        prev = curr;
        curr = curr->next;
    }
    if (!curr) return;
    if (!prevPrev) {
        FDEL_HEAD(list);
    } else {
        prevPrev->next = curr;
        delete prev;
        list.size--;
    }
}

void FDEL(SinglyLinkedList& list, const string& value) {
    FNode* head = static_cast<FNode*>(list.head);
    if (!head) return;
    if (head->key == value) {
        FDEL_HEAD(list);
        return;
    }
    FNode* prev = head;
    FNode* curr = head->next;
    while (curr && curr->key != value) {
        prev = curr;
        curr = curr->next;
    }
    if (!curr) return;
    prev->next = curr->next;
    delete curr;
    list.size--;
}

void* FGET(const SinglyLinkedList& list, const string& value) {
    FNode* temp = static_cast<FNode*>(list.head);
    while (temp) {
        if (temp->key == value)
            return static_cast<void*>(temp);
        temp = temp->next;
    }
    return nullptr;
}