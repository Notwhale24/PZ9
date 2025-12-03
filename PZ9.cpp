#include <iostream>
#include <vector>
#include <typeinfo>
#include <stdexcept>
#include <cmath>
#include <string>
#include <type_traits>

template<typename T>
class MyArray {
private:
    std::vector<T> data;
    
public:
    // Конструкторы
    MyArray() = default;
    
    explicit MyArray(size_t size) : data(size) {}
    
    explicit MyArray(const std::vector<T>& vec) : data(vec) {}
    
    MyArray(const MyArray& other) = default;
    
    // Получение размера
    [[nodiscard]] size_t size() const {
        return data.size();
    }
    
    // Получение элемента
    T get(size_t index) const {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
    
    // Сеттер общего назначения
    void set(size_t index, const T& value) {
        if (index >= data.size()) {
            data.resize(index + 1);
        }
        data[index] = value;
    }
    
    // Специальный сеттер для числовых типов с проверкой
    template<typename U = T>
    typename std::enable_if<std::is_arithmetic<U>::value>::type
    setWithCheck(size_t index, const U& value, const U& minValue, const U& maxValue) {
        if (index >= data.size()) {
            data.resize(index + 1);
        }
        
        if (value < minValue || value > maxValue) {
            if constexpr (std::is_integral<U>::value) {
                throw std::invalid_argument("Value " + std::to_string(value) + 
                                          " is out of allowed range [" + 
                                          std::to_string(minValue) + ", " + 
                                          std::to_string(maxValue) + "]");
            } else if constexpr (std::is_floating_point<U>::value) {
                char buffer[256];
                snprintf(buffer, sizeof(buffer), 
                        "Value %.2f is out of allowed range [%.2f, %.2f]",
                        static_cast<double>(value), 
                        static_cast<double>(minValue), 
                        static_cast<double>(maxValue));
                throw std::invalid_argument(buffer);
            } else {
                throw std::invalid_argument("Value is out of allowed range");
            }
        }
        
        data[index] = value;
    }
    
    // Перегрузка оператора
    T& operator[](size_t index) {
        return data[index];
    }
    
    const T& operator[](size_t index) const {
        return data[index];
    }
    
    // Безопасный доступ
    T& at(size_t index) {
        return data.at(index);
    }
    
    const T& at(size_t index) const {
        return data.at(index);
    }
    
    // Вычисление евклидова расстояния между массивами
    template<typename U = T>
    typename std::enable_if<std::is_arithmetic<U>::value, double>::type
    euclideanDistance(const MyArray<U>& other) const {
        if (data.size() != other.size()) {
            throw std::invalid_argument("Arrays must have the same size. Got: " + 
                                       std::to_string(data.size()) + " and " + 
                                       std::to_string(other.size()));
        }
        
        double sum = 0.0;
        for (size_t i = 0; i < data.size(); ++i) {
            double diff = static_cast<double>(data[i]) - static_cast<double>(other[i]);
            sum += diff * diff;
        }
        
        return std::sqrt(sum);
    }
    
    // Перегрузка оператора вывода
    friend std::ostream& operator<<(std::ostream& os, const MyArray<T>& arr) {
        os << "[";
        for (size_t i = 0; i < arr.data.size(); ++i) {
            os << arr.data[i];
            if (i != arr.data.size() - 1) {
                os << ", ";
            }
        }
        os << "]";
        return os;
    }
};

// Пример использования
int main() {
    try {
        // Тестирование с целыми числами
        std::cout << "=== Testing with integers ===" << std::endl;
        MyArray<int> intArr1({1, 2, 3, 4, 5});
        MyArray<int> intArr2({5, 4, 3, 2, 1});
        
        std::cout << "Array 1: " << intArr1 << std::endl;
        std::cout << "Array 2: " << intArr2 << std::endl;
        std::cout << "Size of array 1: " << intArr1.size() << std::endl;
        
        double dist = intArr1.euclideanDistance(intArr2);
        std::cout << "Euclidean distance: " << dist << std::endl;
        
        // Использование сеттера с проверкой
        intArr1.setWithCheck(2, 10, 0, 100); // Допустимое значение
        std::cout << "After setWithCheck (valid): " << intArr1 << std::endl;
        
        try {
            intArr1.setWithCheck(3, 150, 0, 100); // Недопустимое значение
        } catch (const std::invalid_argument& e) {
            std::cout << "Caught expected exception: " << e.what() << std::endl;
        }
        
        // Тестирование с плавающей точкой
        std::cout << "\n=== Testing with doubles ===" << std::endl;
        MyArray<double> doubleArr1({1.1, 2.2, 3.3});
        MyArray<double> doubleArr2({3.3, 2.2, 1.1});
        
        std::cout << "Array 1: " << doubleArr1 << std::endl;
        std::cout << "Array 2: " << doubleArr2 << std::endl;
        
        double doubleDist = doubleArr1.euclideanDistance(doubleArr2);
        std::cout << "Euclidean distance: " << doubleDist << std::endl;
        
        doubleArr1.setWithCheck(0, 5.5, 0.0, 10.0);
        std::cout << "After setWithCheck for double: " << doubleArr1 << std::endl;
        
        try {
            doubleArr1.setWithCheck(1, 15.5, 0.0, 10.0); // Недопустимое значение
        } catch (const std::invalid_argument& e) {
            std::cout << "Caught expected exception for double: " << e.what() << std::endl;
        }
        
        // Тестирование с нечисловыми типами
        std::cout << "\n=== Testing with strings ===" << std::endl;
        MyArray<std::string> strArr1({"hello", "world"});
        MyArray<std::string> strArr2({"test", "array"});
        
        std::cout << "Array 1: " << strArr1 << std::endl;
        std::cout << "Array 2: " << strArr2 << std::endl;
        
        strArr1.set(0, "modified");
        std::cout << "After set: " << strArr1 << std::endl;
        
        std::cout << "Element at index 1: " << strArr1.get(1) << std::endl;
        
        // Тестирование ошибок
        std::cout << "\n=== Testing error cases ===" << std::endl;
        
        // Разные размеры
        MyArray<int> arr1({1, 2, 3});
        MyArray<int> arr2({1, 2});
        
        try {
            double errorDist = arr1.euclideanDistance(arr2);
            std::cout << "Distance: " << errorDist << std::endl;
        } catch (const std::invalid_argument& e) {
            std::cout << "Caught size mismatch: " << e.what() << std::endl;
        }
        
        // Пустой массив
        MyArray<int> emptyArr;
        std::cout << "Empty array: " << emptyArr << std::endl;
        std::cout << "Empty array size: " << emptyArr.size() << std::endl;
        
        // Расстояние между пустыми массивами
        MyArray<int> emptyArr2;
        double emptyDist = emptyArr.euclideanDistance(emptyArr2);
        std::cout << "Distance between empty arrays: " << emptyDist << std::endl;
        
        // Тестирование get с неверным индексом
        try {
            int value = intArr1.get(100); // Неверный индекс
            std::cout << "Value: " << value << std::endl;
        } catch (const std::out_of_range& e) {
            std::cout << "Caught out_of_range: " << e.what() << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}