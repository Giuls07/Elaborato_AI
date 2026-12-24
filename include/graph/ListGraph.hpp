//Rappresentazione del grafo tramite liste di adiacenza.
#ifndef LISTGRAPH_HPP
#define LISTGRAPH_HPP

#include "Graph.hpp"

#include <vector>
#include <memory>
#include <cstddef>

class ListGraph : public Graph {
private:
    //Vettore di vettori per raccogliere i nodi e i rispettivi vicini.
    std::vector<std::vector<int>> neighbors;
    //Vettore dei nodi attivi: 1 attivo, 0 inattivo.
    std::vector<char> active;
    //Contatore per ottimizzare il conteggio degli archi, senza dover scorrere ogni volta le liste.
    int edgeCount;
    //Metodo di supporto interno per verificare l'effettiva esistenza del nodo.
    void validateNode(int u) const;

public:
    //Passiamo al construttore il numero dei nodi ed evitiamo conversioni implicite.
    explicit ListGraph(int n);
    int numNodes() const override;
    int numEdges() const override;
    int degree(int u) const override;
    bool hasEdge(int u, int v) const override;
    void addEdge(int u, int v) override;
    void removeEdge(int u, int v) override;
    bool isActive(int u) const override;
    void setActive(int u, bool state) override;
    void activeNeighbors(int u, std::vector<int>& out) const override;
    std::unique_ptr<Graph> clone() const override;
    std::size_t memoryBytes() const override;
};

#endif
