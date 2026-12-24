//Rappresentazione del grafo tramite matrici di adiacenza.
#ifndef MATRIXGRAPH_HPP
#define MATRIXGRAPH_HPP

#include "Graph.hpp"

#include <vector>
#include <memory>
#include <cstddef>

class MatrixGraph : public Graph {
private:
    int n;
    //Vettore monodimensionale: tutti gli elementi sono in un unico blocco di memoria.
    //Scelta fatta per il benchmark tra liste e matrici.
    //La matrice deve memorizzare solo 0 (arco assente) e 1 (arco presente).
    std::vector<unsigned char> matrix;
    //Vettore dei nodi attivi: 1 attivo, 0 inattivo.
    std::vector<char> active;
    int edgeCount;
    void validateNode(int u) const;
    //Contiene la formula per convertire le coordinate della matrice in un indice del vettore monodimensionale.
    std::size_t index(int u, int v) const;

public:
    explicit MatrixGraph(int n);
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