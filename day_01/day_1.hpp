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

        {
            int i = 0;
            int v = 0;
            std::ranges::for_each(sequence, [&](auto& f) { v += f; values[i] = v; ++i; });
        }
        
        // each index is the value after applying the delta.
        // 0 must therefore be handled as special: if the last value is zero, that's actually the first that happens twice
        // Because I can't be bothered to map it to a size+1 vector to account for the 0 and introduce a billion off by one issues.
        if (values.back() == 0) {
            std::cout << "special case\n";
            reportSolution(0);
            return;
        }

        // std::ranges::for_each(values, [](auto& z){ std::cout << z << "\n"; });

        int cycle_delta = values.back();

        // for each entry i, find lowest N such that V[i] + cycle_delta * N = some V[j].
        // min(i) is the winner.

        // 3 + (4 * N) == 11
        // cd*N = Vj - Vi
        // N = (Vj - Vi) / cd; where N must be integer.
        std::vector<int> best_score_per_index ( values.size(), 1 << 30 );
        
        for (int i = 0; i < values.size(); ++i) {
            for (int j = 0; j < values.size(); ++j) {
                if (j == i) continue;
                
                double N = (values[j] - values[i]) / static_cast<double>(cycle_delta);
                if (N >= 0 && static_cast<int>(N) == N) {
                    best_score_per_index[i] = std::min(best_score_per_index[i], static_cast<int>(N));

                    if (N == 0) { // because of the ordering we take, first time this happens it MUST be the best solution.
                        reportSolution(values[i]);
                        return;
                    }
                }
            }
        }

        int best = std::ranges::min(best_score_per_index);
        for (int i = 0; i < best_score_per_index.size(); ++i) {
            if (best_score_per_index[i] == best) {
                reportSolution(values[i] + best * cycle_delta);
                return;
            }
        }
        
        throw std::logic_error("No solution");
    }

    void parseBenchReset() override {
        sequence.clear();
    }

    private:
    std::vector<int> sequence;
};

} // namespace

#undef DAY