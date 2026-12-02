#pragma once

// This is where you would write your solution. You will probably not need a .cpp file.

#include <iostream>

#include "../util/Day.hpp"
#include "../util/macros.hpp"

#define DAY 2

NAMESPACE_DEF(DAY) {

struct Box {
    std::string _data;
    std::map<char, int> histo;
    explicit Box(const std::string& data) {
        for (auto& c : data) {
            histo[c]++;
        }

        _data = data;
    }

    bool has_two_unique() {
        return std::ranges::any_of(histo, [](auto& kvp) { return kvp.second == 2; });
    }

    bool has_three_unique() {
        return std::ranges::any_of(histo, [](auto& kvp) { return kvp.second == 3; });
    }

    bool delta_of_one(Box& other) {
        if (this == &other) return false;

        int wrong_score = 0;
        for (int i = 0; i < _data.size(); ++i) {
            wrong_score += _data[i] != other._data[i];
        }

        return wrong_score == 1;
    }

    std::string common(Box& other) {
        std::string result;
        for (int i = 0; i < _data.size(); ++i) {
            if (_data[i] == other._data[i]) {
                result += _data[i];
            }
        }
        return result;
    }
};
    
CLASS_DEF(DAY) {
    public:
    DEFAULT_CTOR_DEF(DAY)

    void parse(std::ifstream &input) override {
        while (! input.eof()) {
            std::string item;
            input >> item;
            data.emplace_back(std::move(item));
        }
    }

    void v1() const override {
        int two_uniq = 0;
        int three_uniq = 0;
        
        for (auto& d : data) {
            auto b = Box(d);
            two_uniq += b.has_two_unique();
            three_uniq += b.has_three_unique();
        }
        reportSolution(two_uniq * three_uniq);
    }

    void v2() const override {
        std::vector<Box> boxes;
        for (auto& d : data) {
            boxes.emplace_back(d);
        }

        for (auto& b : boxes) {
            for (auto& c : boxes) {
                if (b.delta_of_one(c)) {
                    reportSolution(b.common(c));
                    return;
                }
            }
        }
        
        throw std::logic_error("None found");
    }

    void parseBenchReset() override {

    }

    private:
    std::vector<std::string> data;
};

} // namespace

#undef DAY