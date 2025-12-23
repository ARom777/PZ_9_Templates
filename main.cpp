#include <iostream>
#include "arrays.h"

int main() {
    try {
        Array<int> arr1(3);
        arr1.setChecked(0, 1);
        arr1.setChecked(1, 2);
        arr1.setChecked(2, 3);
        
        Array<int> arr2(3);
        arr2.setChecked(0, 4);
        arr2.setChecked(1, 5);
        arr2.setChecked(2, 6);
        
        std::cout << "Массив 1: " << arr1 << std::endl;
        std::cout << "Массив 2: " << arr2 << std::endl;
        
        double dist = distance(arr1, arr2);
        std::cout << "Дистанция между массивами: " << dist << std::endl;
        
        Array<std::string> strArr1(2);
        strArr1.set(0, "Привет");
        strArr1.set(1, "Пока");
        
        Array<std::string> strArr2(2);
        strArr2.set(0, "Привет");
        strArr2.set(1, "Пока");
        
        std::cout << "\nСтроковый массив 1: " << strArr1 << std::endl;
        
        try {
            double strDist = distance(strArr1, strArr2);
            std::cout << "Дитсанция: " << strDist << std::endl;
        } catch (const std::bad_typeid& e) {
            std::cout << "Ошибка: " << e.what() << " - функция вычисления дистанции недоступна для не числовых массивов" << std::endl;
        }
        
        std::cout << "А тут задаем массивы разных значений" << std::endl;
        Array<double> arr3(2);
        Array<double> arr4(3);
        
        try {
            double dist2 = distance(arr3, arr4);
        } catch (const std::invalid_argument& e) {
            std::cout << "\nОшибка: " << e.what() << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Исключение: " << e.what() << std::endl;
    }
    
    return 0;
}