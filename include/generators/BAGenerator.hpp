//Idea del generatore: si parte da un grafo con m0 nodi a cui si aggiungono a mano a mano nuovi nodi fino ad arrivare ad n nodi.
//Di volta in volta il nuovo nodo aggiunto viene collegato a m nodi già presenti, selezionandoli casualmente con probabilità proporzionale al loro grado.
#ifndef BAGEN_HPP
#define BAGEN_HPP

#include "GraphGenerators.hpp"

class BAGen : public GraphGenerators {
private:
    int n;
    int m0;
    int m;

public:
    BAGen(int n, int m0, int m);
    std::unique_ptr<Graph> generate(std::mt19937_64& rng) const override;
};

#endif