<div align="center">

# Sistema de Rotas do Campus

**Encontre o menor caminho entre os prédios do campus usando grafos, Dijkstra e Floyd-Warshall.**

![C](https://img.shields.io/badge/linguagem-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![GCC](https://img.shields.io/badge/compilador-GCC-A42E2B?style=for-the-badge&logo=gnu&logoColor=white)
![Estrutura de Dados](https://img.shields.io/badge/disciplina-Estrutura%20de%20Dados-6E40C9?style=for-the-badge)
![Status](https://img.shields.io/badge/status-concluído-2EA44F?style=for-the-badge)

</div>

---

## Sobre o projeto

Trabalho da **N3 da disciplina de Estrutura de Dados** na **Católica de Santa Catarina**.

O campus é modelado como um **grafo ponderado e não direcionado**: cada prédio é um vértice e cada caminho entre prédios é uma aresta com a distância em metros. A partir disso, o programa permite consultar o mapa, calcular a menor rota entre dois prédios e verificar se existe conexão entre eles, tudo por um menu interativo no terminal.

## Funcionalidades

| Opção | Funcionalidade | Como funciona |
|:---:|---|---|
| `1` | Exibir mapa do campus | Lista todas as conexões e suas distâncias |
| `2` | Menor rota entre dois prédios | Algoritmo de **Dijkstra**, mostrando o trajeto e a distância total |
| `3` | Verificar conexão | Consulta a matriz de alcançabilidade |
| `4` | Matriz de alcançabilidade | Gerada com **Floyd-Warshall** |
| `0` | Sair | Encerra o programa |

Os prédios podem ser escolhidos **pelo número ou pelo nome**, e a comparação ignora maiúsculas e acentos: `laboratório`, `LABORATORIO` e `3` levam ao mesmo lugar.

## Mapa do campus

```mermaid
graph LR
    B["Bloco B"] ---|240 m| L["Laboratório"]
    L ---|210 m| A["🏢 Bloco A"]
    A ---|190 m| R["🍽️ Refeitório"]
    R ---|280 m| Bi["📚 Biblioteca"]
    Bi ---|160 m| A
```

## 🧠 Algoritmos e estruturas

**Matriz de adjacência.** O grafo é guardado em `adj[N][N]`, onde `0` indica ausência de aresta e um valor positivo é a distância em metros. Como o grafo é não direcionado, cada aresta é gravada nos dois sentidos.

**Dijkstra** — `O(N²)`. Calcula a menor distância a partir da origem e guarda o predecessor de cada vértice em `prev[]`, o que permite reconstruir o trajeto completo. A busca para assim que o destino é fixado.

**Floyd-Warshall** — `O(N³)`. Calcula as distâncias mínimas entre todos os pares de prédios e converte o resultado na matriz de alcançabilidade `alc[N][N]` (`1` = existe caminho, `0` = não existe). Ela é gerada uma única vez, na inicialização.

## 🚀 Como executar

**Pré-requisito:** um compilador C, como o GCC.

```bash
# clone o repositório
git clone https://github.com/SEU-USUARIO/sistema-rotas-campus.git
cd sistema-rotas-campus

# compile
gcc -Wall -o sistema_rotas sistema_rotas.c

# execute
./sistema_rotas
```

No Windows, o executável gerado é `sistema_rotas.exe`.

## 💻 Exemplo de uso

```text
=======================================
        SISTEMA DE ROTAS DO CAMPUS
=======================================

1 - Exibir mapa do campus
2 - Encontrar menor rota entre dois predios
3 - Verificar conexao entre dois predios
4 - Exibir matriz de alcancabilidade
0 - Sair

Escolha uma opcao: 2

Predios disponiveis:
  1 - Bloco A
  2 - Bloco B
  3 - Laboratorio
  4 - Refeitorio
  5 - Biblioteca
Origem (numero ou nome): bloco b
Destino (numero ou nome): 5

===== MENOR ROTA =====
Rota: Bloco B -> Laboratorio -> Bloco A -> Biblioteca
Distancia total: 610 m
======================
```

Matriz de alcançabilidade:

```text
====== MATRIZ DE ALCANCABILIDADE ======

      BlA BlB Lab Ref Bib
BlA   1   1   1   1   1
BlB   1   1   1   1   1
Lab   1   1   1   1   1
Ref   1   1   1   1   1
Bib   1   1   1   1   1
```

## 📁 Estrutura do repositório

```text
sistema-rotas-campus/
├── sistema_rotas.c   # código-fonte completo
└── README.md         # este arquivo
```

## 👤 Autor

**Rafael Rodrigues Antonio**
Estrutura de Dados · Católica de Santa Catarina

<div align="center">

⭐ Se este projeto te ajudou, deixe uma estrela!

</div>
