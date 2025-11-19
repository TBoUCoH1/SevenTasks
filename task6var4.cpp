#include <iostream>
#include <string>
#include "include/HashTable.h"

using namespace std;

string intToRoman(int num) {
    HashTable romanTable;
    HCREATE(romanTable);
    
    HINSERT(romanTable, "1000", "M");
    HINSERT(romanTable, "900", "CM");
    HINSERT(romanTable, "500", "D");
    HINSERT(romanTable, "400", "CD");
    HINSERT(romanTable, "100", "C");
    HINSERT(romanTable, "90", "XC");
    HINSERT(romanTable, "50", "L");
    HINSERT(romanTable, "40", "XL");
    HINSERT(romanTable, "10", "X");
    HINSERT(romanTable, "9", "IX");
    HINSERT(romanTable, "5", "V");
    HINSERT(romanTable, "4", "IV");
    HINSERT(romanTable, "1", "I");
    
    // создаем массив пар
    int values[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
    int valuesCount = sizeof(values) / sizeof(values[0]);
    
    string roman = "";
    
    for (int i = 0; i < valuesCount; i++) {
        string valueStr = to_string(values[i]);
        string symbol = HGET(romanTable, valueStr);
        
        while (num >= values[i]) {
            roman += symbol;
            num -= values[i];
        }
    }
    
    HCLEAR(romanTable);
    return roman;
}

int main() {
    cout << "Преобразование в римские цифры" << endl;
    cout << "Введите число (1-3999): ";
    
    string input;
    getline(cin, input);
    
    int num = 0;
    try {
        num = stoi(input);
    } catch (const exception&) {
        cout << "Ошибка: введите корректное число" << endl;
        return 1;
    }
    
    if (num <= 0 || num > 3999) {
        cout << "Ошибка: число должно быть в диапазоне 1-3999" << endl;
        return 1;
    }
    
    string roman = intToRoman(num);
    cout << "Арабское: " << num << endl;
    cout << "Римское: " << roman << endl;
    
    return 0;
}
