#ifndef DFS_h
#define DFS_h
#include <iostream>
using namespace std;

bool visitado[int(5e5)];
// Podemos representar a pilha como uma função recursiva
void dfs(const vetor<vetor<int>> &grafo, int atual) {
    visitado[atual] = true;
    for (int vizinho : grafo[atual]) { // percorre os vizinhos do nodo atual
        if (visitado[vizinho]) continue; // caso já visitamos este nodo
        cout << "Do nodo " << atual << " visitamos o nodo " << vizinho << '\n';
        dfs(grafo, vizinho); // equivalente a colocar o nodo vizinho na pilha
    }
}
#endif
