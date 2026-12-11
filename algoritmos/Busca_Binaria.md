
# Busca Binária

> A aplicação mais direta possível de divisão e conquista!

Código: [`Busca_Binaria.h`](./Busca_Binaria.h) ·

---

## A ideia

Se você consegue devorar uma coxinha em 5 minutos, será que também
consegue em 6 minutos? E em 7, 10, 20, 100 minutos? Se é capaz
em 5 minutos então também será capaz para qualquer tempo maior ou
igual a 5 minutos (considerando que é a mesma coxinha kk)
Mas e para um tempo menor? Se 5 minutos for o mais rápido que consegue
então é óbvio que para qualquer tempo inferior não conseguirá.
Vamos supor que temos um vetor em que cada posição representa
um minuto, logo:
|           |       |       |       |       |       |      |      |      |     |      |
|-----------|-------|-------|-------|-------|-------|------|------|------|-----|------|
|   **minuto**  |   0   |   1   |   2   |   3   |   4   |   5  |   6  |   7  | ... |  inf |
| **consegue?** | false | false | false | false | false | true | true | true | ... | true |

Perceba que este vetor é ordenado pois temos $false$, $false$, ..., $false$, $true$, $true$, ..., $true$ e em espaços ordenados podemos fazer um ótimo uso de divisão e conquista!

Como assim divisão e conquista?
Suponha que queremos encontrar a primeira ocorrência de um "true". Inicialmente temos todo o intervalo de possibilidades (vetor inteiro)
mas o que acontece se chutarmos o elemento no meio deste intervalo?

Seja $M$ a posição do elemento chutado, se este elemento for $false$
então todos os elementos em posições menores que $M$ também serão.
O processo é semelhante caso o elemento na posição $M$ for $true$,
isso dirá que todos os elementos nas posições maiores que $M$ também
serão $true$.

Então a divisão e conquista é feita da seguinte forma:
Dado que temos um intervalo $[L, R]$, o meio será $M = (L + R) / 2$.
Fazemos a "conquista" em $M$, ou seja, checa se alguma tarefa/objetivo satisfaz neste $M$.
Dependendo da resposta obtida em nossa conquista, dividimos o próximo
intervalo de busca para $[L, M]$ ou $[M, R]$ e repetimos o processo até
sobrar um intervalo de tamanho único ($[1, 1]$, ou $[2, 2]$, ou $[k, k]$).

Perceba que estamos sempre dividindo o intervalo de possibilidades ao meio
e este processo possui complexidade $log(N)$, em que $N$ é o tamanho inicial do intervalo :D
A conquista também possui sua complexidade, mas isto depende do processo
exigido no problema.

---

## O algoritmo

Vamos usar o exemplo da coxinha mas com um tempo finito.
Queremos encontrar o primeiro $true$ no vetor:
|  indice |   0   |   1   |   2   |   3   |   4   |   5  |   6  |   7  |   8  |   9  |  10  |
|:-------:|:-----:|:-----:|:-----:|:-----:|:-----:|:----:|:----:|:----:|:----:|:----:|:----:|
|   $f(t)$  | false | false | false | false | false | true | true | true | true | true | true |
| passo_1 |   L   |       |       |       |       |   M  |      |      |      |      |   R  |
| passo_2 |   L   |       |   M   |       |       |   R  |      |      |      |      |      |
| passo_3 |       |       |   L   |   M   |       |   R  |      |      |      |      |      |
| passo_4 |       |       |       |   L   |   M   |   R  |      |      |      |      |      |
| passo_5 |       |       |       |       |   L   |   R  |      |      |      |      |      |

Verificamos $f(t)$ em cada valor de $M$, se $f(M) = true$ então $R = M$ caso contrário $L = M$.
Ao fim do passo 5 o intervalo que resta é $[L, L+1]$ e como neste exemplo as bordas sempre são atualizadas sem um offset, devemos parar o processo com a condição $L+1<R$.
> No código de exemplo, as bordas são atualizadas com um offset e a condição de parada se torna $L \leq R$

---

## Código

[`Busca_Binaria.h`](./Busca_Binaria.h):

```cpp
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
```
O motivo de retornarmos $L$ no código acima se deve pois quando $vet[M] \geq x$, dizemos que $R=M-1$ ou seja, o elemento $vet[R] < x$ e $vet[M] \geq x$.
Por outro lado, quando $vet[M] < x$, dizemos que $L = M + 1$ e portanto o elemento $vet[L] \geq x$ e $vet[M] < x$

## Complexidade

| **Tempo** | **Motivo** |
|---|---|
| $O(log(N))$ |  Sempre dividimos o intervalo ao meio. Quantas vezes podemos dividir um número por 2? A função log é a resposta. |


Aqui $N$ é o tamanho do **intervalo inicial** de possibilidades.

Comumente nos deparamos com problemas que envolvem uma função monótona (função crescente ou decrescente) que abrange uma coordenada muito grande (valores de $t \geq 10^{9}$ ou ainda $t \geq 10^{18}$) mas a função $log$ continua retornando um valor pequeno de forma que o algoritmo continue eficiente!

