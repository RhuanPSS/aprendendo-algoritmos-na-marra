#ifndef Busca_Binaria_h
#define Busca_Binaria_h
#include "../estruturas/Vetor.h"

template<typename T>
int busca_binaria(vetor<T> vet, T x) {
    // queremos encontrar a primeira posição que 'x' ocorre dado
    // um vetor ordenado
    int N = vet.size();
    int L = 0, R = N - 1;

    while (L <= R) { // enquanto o intervalo de busca não for único
        int M = (L + R) / 2; // pega o meio do intervalo
        // faz a conquista e divide a próxima busca dependendo da resposta
        if (vet[M] >= x) R = M - 1;
        else L = M + 1;
    }
    return L;
}
#endif
