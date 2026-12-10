
# DFS — Busca em Profundidade

> **D**epth **F**irst **S**earch: **D** → *Depth* (Profundidade), **F** → *First* (Primeiro), **S** → *Search* (Busca).

Código: [`DFS.h`](./DFS.h) ·

---

## A ideia

O DFS explora um grafo **por nível**: primeiro a origem, depois um vizinho dela (distância 1), depois um vizinho do vizinho (distância 2), e assim por diante até que um vizinho não possua mais vizinhos. O caminho percorre o próximo nível sempre que possível.

Quem garante essa ordem é a **pilha**: o primeiro nodo a entrar é o último a ser processado (FILO). Lembre-se: um elemento, ao chegar em uma pilha, sempre chega no **início** dela.

## O algoritmo

```mermaid
flowchart TD
    A([Início]) --> B[Coloca a origem na pilha]
    B --> C[Marca o início da pilha como visitado]
	  C --> D{Nodo no início da\npilha possui algum\nvizinho ainda não visitado?}
    D -- Sim --> E[Joga o vizinho ainda não visitado na pilha]
    E --> C
    D -- Não --> F[Retira o nodo no início da pilha]
    F --> G{Pilha está vazia?}
    G -- Sim --> H[Fim]
    G -- Não --> D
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
    classDef pilha fill:#f5c518,stroke:#b8920f,color:#000
```

Legenda dos diagramas: 🟦 nodo sendo processado agora · 🟨 nodo na pilha · ⬜ ainda não descoberto · ⬛ já visitado.

**Estado inicial:** `pilha = { 1 }` · `visitados = { }`


```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef pilha fill:#f5c518,stroke:#b8920f,color:#000
    class n1 pilha
```


### Passo 1 — processando o nodo 1

É visitado o primeiro vizinho ainda não visitado de **1**. O nodo **2** é colocado na pilha.

`pilha = { 2, 1 }` · `visitados = {  }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef pilha fill:#f5c518,stroke:#b8920f,color:#000
    class n1 atual
    class n2 pilha
```

### Passo 2 — processando o nodo 2

É visitado o primeiro vizinho ainda não visitado de **2**. O nodo **4** é colocado na pilha.

`fila = { 4, 2, 1 }` · `visitados = {  }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef pilha fill:#f5c518,stroke:#b8920f,color:#000
    class n2 atual
    class n4,n1 pilha
```

### Passo 3 — processando o nodo 4

É visitado o primeiro vizinho ainda não visitado de **4**. Nenhum nodo é colocado na pilha e o nodo **4** sai da pilha.

`pilha = { 2, 1 }` · `visitados = { 4 }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef pilha fill:#f5c518,stroke:#b8920f,color:#000
    class n4 visitado
    class n1,n2 pilha
```

### Passo 4 — processando novamente o nodo 2

É visitado o primeiro vizinho ainda não visitado de **2**. O nodo **3** é colocado na pilha.

`pilha = { 3, 2, 1 }` · `visitados = { 4 }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef pilha fill:#f5c518,stroke:#b8920f,color:#000
    class n4 visitado
    class n2 atual
    class n1,n3 pilha
```


### Passo 5 — processando o nodo 3

É visitado o primeiro vizinho ainda não visitado de **3**. Nenhum nodo é colocado na pilha e o nodo **3** sai da pilha.

`pilha = { 2, 1 }` · `visitados = { 3, 4 }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef pilha fill:#f5c518,stroke:#b8920f,color:#000
    class n4,n3 visitado
    class n1,n2 pilha
```

### Passo 5 e 6 — esvaziam a pilha

Agora, tanto **1** quanto **2** não possuem mais vizinho e vão somente sair da pilha.

`pilha = { 1 }` · `visitados = { 2, 3, 4 }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef pilha fill:#f5c518,stroke:#b8920f,color:#000
    class n4,n3,n2 visitado
    class n1 pilha
```
`pilha = {  }` · `visitados = { 1, 2, 3, 4 }`

```mermaid
graph TD
    n1((1)) --- n2((2))
    n1((1)) --- n3((3))
    n2((2)) --- n4((4))
    n2((2)) --- n3((3))
    classDef visitado fill:#888,stroke:#555,color:#fff
    classDef atual fill:#4a90e2,stroke:#2a5d9f,color:#fff
    classDef pilha fill:#f5c518,stroke:#b8920f,color:#000
    class n4,n3,n2,n1 visitado
```

Agora a pilha está vazia e o DFS encerra. Isso significa que já visitamos **todos os nodos conexos à origem**. 🎉

> A ordem de visita foi `1 → 2 → 4 → 3`: saímos do nível 0 para o nível 1 para o nível 2, depois o fluxo voltou para o nível 1 e logo foi para o nível 2 novamente.

---

## Código

[`DFS.h`](./DFS.h):

```cpp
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
```

## Complexidade

| | |
|---|---|
| **Tempo** | $O(V + E)$ — cada nodo é processado uma vez e cada aresta é olhada uma vez (duas, se o grafo for não direcionado) |
| **Espaço** | $O(V)$ — vetor `visitado` e a pilha (funções recursivas também exigem memória) |

Aqui $V$ é o número de nodos e $E$ o de arestas. Isso vale para a **lista de adjacência** (`vetor<vetor<int>>`).

