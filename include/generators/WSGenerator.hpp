//Idea del generatore: rete regolare ad anello, inserendo collegamenti riconfigurati casualmente.
//n nodi, k numero iniziale di vicini per nodo, probabilità di riconfigurazione degli archi beta (compresa tra 0 e 1).
#ifndef WSGEN_HPP
#define WSGEN_HPP

#include "GraphGenerators.hpp"

class WSGen : public GraphGenerators {

private:
    int n;
    int k;
    double beta;

public:
    WSGen(int n, int k, double beta);
    std::unique_ptr<Graph> generate(std::mt19937_64& rng) const override;
};

#endif
