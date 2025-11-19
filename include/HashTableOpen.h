#ifndef HASHTABLE_OPEN_H
#define HASHTABLE_OPEN_H

#include <string>

const int HASH_TABLE_OPEN_SIZE = 101;

enum EntryStatus {
    EMPTY,      
    OCCUPIED,   
    DELETED     
};

struct HashEntry {
    std::string key;
    std::string value;
    EntryStatus status;
    
    HashEntry() : key(""), value(""), status(EMPTY) {}
};

struct HashTableOpen {
    HashEntry* table;
    int size;           
    int capacity;      
};

void HOPEN_CREATE(HashTableOpen& ht);
int hashFunctionOpen(const std::string& key, int tableSize);
void HOPEN_INSERT(HashTableOpen& ht, const std::string& key, const std::string& value);
std::string HOPEN_GET(HashTableOpen& ht, const std::string& key);
bool HOPEN_CONTAINS(HashTableOpen& ht, const std::string& key);
void HOPEN_DEL(HashTableOpen& ht, const std::string& key);
void HOPEN_CLEAR(HashTableOpen& ht);
double HOPEN_LOAD_FACTOR(HashTableOpen& ht);
void HOPEN_PRINT_STATS(HashTableOpen& ht);

#endif
