//Interfaccia comune per le metriche.
//ScoreBasedAttack conterrà uno smart pointer a NodeScorer. La strategia di attacco potrà usare indifferentemente RA2 o NBC.
#ifndef NODESCORER_HPP
#define NODESCORER_HPP

#include "graph/Graph.hpp"

#include <vector>

class NodeScorer {
public:
    virtual ~NodeScorer() = default;
    //Il metodo restituisce un vettore contenente i punteggi dei nodi.
    //Si passa il grafo come riferimento costante poiché in questa parte non sono previste modifiche.
    //Il vettore restituito da scores() deve avere come dimensione graph.numNodes().
    virtual std::vector<double> scores(const Graph& graph) const = 0;
};

#endif