#include "graph/ListGraph.hpp"

#include <stdexcept>
#include <memory>
#include <vector>
#include <cstddef>


//Costruttore: crea un grafo con n nodi, inizialmente tutti attivi e senza archi.
ListGraph::ListGraph(int n) : neighbors(n >= 0 ? static_cast<std::size_t>(n) : 0),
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
void ListGraph::validateNode(int u) const {
    if (u < 0 || static_cast<std::size_t>(u) >= neighbors.size()) {
        throw std::out_of_range(
            "Indice del nodo non valido"
        );
    }
}


//Restituisce il numero totale di nodi, inclusi quelli inattivi.
int ListGraph::numNodes() const {
    return static_cast<int>(neighbors.size());
}


//Restituisce il numero totale di archi memorizzati, compresi quelli dei nodi inattivi.
int ListGraph::numEdges() const {
    return edgeCount;
}


//Verifica se esiste un arco tra u e v.
bool ListGraph::hasEdge(int u, int v) const {
    validateNode(u);
    validateNode(v);

    for (int neighbor : neighbors[u]) {
        if (neighbor == v) {
            return true;
        }
    }

    return false;
}


//Inserisce un arco non orientato tra u e v.
//Non permette autoarchi o archi duplicati.
void ListGraph::addEdge(int u, int v) {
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

    //Inserisce il collegamento in entrambe le liste di adiacenza.
    neighbors[u].push_back(v);

    //Per il secondo inserimento in lista effettuiamo un controllo di corretta riuscita,
    //avendo già fatto un'operazione di modifica.
    //Se l'operazione fallisce, si ripristina lo stato iniziale della prima lista rimuovendo l'elemento inserito.
    try {
        neighbors[v].push_back(u);
    }
    catch (...) {
        neighbors[u].pop_back();
        throw;
    }

    //Un arco non orientato viene contato una sola volta.
    ++edgeCount;
}


//Rimuove un arco non orientato tra u e v.
void ListGraph::removeEdge(int u, int v) {
    validateNode(u);
    validateNode(v);

    //Elimina v dalla lista dei vicini di u.
    auto removed = std::erase(neighbors[u], v); //erase restituisce il numero di elementi eliminati. Fa parte della libreria vector.

    //Se l'arco esisteva, elimina anche il collegamento inverso.
    if (removed > 0) {
        std::erase(neighbors[v], u);

        //Aggiorna il numero di archi.
        --edgeCount;
    }
}


//Verifica se un nodo è attivo. 1 indica attivo, 0 indica inattivo.
bool ListGraph::isActive(int u) const {
    validateNode(u);

    return active[u] != 0; //Torna true se active[u] è uguale a 1 e dunque il nodo è attivo, false altrimenti.
}


//Modifica lo stato di attivazione di un nodo.
void ListGraph::setActive(int u, bool state) {
    validateNode(u);

    active[u] = state ? 1 : 0;
}


//Restituisce il numero di vicini attivi del nodo u. Se u è inattivo, restituisce zero.
int ListGraph::degree(int u) const {
    validateNode(u);

    if (!isActive(u)) {
        return 0;
    }

    int count = 0;

    for (int v : neighbors[u]) {
        if (isActive(v)) {
            ++count;
        }
    }

    return count;
}


//Inserisce nel vettore out soltanto i vicini attivi del nodo u. Il vettore viene svuotato prima dell'uso.
void ListGraph::activeNeighbors(int u, std::vector<int>& out) const {
    validateNode(u);

    out.clear();

    //Un nodo inattivo non ha vicini nella rete attiva.
    if (!isActive(u)) {
        return;
    }

    for (int v : neighbors[u]) {
        if (isActive(v)) {
            out.push_back(v);
        }
    }
}


//Crea una copia del grafo. Utilizza il costruttore di copia generato dal compilatore.
std::unique_ptr<Graph> ListGraph::clone() const {
    return std::make_unique<ListGraph>(*this);
}


//Restituisce una stima della memoria occupata dalla rappresentazione tramite liste di adiacenza.
std::size_t ListGraph::memoryBytes() const {
    //Memoria occupata dall'oggetto ListGraph. Comprende gli attributi, ma non la memoria dinamica allocata dai vettori.
    std::size_t bytes = sizeof(*this);

    //Memoria dinamica del vettore esterno.
    bytes += neighbors.capacity() * sizeof(std::vector<int>);

    //Memoria dinamica delle singole liste di adiacenza.
    for (const auto& list : neighbors) {
        bytes += list.capacity() * sizeof(int);
    }

    //Memoria dinamica del vettore degli stati.
    bytes += active.capacity() * sizeof(char);

    return bytes;
}
