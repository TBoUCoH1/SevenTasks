#include <iostream>
#include <string>
#include <sstream>
#include "HashTable.h"
#include "HashTableOpen.h"

using namespace std;

void printMenu() {
    cout << "\nМеню команд для хеш-таблицы" << endl;
    cout << "1. INSERT <key> <value> - добавить элемент" << endl;
    cout << "2. GET <key> - получить значение по ключу" << endl;
    cout << "3. CONTAINS <key> - проверить наличие ключа" << endl;
    cout << "4. DEL <key> - удалить элемент по ключу" << endl;
    cout << "5. CLEAR - очистить таблицу" << endl;
    cout << "6. STATS - показать статистику (только для открытой адресации)" << endl;
    cout << "7. EXIT - выйти из программы" << endl;
    cout << "Введите команду: ";
}

void processHashTableCommand(HashTable& ht, const string& command) {
    stringstream ss(command);
    string cmd, key, value;
    
    ss >> cmd;
    
    if (cmd == "INSERT" || cmd == "insert") {
        ss >> key >> value;
        if (!key.empty() && !value.empty()) {
            HINSERT(ht, key, value);
            cout << "Добавлено: " << key << " -> " << value << endl;
        } else {
            cout << "Ошибка: введите ключ и значение" << endl;
        }
    } else if (cmd == "GET" || cmd == "get") {
        ss >> key;
        if (!key.empty()) {
            string result = HGET(ht, key);
            if (result != "") {
                cout << "Значение для ключа " << key << ": " << result << endl;
            } else {
                cout << "Ключ " << key << " не найден" << endl;
            }
        } else {
            cout << "Ошибка: введите ключ" << endl;
        }
    } else if (cmd == "CONTAINS" || cmd == "contains") {
        ss >> key;
        if (!key.empty()) {
            if (HCONTAINS(ht, key)) {
                cout << "Ключ " << key << " существует" << endl;
            } else {
                cout << "Ключ " << key << " не существует" << endl;
            }
        } else {
            cout << "Ошибка: введите ключ" << endl;
        }
    } else if (cmd == "DEL" || cmd == "del") {
        ss >> key;
        if (!key.empty()) {
            if (HCONTAINS(ht, key)) {
                HDEL(ht, key);
                cout << "Ключ " << key << " удален" << endl;
            } else {
                cout << "Ключ " << key << " не найден" << endl;
            }
        } else {
            cout << "Ошибка: введите ключ" << endl;
        }
    } else if (cmd == "CLEAR" || cmd == "clear") {
        HCLEAR(ht);
        cout << "Таблица очищена" << endl;
    } else {
        cout << "Неизвестная команда: " << cmd << endl;
    }
}

void processHashTableOpenCommand(HashTableOpen& ht, const string& command) {
    stringstream ss(command);
    string cmd, key, value;
    
    ss >> cmd;
    
    if (cmd == "INSERT" || cmd == "insert") {
        ss >> key >> value;
        if (!key.empty() && !value.empty()) {
            HOPEN_INSERT(ht, key, value);
            cout << "Добавлено: " << key << " -> " << value << endl;
        } else {
            cout << "Ошибка: введите ключ и значение" << endl;
        }
    } else if (cmd == "GET" || cmd == "get") {
        ss >> key;
        if (!key.empty()) {
            string result = HOPEN_GET(ht, key);
            if (result != "") {
                cout << "Значение для ключа " << key << ": " << result << endl;
            } else {
                cout << "Ключ " << key << " не найден" << endl;
            }
        } else {
            cout << "Ошибка: введите ключ" << endl;
        }
    } else if (cmd == "CONTAINS" || cmd == "contains") {
        ss >> key;
        if (!key.empty()) {
            if (HOPEN_CONTAINS(ht, key)) {
                cout << "Ключ " << key << " существует" << endl;
            } else {
                cout << "Ключ " << key << " не существует" << endl;
            }
        } else {
            cout << "Ошибка: введите ключ" << endl;
        }
    } else if (cmd == "DEL" || cmd == "del") {
        ss >> key;
        if (!key.empty()) {
            if (HOPEN_CONTAINS(ht, key)) {
                HOPEN_DEL(ht, key);
                cout << "Ключ " << key << " удален" << endl;
            } else {
                cout << "Ключ " << key << " не найден" << endl;
            }
        } else {
            cout << "Ошибка: введите ключ" << endl;
        }
    } else if (cmd == "CLEAR" || cmd == "clear") {
        HOPEN_CLEAR(ht);
        cout << "Таблица очищена" << endl;
    } else if (cmd == "STATS" || cmd == "stats") {
        HOPEN_PRINT_STATS(ht);
    } else {
        cout << "Неизвестная команда: " << cmd << endl;
    }
}

int main() {
    cout << "Программа для работы с хеш-таблицами" << endl;
    cout << "Выберите тип хеш-таблицы:" << endl;
    cout << "1. Закрытая адресация (цепочка)" << endl;
    cout << "2. Открытая адресация (линейный пробинг)" << endl;
    cout << "Ваш выбор (1 или 2): ";
    
    int choice;
    cin >> choice;
    cin.ignore(); // очистить буфер после ввода числа
    
    if (choice == 1) {
        cout << "Создана хеш-таблица с закрытой адресацией" << endl;
        
        HashTable ht;
        HCREATE(ht);
        
        string command;
        while (true) {
            printMenu();
            getline(cin, command);
            
            if (command == "EXIT" || command == "exit") {
                cout << "Выход из программы..." << endl;
                break;
            }
            
            processHashTableCommand(ht, command);
        }
        
        HCLEAR(ht);
    } else if (choice == 2) {
        cout << "Создана хеш-таблица с открытой адресацией" << endl;
        
        HashTableOpen ht;
        HOPEN_CREATE(ht);
        
        string command;
        while (true) {
            printMenu();
            getline(cin, command);
            
            if (command == "EXIT" || command == "exit") {
                cout << "Выход из программы..." << endl;
                break;
            }
            
            processHashTableOpenCommand(ht, command);
        }
        
        HOPEN_CLEAR(ht);
    } else {
        cout << "Неверный выбор!" << endl;
    }
    
    return 0;
}