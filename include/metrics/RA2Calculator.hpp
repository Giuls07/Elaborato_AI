//Calcolo dei punteggi RA2.
#ifndef RA2CALCULATOR_HPP
#define RA2CALCULATOR_HPP

#include "NodeScorer.hpp"

class RA2Calculator : public NodeScorer {
public:
    std::vector<double> scores(const Graph& graph) const override;
};

#endif