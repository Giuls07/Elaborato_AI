//Calcolo dei punteggi NBC.
#ifndef NBCCALCULATOR_HPP
#define NBCCALCULATOR_HPP

#include "NodeScorer.hpp"

class NBCCalculator : public NodeScorer {
public:
    std::vector<double> scores(const Graph& graph) const override;
};

#endif
