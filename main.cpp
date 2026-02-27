#include <iostream>
#include <string>
#include "Pipe.h"

template<typename T>
void printVector(const std::vector<T>& vec, const std::string& name) {
    std::cout << name << ": ";
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i];
        if (i < vec.size() - 1) std::cout << ", ";
    }
    std::cout << std::endl;
}

int main() {
    std::cout << "=== Демонстрация 1 ===" << std::endl;

    Pipeline<int> intPipeline;
    
    intPipeline.addStep("Умножить на 3", [](int x) { return x * 3; });
    intPipeline.addStep("Прибавить 4", [](int x) { return x + 4; });
    intPipeline.addStep("Вычесть 15", [](int x) { return x - 15; });
    
    std::cout << intPipeline;
    
    int inputValue = 10;
    std::cout << std::endl << "Ввод: " << inputValue << std::endl;
    std::cout << "Результат: " << intPipeline.run(inputValue) << std::endl;
    

    std::vector<int> trace = intPipeline.trace(inputValue);
    printVector(trace, "Трассировка");
    
    std::cout << std::endl << "=== Демонстрация 2 ===" << std::endl;
    
    Pipeline<std::string> stringPipeline;
    
    stringPipeline.addStep("Капсом", [](const std::string& s) {
        std::string result = s;
        for (char& c : result) {
            c = toupper(c);
        }
        return result;
    });

    stringPipeline.addStep("Добавить текст в конец", [](const std::string& s) { 
        return s + " и ещё одна проверка в конце"; 
    });
    stringPipeline.addStep("Добавить тире в начало и конец", [](const std::string& s) {
        return "---" + s + "---";
    });
    
    std::string strInput = "proverka";
    std::cout << "Ввод: \"" << strInput << "\"" << std::endl;
    std::cout << "Результат: \"" << stringPipeline.run(strInput) << "\"" << std::endl;
    
    std::cout << std::endl << "=== Демонстрация 3 ===" << std::endl;
    
    try {
        std::cout << "Шаг с пустым именем" << std::endl;
        intPipeline.addStep("", [](int x) { return x; });
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Исключение: " << e.what() << std::endl;
    }
    
    try {
        std::cout << std::endl << "Попытка удалить шаг с несуществующим индексом (100)" << std::endl;
        intPipeline.removeStep(100);
    }
    catch (const std::out_of_range& e) {
        std::cout << "Исключение: " << e.what() << std::endl;
    }
    
    return 0;
}