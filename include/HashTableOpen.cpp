#include "HashTableOpen.h"
#include <iostream>

using namespace std;

void HOPEN_CREATE(HashTableOpen& ht) {
    ht.capacity = HASH_TABLE_OPEN_SIZE;
    ht.table = new HashEntry[ht.capacity];
    ht.size = 0;
    
    for (int i = 0; i < ht.capacity; i++) {
        ht.table[i].status = EMPTY;
    }
}

int hashFunctionOpen(const string& key, int tableSize) {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 31 + c) % tableSize;
    }
    return hash < 0 ? hash + tableSize : hash;
}


void HOPEN_INSERT(HashTableOpen& ht, const string& key, const string& value) {
    if ((double)ht.size / ht.capacity >= 0.7) {
        cout << "Предупреждение: высокий коэффициент загрузки (" 
             << HOPEN_LOAD_FACTOR(ht) << ")" << endl;
    }
    
    int index = hashFunctionOpen(key, ht.capacity);
    int startIndex = index;
    int probes = 0; 
    
 
    while (ht.table[index].status == OCCUPIED) {
       
        if (ht.table[index].key == key) {
            ht.table[index].value = value;
            return;
        }
        

        index = (index + 1) % ht.capacity;
        probes++;
        

        if (index == startIndex) {
            cout << "Ошибка: таблица полностью заполнена!" << endl;
            return;
        }
    }
    

    ht.table[index].key = key;
    ht.table[index].value = value;
    ht.table[index].status = OCCUPIED;
    ht.size++;
    
    if (probes > 0) {
        cout << "Коллизия: потребовалось " << probes << " проб для ключа '" 
             << key << "'" << endl;
    }
}


string HOPEN_GET(HashTableOpen& ht, const string& key) {
    int index = hashFunctionOpen(key, ht.capacity);
    int startIndex = index;
    
  
    while (ht.table[index].status != EMPTY) {
        if (ht.table[index].status == OCCUPIED && ht.table[index].key == key) {
            return ht.table[index].value;
        }
        
        index = (index + 1) % ht.capacity;
        
      
        if (index == startIndex) {
            break;
        }
    }
    
    return ""; 
}

bool HOPEN_CONTAINS(HashTableOpen& ht, const string& key) {
    return HOPEN_GET(ht, key) != "";
}


void HOPEN_DEL(HashTableOpen& ht, const string& key) {
    int index = hashFunctionOpen(key, ht.capacity);
    int startIndex = index;
    
    while (ht.table[index].status != EMPTY) {
        if (ht.table[index].status == OCCUPIED && ht.table[index].key == key) {
            // Помечаем как удалённое (tombstone)
            ht.table[index].status = DELETED;
            ht.size--;
            return;
        }
        
        index = (index + 1) % ht.capacity;
        
        if (index == startIndex) {
            break;
        }
    }
}

void HOPEN_CLEAR(HashTableOpen& ht) {
    delete[] ht.table;
    ht.table = nullptr;
    ht.size = 0;
    ht.capacity = 0;
}

double HOPEN_LOAD_FACTOR(HashTableOpen& ht) {
    return (double)ht.size / ht.capacity;
}

void HOPEN_PRINT_STATS(HashTableOpen& ht) {
    cout << "\n=== Статистика хеш-таблицы (открытая адресация) ===" << endl;
    cout << "Размер: " << ht.size << " / " << ht.capacity << endl;
    cout << "Коэффициент загрузки: " << HOPEN_LOAD_FACTOR(ht) << endl;
    
    int emptyCount = 0;
    int occupiedCount = 0;
    int deletedCount = 0;
    
    for (int i = 0; i < ht.capacity; i++) {
        if (ht.table[i].status == EMPTY) emptyCount++;
        else if (ht.table[i].status == OCCUPIED) occupiedCount++;
        else if (ht.table[i].status == DELETED) deletedCount++;
    }
    
    cout << "Пустых ячеек: " << emptyCount << endl;
    cout << "Занятых ячеек: " << occupiedCount << endl;
    cout << "Удалённых ячеек (tombstone): " << deletedCount << endl;
    
    cout << "\nПервые 10 элементов:" << endl;
    int shown = 0;
    for (int i = 0; i < ht.capacity && shown < 10; i++) {
        if (ht.table[i].status == OCCUPIED) {
            cout << "  [" << i << "] " << ht.table[i].key 
                 << " → " << ht.table[i].value << endl;
            shown++;
        }
    }
}
