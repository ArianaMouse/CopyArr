#include <iostream>
#include <stdexcept>
#include <cstring>

class smart_array {
private:
    int* data;
    size_t size;
    size_t capacity;

    void resize() {
        std::cout << "Int()" << std::endl; //Освобождаем памяти на свободу.
        capacity *= 2;
        int* new_data = new int[capacity];

        for (size_t i = 0; i < size; i++) {
            new_data[i] = data[i];
        }

        delete[] data;
        data = new_data;
        std::cout << "Int(" << capacity << ")" << std::endl; //Обновление памяти.
    }

public:
    smart_array(size_t initial_capacity) : size(0), capacity(initial_capacity) {
        std::cout << "Int(" << capacity << ")" << std::endl;
        data = new int[capacity];
    }

    //Копирование.
    smart_array(const smart_array& other) : size(other.size), capacity(other.capacity) {
        std::cout << "Int(" << capacity << ") [copy constructor]" << std::endl;
        data = new int[capacity];
        for (size_t i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    //Копирование, присвоение.
    smart_array& operator=(const smart_array& other) {
        std::cout << "operator= called" << std::endl;

        if (this != &other) { 
            std::cout << "Int() [free old]" << std::endl;
            delete[] data;

            size = other.size;
            capacity = other.capacity;

            std::cout << "Int(" << capacity << ") [new]" << std::endl;
            data = new int[capacity];

            for (size_t i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    ~smart_array() {
        std::cout << "Int()" << std::endl;
        delete[] data;
    }

    void add_element(int value) {
        if (size >= capacity) {
            resize();
        }
        data[size++] = value;
    }

    int get_element(size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    void print() const {
        std::cout << "Array: ";
        for (size_t i = 0; i < size; i++) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }
};

int main() {
    std::cout << "First array:" << std::endl;
    smart_array arr(5);
    arr.add_element(1);
    arr.add_element(4);
    arr.add_element(155);
    arr.print();

    std::cout << "\nSecond array:" << std::endl;
    smart_array new_array(2);
    new_array.add_element(44);
    new_array.add_element(34);
    new_array.print();

    std::cout << "\nArr = new_array:" << std::endl;
    arr = new_array;
    arr.print();

    std::cout << "\nNew_array:" << std::endl;
    new_array.add_element(100);
    new_array.print();
    arr.print();

    std::cout << "\nCopy:" << std::endl;
    smart_array copy = arr;
    copy.print();

    return 0;
}