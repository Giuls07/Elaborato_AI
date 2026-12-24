//Idea del generatore: n nodi, archi inseriti con probabilità p (compresa tra 0 e 1).
#ifndef ERGEN_HPP
#define ERGEN_HPP

#include "GraphGenerators.hpp"

class ERGen : public GraphGenerators {
private:
    int n;
    double p;

public:
    ERGen(int n, double p);
    std::unique_ptr<Graph> generate(std::mt19937_64& rng) const override;
};

#endif
