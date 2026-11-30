# Trabalho Prático AED2 – Algoritmos em Grafos

**UFU / FACOM / BCC – Algoritmos e Estruturas de Dados II**

**Grupo:** Alvaro Gustavo A. Oliveira, Nicole Gaia, Rhuan Henrique e Thais de Castro

**Algoritmo escolhido:** Ordenação Topológica, com detecção de ciclos (DFS) e componentes fortemente conexos (Kosaraju)

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `grafo.h` / `grafo.c` | Structs `No` e `Grafo`; criação, inserção ordenada de arestas (`adicionarAresta`), leitura de arquivo, impressão e liberação do grafo |
| `algoritmos.h` / `algoritmos.c` | Ordenação topológica, detecção de ciclos (direcionado e não direcionado), Kosaraju e teste com grafo grande |
| `main.c` | Programa principal: lê os grafos de teste e executa os algoritmos |
| `grafo1.txt` … `grafo4.txt` | Grafos de teste do enunciado |

## Como compilar

Requer GCC (padrão C99). No terminal, dentro da pasta do projeto:

```
gcc -std=c99 -Wall -o main main.c grafo.c algoritmos.c
```

## Como executar

Os arquivos `grafo1.txt` a `grafo4.txt` precisam estar na mesma pasta de onde o programa é executado.

Windows:
```
.\main.exe
```

Linux / macOS:
```
./main
```

Os arquivos lidos e se cada grafo é direcionado ou não estão definidos em `main.c`. Por exemplo, em `lerGrafo("grafo2.txt", 1)` o segundo argumento vale `1` para grafo direcionado e `0` para não direcionado.

## Formato do arquivo de entrada

```
V A
origem destino peso
origem destino peso
...
```

- `V`: número de vértices, numerados de `0` a `V-1`
- `A`: número de arestas, uma por linha
- Arestas com vértice fora do intervalo são ignoradas, e o programa mostra um aviso.

## O que o programa mostra

1. A lista de adjacência de cada grafo.
2. Para grafos direcionados: a ordenação topológica (ou o aviso de que ela não existe, se houver ciclo) e se há ciclo.
3. Para grafos não direcionados: se há ciclo.
4. Os componentes fortemente conexos (Kosaraju), para grafos direcionados.
5. O teste de desempenho com um grafo de 5000 vértices e 15000 arestas, com o tempo de execução.

### Exemplo – grafo2.txt (DAG)

```
Ordenacao topologica: 0 2 4 1 3 5
Possui ciclo direcionado: Nao
```
