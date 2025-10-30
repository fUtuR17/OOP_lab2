#include "Six.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>


// ОТЛАЖЕНО
Six::Six() : value(new unsigned char[1]{0}), length(1) { }

// ОТЛАЖЕНО
Six::Six(const size_t &n, unsigned char t) : value(nullptr), length(n) {
        // try{
            if (n < 1) throw std::invalid_argument("Длина числа должна быть натуральным числом");
            length = n;
            if (t > 5) throw std::invalid_argument("Число должно быть в 6-ти ричной системе");
            if (t > 0) {
                value = new unsigned char[length];
                for (size_t i = 0; i < length; i++)
                {
                    value[i] = t;
                }
            }else
            {
                value = new unsigned char;
                value[0] = 0;
                length = 1;
            }
        // } catch (const std::invalid_argument &e){
        //     std::cout << "Ошибка аргумента: " << e.what() << std::endl;
        // }
        
    }

// ОТЛАЖЕНО
Six:: Six(const std::initializer_list<unsigned char> &items) : value(nullptr), length(0) {

        std::vector<unsigned char> vec(items);
        // Избавление от незначащих нулей
        // j - индекс первой ненулевой цифры
        size_t j = 0;
        while ((j < vec.size()) && (vec[j] == 0)){
            j += 1;
        }
        if (j == vec.size()){
            value = new unsigned char;
            value[0] = 0;
            length = 1;
            return;
        }
        
        for (size_t i = j; i < vec.size(); i++) {
            if (vec[i] > 5) {
                throw std::invalid_argument("Список должен содержать только цифры от 0 до 5");
            }
        }
        
        length = vec.size() - j;
        value = new unsigned char[length];
        
        for (size_t i = 0; i < length; i++) {
            value[i] = vec[vec.size() - 1 - i];
        }
}

Six:: Six(const std::string &t) : value(nullptr), length(0) {
        // try {
            if (t.empty()) throw std::invalid_argument("Строка не должна быть пустой");
            
            int j = 0;
            while (t[j] == '0'){
                j += 1;
            }
            
            if (j == t.size()){
                value = new unsigned char;
                value[0] = 0;
                length = 1;
                return;
            }
            else
           for (size_t i = j; i < t.size(); i++) {
                if (t[i] < '0' || t[i] > '5') {
                    throw std::invalid_argument("Строка должна содержать только цифры от 0 до 5");
                }
            }
            
            length = t.size() - j;
            value = new unsigned char[length];
            
            for (size_t i = 0; i < length; i++) {
                value[i] = t[t.size() - 1 - i] - '0'; 
            }
        }
        // } catch (const std::invalid_argument& e) {
        //     delete[] value;
        //     value = nullptr;
        //     std::cout << "Ошибка аргумента: " << e.what() << std::endl;
        //     }


// === Конструктор копирования ===
Six:: Six (const Six& other) : value(new unsigned char[other.length]), length(other.length){
        length = other.get_length();
        value = new unsigned char[length];
        const unsigned char* other_value = other.get_value();
        for (size_t i = 0; i < length; i++)
        {
            value[i] = other_value[i];
        }
    }

// === Конструктор перемещения ===

Six:: Six(Six&& other) noexcept : value(other.value), length(other.length) {

        // Экзепмляр класса может видеть private атрибуты и методы другого экзмепляра того же класса
        value = other.value;
        length = other.length;

        // Не нужно очищать выделенную в other память, ей теперь владеет value
        other.value = nullptr;
        other.length = 0;
    }
    
// === Деструктор ===
Six:: ~Six() noexcept {
        delete[] value;
    }

// === Арифметические операции ===
Six Six::sum(Six &other){
    size_t length1 = this->get_length();
    size_t length2 = other.get_length();
    size_t border = std::min(length1, length2);
    size_t current_size = std::max(length1, length2);
    
    const unsigned char* const value1 = this->get_value();
    const unsigned char* const value2 = other.get_value();
    unsigned char* new_value = new unsigned char[current_size];
    
    unsigned char remainder = 0;
    unsigned char sm = 0;
    size_t i = 0;
    
    for (i; i < border; i++)
    {
        sm = value1[i] + value2[i] + remainder;
        new_value[i] = sm % 6;
        remainder = sm / 6;
    }
    
    while (i < current_size)
    {
        sm = ((length1 > length2) ? value1[i] : value2[i]) + remainder;
        new_value[i] = sm % 6;
        remainder = sm / 6;
        i++;
    }

    // Если после прохода остался перенос, добавляем новый разряд
    if (remainder > 0)
    {
        current_size += 1;
        unsigned char* temp_new_value = new unsigned char[current_size];
        for (size_t j = 0; j < current_size - 1; j++)
        {
            temp_new_value[j] = new_value[j];
        }
        temp_new_value[current_size - 1] = remainder;
        delete[] new_value;
        new_value = temp_new_value;
    }
    
        // Перевод в строку в прямой записи
        std::string s;
        for (int i = current_size - 1 ; i >= 0; i--) {
            s += '0' + new_value[i];
        }
        delete[] new_value;
        new_value = nullptr;
        // Инициализация возвращаемого объекта
        Six result_number = Six(s);
        return result_number;
        
    }

Six Six::difference(Six &other){
    // try{
    if (this->less(other)) {
        throw std::invalid_argument("Отрицательные числа не поддерживаются");
    }
        
    size_t length1 = this->get_length();
    size_t length2 = other.get_length();
    size_t border = std::min(length1, length2);
    size_t current_size = std::max(length1, length2);
        
    const unsigned char* const value1 = this->get_value();
    const unsigned char* const value2 = other.get_value();
    unsigned char* new_value = new unsigned char[current_size];

    // Создание изменяемой копии уменьшаемого
    unsigned char* editable_value1 = new unsigned char[length1];
    for (size_t i = 0; i < length1; i++) {
        editable_value1[i] = value1[i];
    }

    size_t i = 0;
    unsigned char raz = 0;

    // Логика вычитания
    for (i; i < border; i++) {
        if (editable_value1[i] < value2[i]) {
            size_t j = i + 1;
            while (editable_value1[j] == 0) {
                j += 1;
            }
            editable_value1[j] -= 1;
            j -= 1;
            for (j; j > i; j--) {
                editable_value1[j] = 5;
            }
            raz = 6 + editable_value1[i] - value2[i];
        } else {
            raz = editable_value1[i] - value2[i];
        }
        new_value[i] = raz;
    }
        
    // Перепись оставшейся части числа
    for (i; i < length1; i++) {
        new_value[i] = editable_value1[i];
    }

    // Перевод в строку в прямой записи
    std::string s;
    for (int k = current_size - 1; k >= 0; k--) {
        s += '0' + new_value[k];
    }

    delete[] new_value;
    new_value = nullptr;
    delete[] editable_value1;
    editable_value1 = nullptr;

    // Инициализация возвращаемого объекта
    Six result_number = Six(s);
    return result_number;
// } catch (const std::invalid_argument& e) {
//         std::cout << "Ошибка аргумента: " << e.what() << std::endl;
// }
    }
Six Six::copy(){
    unsigned char* new_value = new unsigned char[length];
    const unsigned char* value = this->get_value();
    for (size_t i = 0; i < length; i++)
    {
        new_value[i] = value[i];
    }

    std::string s;
    for (int i = length - 1 ; i >= 0; i--) {
        s += '0' + new_value[i];
    }
    delete[] new_value;
    new_value = nullptr;

    // Инициализация возвращаемого объекта
    Six result_number = Six(s);
    return result_number;
}

bool Six::greater(const Six &other){
    size_t length1 = this->get_length();
    size_t length2 = other.get_length();
    if (length1 < length2){
        return false;
    }
    if (length1 > length2){
        return true;
    }
    const unsigned char* value1 = this->get_value();
    const unsigned char* value2 = other.get_value();

    // int т.к size_t неотрицателен
    for (int i = length1 - 1; i >= 0; i--)
    {
        if (value1[i] < value2[i]) return false;
        if (value1[i] > value2[i]) return true;
    }
    return false;
    }

bool Six::less(const Six &other){
    size_t length1 = this->get_length();
    size_t length2 = other.get_length();
    if (length1 > length2){
        return false;
    }
    if (length1 < length2){
        return true;
    }
    const unsigned char* value1 = this->get_value();
    const unsigned char* value2 = other.get_value();

    for (int i = length1 - 1; i >= 0; i--)
    {
        if (value1[i] > value2[i]) return false;
        if (value1[i] < value2[i]) return true;
    }
    return false;
    }

bool Six::equal(Six &other){
    size_t length1 = this->get_length();
    size_t length2 = other.get_length();
    const unsigned char* value1 = this->get_value();
    const unsigned char* value2 = other.get_value();
    if (length1 != length2) return false;

    for (size_t i = 0; i < length1; i++)
    {
        if (value1[i] != value2[i]) return false;
    }
    return true;

}

// === Геттеры ===

size_t Six::get_length() const {
    return this->length;
}

// Первый const - по ссылке нельзя изменить значение, второй - сам метод не может влиять на объект
const unsigned char* Six::get_value() const {
    return this->value;
}

void Six:: print_value() const{
    for (int i = length - 1; i >= 0; i--)
    {
        std::cout << static_cast<int>(value[i]);
    }
    std::cout << std::endl;
}

void Six:: print_length() const{
    std::cout << length << std::endl;
}
