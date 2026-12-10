#ifndef BFS_h
#define BFS_h
#include <iostream>
#include "../estruturas/Vetor.h"
#include "../estruturas/Fila.h"
using namespace std;

void bfs(vetor<vetor<int>> grafo, int origem) {
    int N = grafo.size();
    vetor<bool> visitado(N, false); // tudo começa não visitado hein
    fila<int> Fila;
    visitado[origem] = true;
    Fila.push(origem);

    while (!Fila.empty()) { // while pra verificar a fila
        int atual = Fila.top(); // nodo atual
        Fila.pop(); // favor não esquecer de retirar os nodos da fila
        cout << "Do nodo " << atual << " visitamos os nodos: { ";

        for (int proximo : grafo[atual]) { // percorre os vizinhos do nodo atual
            if (visitado[proximo]) continue; // já visitamos esse vizinho, então pula ele
            visitado[proximo] = true;
            Fila.push(proximo);
            cout << proximo << " ";
        }
        cout << "}\n\n";
        if (!Fila.empty()) cout << "E continuamos a busca para o nodo " << Fila.top() << "\n";
    }
}

#endif
