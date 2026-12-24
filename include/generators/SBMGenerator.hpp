// Idea del generatore: rete modulare suddivisa in comunità.
// Si creano n nodi e si distribuiscono in numCommunities comunità.
// Ogni coppia di nodi viene collegata con una probabilità che dipende dalle comunità di appartenenza:
// pIn se i nodi appartengono alla stessa comunità,
// pOut se appartengono a comunità differenti.
#ifndef SBMGEN_HPP
#define SBMGEN_HPP

#include "GraphGenerators.hpp"

class SBMGen : public GraphGenerators {
private:
    int n;
    int numCommunities;
    double pIn;
    double pOut;

public:
    SBMGen(int n, int numCommunities, double pIn, double pOut);

    std::unique_ptr<Graph> generate(std::mt19937_64& rng) const override;
};

#endif