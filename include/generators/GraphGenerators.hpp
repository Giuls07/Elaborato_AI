//L'obiettivo di questa classe astratta è generare oggetti compatibili con Graph.
#ifndef GRAPHGENERATORS_HPP
#define GRAPHGENERATORS_HPP

#include "graph/Graph.hpp"

#include <memory>
#include <random>

class GraphGenerators {
public:
    virtual ~GraphGenerators() = default;
    //Il metodo restituisce un puntatore intelligente a un grafo. Non viene specificato ListGraph oppure MatrixGraph.
    //std::mt19937_64& rng: riferimento a un generatore di numeri pseudocasuali.
    //Viene passato per riferimento per un miglior controllo della riproducibilità degli esperimenti.
    virtual std::unique_ptr<Graph> generate(std::mt19937_64& rng) const = 0;
};

#endif
