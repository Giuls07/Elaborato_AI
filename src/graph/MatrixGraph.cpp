#include "graph/MatrixGraph.hpp"

#include <stdexcept>
#include <memory>
#include <vector>
#include <cstddef>


//Costruttore: crea un grafo con n nodi, inizialmente tutti attivi e senza archi.
MatrixGraph::MatrixGraph(int n): n(n),
                                 matrix(n >= 0 ? static_cast<std::size_t>(n) *static_cast<std::size_t>(n) : 0, 0),
                                 active(n >= 0 ? static_cast<std::size_t>(n) : 0, 1),
                                 edgeCount(0)
{
    if (n < 0) {
        throw std::invalid_argument(
            "Il numero di nodi non puo' essere negativo"
        );
    }
}


//Verifica che l'identificativo del nodo sia valido.
void MatrixGraph::validateNode(int u) const {
    if (u < 0 || u >= n) {
        throw std::out_of_range(
            "Indice del nodo non valido"
        );
    }
}


//Converte le coordinate della matrice in un indice del vettore monodimensionale. Si parte a contare gli indici da 0.
std::size_t MatrixGraph::index(int u, int v) const {
    return static_cast<std::size_t>(u) * static_cast<std::size_t>(n) + static_cast<std::size_t>(v);
}


//Restituisce il numero totale di nodi, inclusi quelli inattivi.
int MatrixGraph::numNodes() const {
    return n;
}


//Restituisce il numero totale di archi memorizzati, compresi quelli dei nodi inattivi.
int MatrixGraph::numEdges() const {
    return edgeCount;
}


//Verifica se esiste un arco tra u e v.
bool MatrixGraph::hasEdge(int u, int v) const {
    validateNode(u);
    validateNode(v);

    return matrix[index(u, v)] != 0;
}


//Inserisce un arco non orientato tra u e v.
//Non permette autoarchi o archi duplicati.
void MatrixGraph::addEdge(int u, int v) {
    validateNode(u);
    validateNode(v);

    //Evita gli autoarchi.
    if (u == v) {
        return;
    }

    //Evita l'inserimento di archi duplicati.
    if (hasEdge(u, v)) {
        return;
    }

    //Inserisce il collegamento in entrambe le posizioni della matrice.
    matrix[index(u, v)] = 1;
    matrix[index(v, u)] = 1;

    //Un arco non orientato viene contato una sola volta.
    ++edgeCount;
}


//Rimuove un arco non orientato tra u e v.
void MatrixGraph::removeEdge(int u, int v) {
    validateNode(u);
    validateNode(v);

    //Se l'arco non esiste, non modifica nulla.
    if (!hasEdge(u, v)) {
        return;
    }

    //Elimina il collegamento in entrambe le posizioni della matrice.
    matrix[index(u, v)] = 0;
    matrix[index(v, u)] = 0;

    //Aggiorna il numero di archi.
    --edgeCount;
}


//Verifica se un nodo è attivo. 1 indica attivo, 0 indica inattivo.
bool MatrixGraph::isActive(int u) const {
    validateNode(u);

    return active[u] != 0;
}


//Modifica lo stato di attivazione di un nodo.
void MatrixGraph::setActive(int u, bool state) {
    validateNode(u);

    active[u] = state ? 1 : 0;
}


//Restituisce il numero di vicini attivi del nodo u. Se u è inattivo, restituisce zero.
int MatrixGraph::degree(int u) const {
    validateNode(u);

    if (!isActive(u)) {
        return 0;
    }

    int count = 0;

    //Scorre tutti i possibili vicini del nodo u.
    for (int v = 0; v < n; ++v) {
        if (matrix[index(u, v)] != 0 && isActive(v)) {
            ++count;
        }
    }

    return count;
}


//Inserisce nel vettore out soltanto i vicini attivi del nodo u. Il vettore viene svuotato prima dell'uso.
void MatrixGraph::activeNeighbors(int u, std::vector<int>& out) const {
    validateNode(u);

    out.clear();

    //Un nodo inattivo non ha vicini nella rete attiva.
    if (!isActive(u)) {
        return;
    }

    //Scorre tutti i possibili vicini del nodo u.
    for (int v = 0; v < n; ++v) {
        if (matrix[index(u, v)] != 0 && isActive(v)) {
            out.push_back(v);
        }
    }
}


//Crea una copia indipendente del grafo. Utilizza il costruttore di copia generato dal compilatore.
std::unique_ptr<Graph> MatrixGraph::clone() const {
    return std::make_unique<MatrixGraph>(*this);
}


//Restituisce una stima della memoria occupata dalla rappresentazione tramite matrice di adiacenza.
std::size_t MatrixGraph::memoryBytes() const {
    //Memoria occupata dall'oggetto MatrixGraph. Comprende gli attributi, ma non la memoria dinamica allocata dai vettori.
    std::size_t bytes = sizeof(*this);

    //Memoria dinamica del vettore che rappresenta la matrice.
    bytes += matrix.capacity() * sizeof(unsigned char);

    //Memoria dinamica del vettore degli stati.
    bytes += active.capacity() * sizeof(char);

    return bytes;
}