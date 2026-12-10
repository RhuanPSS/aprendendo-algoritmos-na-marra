
# BFS — Busca em Largura

> **B**readth **F**irst **S**earch: **B** → *Breadth* (Largura), **F** → *First* (Primeiro), **S** → *Search* (Busca).

Código: [`BFS.h`](./BFS.h) · Exemplo de uso: [`../exemplos/BFS.cpp`](../exemplos/BFS.cpp)

---

## A ideia

A BFS explora um grafo **por camadas**: primeiro a origem, depois todos os vizinhos dela (distância 1), depois os vizinhos dos vizinhos (distância 2), e assim por diante. Ela só passa para a camada seguinte quando termina a atual.

Quem garante essa ordem é a **fila**: o primeiro nodo a entrar é o primeiro a ser processado (FIFO). Lembre-se: um elemento, ao chegar em uma fila, sempre chega no **fim** dela.

## O algoritmo

```mermaid
flowchart TD
    A([Início]) --> B[Coloca a origem na fila]
    B --> C{Fila vazia?}
    C -- Sim --> Z([Fim])
    C -- Não --> D[Pega o primeiro nodo atualmente na fila]
    D --> E[Coloca na fila seus vizinhos ainda não visitados e marca como visitado]
    E --> F[Retira o nodo da fila]
    F --> C
```

## Exemplo

Considere o grafo abaixo e a **origem = 1**:


```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef fila fill:#f5c518,stroke:#b8920f,color:#000
```

Legenda dos diagramas: 🟦 nodo sendo processado agora · 🟨 nodo na fila · ⬜ ainda não descoberto · ⬛ já visitado.

**Estado inicial:** `fila = { 1 }` · `visitados = { }`


```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef fila fill:#f5c518,stroke:#b8920f,color:#000
    class n1 fila
```


### Passo 1 — processando o nodo 1

O nodo **1** sai da fila, é marcado como visitado e enfileira os vizinhos novos: **2, 3**.

`fila = { 2, 3 }` · `visitados = { 1 }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef fila fill:#f5c518,stroke:#b8920f,color:#000
    class n1 atual
    class n2,n3 fila
```

### Passo 2 — processando o nodo 2

O nodo **2** sai da fila, é marcado como visitado e enfileira os vizinhos novos: **4**.

`fila = { 3, 4 }` · `visitados = { 1, 2 }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef fila fill:#f5c518,stroke:#b8920f,color:#000
    class n1 visitado
    class n2 atual
    class n3,n4 fila
```

### Passo 3 — processando o nodo 3

O nodo **3** sai da fila, é marcado como visitado e todos os vizinhos dele já foram visitados, então não entra ninguém na fila..

`fila = { 4 }` · `visitados = { 1, 2, 3 }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef fila fill:#f5c518,stroke:#b8920f,color:#000
    class n1,n2 visitado
    class n3 atual
    class n4 fila
```

### Passo 4 — processando o nodo 4

O nodo **4** sai da fila e é marcado como visitado. Todos os vizinhos dele já foram visitados. Não entra ninguém na fila.

`fila = {  }` · `visitados = { 1, 2, 3, 4 }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef fila fill:#f5c518,stroke:#b8920f,color:#000
    class n1,n2,n3 visitado
    class n4 atual
```

Agora a fila está vazia, então não dá para repetir os passos 2 ao 4. Isso significa que já visitamos **todos os nodos conexos à origem**. 🎉

> A ordem de visita foi `1 → 2 → 3 → 4`: primeiro a camada da origem, depois a camada 1 (`2, 3`), e por fim a camada 2 (`4`).
> Neste exemplo, cada nodo é marcado como visitado ao **sair** da fila mas o correto é marcar ao **entrar**. Consegue enxergar o motivo?

---

## Código

[`BFS.h`](./BFS.h), usando o `vetor` e a `fila` implementados no próprio repositório:

```cpp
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
```

## Complexidade

| | |
|---|---|
| **Tempo** | $O(V + E)$ — cada nodo é processado uma vez e cada aresta é olhada uma vez (duas, se o grafo for não direcionado) |
| **Espaço** | $O(V)$ — vetor `visitado` e a fila |

Aqui $V$ é o número de nodos e $E$ o de arestas. Isso vale para a **lista de adjacência** (`vetor<vetor<int>>`). Com matriz de adjacência, seria $O(V^2)$.

---
### Multi-Source BFS

Também dá para começar de **várias origens ao mesmo tempo**: é só colocar todas na fila no início. A única diferença é que partimos de várias origens. 😄

