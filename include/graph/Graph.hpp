#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <memory>
#include <cstddef> //Libreria che contiene la definizione di std::size_t.

class Graph {
public:
    //Distruttore virtuale per permettere la corretta distruzione degli oggetti
    //derivati, utilizzando il comportamento predefinito.
    virtual ~Graph() = default;
    virtual int numNodes() const = 0;
    virtual int numEdges() const = 0;
    virtual int degree(int u) const = 0;
    virtual bool hasEdge(int u, int v) const = 0;
    virtual void addEdge(int u, int v) = 0;
    virtual void removeEdge(int u, int v) = 0;
    //Invece di cancellare fisicamente un nodo dalla struttura dati, viene contrassegnato come inattivo.
    //Si evita di rimuovere nodi.
    virtual bool isActive(int u) const = 0;
    virtual void setActive(int u, bool active) = 0;
    virtual void activeNeighbors(int u, std::vector<int>& out) const = 0;
    virtual std::unique_ptr<Graph> clone() const = 0;
    //Stima della memoria occupata dalla rappresentazione del grafo.
    virtual std::size_t memoryBytes() const = 0;
};

#endif
