#ifndef ARRAYS_H
#define ARRAYS_H

#include <iostream>
#include <cmath>
#include <type_traits>
#include <typeinfo>
#include <stdexcept>
#include <algorithm>

template <typename T>
class Array {
private:
    T* data;
    size_t size;
    
public:
    Array(size_t n) : size(n) {
        data = new T[n]();
    }
    
    Array(const Array& other) : size(other.size) {
        data = new T[size];
        std::copy(other.data, other.data + size, data);
    }
    
    ~Array() {
        delete[] data;
    }
    
    Array& operator=(const Array& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new T[size];
            std::copy(other.data, other.data + size, data);
        }
        return *this;
    }
    
    size_t getSize() const {
        return size;
    }
    
    void set(size_t index, const T& value) {
        if (index >= size) {
            throw std::out_of_range("Выход за пределы массива");
        }
        data[index] = value;
    }
    
    template <typename U = T>
    typename std::enable_if<std::is_arithmetic<U>::value, void>::type
    setChecked(size_t index, const U& value) {
        if (index >= size) {
            throw std::out_of_range("Выход за пределы массива");
        }
        data[index] = value;
    }
    
    T& operator[](size_t index) {
        if (index >= size) {
            throw std::out_of_range("Выход за пределы массива");
        }
        return data[index];
    }
    
    const T& operator[](size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Выход за пределы массива");
        }
        return data[index];
    }
};

template <typename T>
double distance(const Array<T>& arr1, const Array<T>& arr2) {
    if constexpr (std::is_arithmetic<T>::value) {
        if (arr1.getSize() != arr2.getSize()) {
            throw std::invalid_argument("Массивы должны иметь одинаковый размер");
        }
        
        double sum = 0.0;
        for (size_t i = 0; i < arr1.getSize(); ++i) {
            double diff = static_cast<double>(arr1[i]) - static_cast<double>(arr2[i]);
            sum += diff * diff;
        }
        return std::sqrt(sum);
    } else {
        throw std::bad_typeid();
    }
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const Array<T>& arr) {
    os << "[";
    for (size_t i = 0; i < arr.getSize(); ++i) {
        os << arr[i];
        if (i < arr.getSize() - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

#endif