#pragma once

// This is where you would write your solution. You will probably not need a .cpp file.

#include <iostream>

#include "../util/Day.hpp"
#include "../util/macros.hpp"

#define DAY 1

NAMESPACE_DEF(DAY) {

CLASS_DEF(DAY) {
    public:
    DEFAULT_CTOR_DEF(DAY)

    void parse(std::ifstream &input) override {
        while (! input.eof()) {
            int x;
            input >> x;
            sequence.emplace_back(x);
        }
    }

    void v1() const override {
        int i = 0;
        std::ranges::for_each(sequence, [&](auto& v) { i+= v; });
        reportSolution(i);
    }

    void v2() const override {
        std::vector<int> values (sequence.size());

        int i = 0;
        int v = 0;
        std::ranges::for_each(sequence, [&](auto& f) { v += f; values[i] = v; ++i; });
        // each index is the value after applying the delta.
        // 0 must therefore be handled as special: if the last value is zero, that's actually the first that happens twice
        // Because I can't be bothered to map it to a size+1 vector to account for the 0 and introduce a billion off by one issues.
        if (values.back() == 0) {
            std::cout << "special case\n";
            reportSolution(0);
            return;
        }

        std::ranges::for_each(values, [](auto& z){ std::cout << z << "\n"; });

        int cycle_delta = values.back();
        auto copy = values;
        int value = 0;
        bool found = false;
        while (! found) {
            std::ranges::for_each(copy, [&](int& f) { f += cycle_delta; std::cout << " add " << f << "\n"; });

            for (auto& x : copy) {
                for (auto& y : values) {
                    if (x == y) {
                        std::cout << "cmp" << x << ", " << y << "\n";
                        value = x;
                        found = true;
                        goto exit; // ...
                    }
                }
            }
            exit:;
        }
        
        reportSolution(value);
    }

    void parseBenchReset() override {
        sequence.clear();
    }

    private:
    std::vector<int> sequence;
};

} // namespace

#undef DAY