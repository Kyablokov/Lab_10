#ifndef PIPE_H
#define PIPE_H

#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <stdexcept>

template<class T>
class Pipeline {
private:
    struct Step {
        std::string name;
        std::function<T(const T&)> func;
    };
    
    std::vector<Step> steps;

public:
    Pipeline() = default;
    
    size_t size() const {return steps.size();}
    
    bool empty() const {return steps.empty();}
    
    void clear() {steps.clear();}
    
    template<class F>
    void addStep(const std::string& name, F func) {
        if (name.empty()) {
            throw std::invalid_argument("У шага должно быть имя :(");
        }
        steps.push_back({name, std::function<T(const T&)>(func)});
    }
    
    void removeStep(size_t index) {
        if (index >= steps.size()) {
            throw std::out_of_range("Слишком большой индекс");
        }
        steps.erase(steps.begin() + index);
    }
    
    T run(T value) const {
        for (const auto& step : steps) {
            value = step.func(value);
        }
        return value;
    }
    
    std::vector<T> trace(T value) const {
        std::vector<T> results;
        for (const auto& step : steps) {
            value = step.func(value);
            results.push_back(value);
        }
        return results;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Pipeline<T>& pipeline) {
        os << "Количество шагов: " << pipeline.size() << std::endl;
        os << "Шаги:" << std::endl; 
        for (size_t i = 0; i < pipeline.steps.size(); ++i) {
            os << i << ")  " << pipeline.steps[i].name << std::endl;
        }
        return os;
    }
};

#endif 