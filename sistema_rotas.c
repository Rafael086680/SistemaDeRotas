/* Grupo: Rafael Rodrigues Antonio */
/*
 * N3 - Sistema de rotas do campus
 * Estrutura de Dados - Catolica de Santa Catarina
 *
 * Grafo ponderado e nao direcionado, representado por matriz de adjacencia.
 * Dijkstra: menor rota entre dois predios.
 * Floyd-Warshall: matriz de alcancabilidade.
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define N 5
#define INF 1000000
#define TAM_LINHA 100

static const char *nomes[N] = {
    "Bloco A", "Bloco B", "Laboratorio", "Refeitorio", "Biblioteca"
};

static const char *siglas[N] = {"BlA", "BlB", "Lab", "Ref", "Bib"};

int adj[N][N];   /* matriz de adjacencia: 0 = sem aresta, >0 = distancia */
int alc[N][N];   /* matriz de alcancabilidade (Floyd-Warshall) */

/* ---------- construcao do grafo ---------- */

void adiciona_aresta(int a, int b, int peso)
{
    adj[a][b] = peso;
    adj[b][a] = peso; /* nao direcionado */
}

void inicializa_grafo(void)
{
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            adj[i][j] = 0;

    /* indices: 0 Bloco A, 1 Bloco B, 2 Laboratorio, 3 Refeitorio, 4 Biblioteca */
    adiciona_aresta(1, 2, 240); /* Bloco B <-> Laboratorio   */
    adiciona_aresta(2, 0, 210); /* Laboratorio <-> Bloco A   */
    adiciona_aresta(0, 3, 190); /* Bloco A <-> Refeitorio    */
    adiciona_aresta(3, 4, 280); /* Refeitorio <-> Biblioteca */
    adiciona_aresta(4, 0, 160); /* Biblioteca <-> Bloco A    */
}

/* ---------- Floyd-Warshall ---------- */

void floyd_warshall(void)
{
    int d[N][N];
    int i, j, k;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (i == j)
                d[i][j] = 0;
            else if (adj[i][j] > 0)
                d[i][j] = adj[i][j];
            else
                d[i][j] = INF;
        }
    }

    for (k = 0; k < N; k++)
        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++)
                if (d[i][k] != INF && d[k][j] != INF &&
                    d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            alc[i][j] = (d[i][j] != INF) ? 1 : 0;
}

/* ---------- Dijkstra ---------- */

/* Retorna a distancia (ou INF se nao houver caminho).
   prev[] guarda o predecessor de cada vertice na menor rota. */
int dijkstra(int origem, int destino, int prev[N])
{
    int dist[N];
    int visitado[N];
    int i, iter, u, v;

    for (i = 0; i < N; i++) {
        dist[i] = INF;
        visitado[i] = 0;
        prev[i] = -1;
    }
    dist[origem] = 0;

    for (iter = 0; iter < N; iter++) {
        u = -1;
        for (i = 0; i < N; i++)
            if (!visitado[i] && dist[i] != INF &&
                (u == -1 || dist[i] < dist[u]))
                u = i;
        if (u == -1)
            break;
        visitado[u] = 1;
        if (u == destino)
            break;

        for (v = 0; v < N; v++) {
            if (adj[u][v] > 0 && !visitado[v] &&
                dist[u] + adj[u][v] < dist[v]) {
                dist[v] = dist[u] + adj[u][v];
                prev[v] = u;
            }
        }
    }
    return dist[destino];
}

/* ---------- entrada de dados ---------- */

/* Converte para minusculas e remove acentos UTF-8 comuns, para comparar nomes. */
void normaliza(const char *src, char *dst)
{
    int i = 0, j = 0;
    unsigned char c, d;

    while (src[i] != '\0' && j < TAM_LINHA - 1) {
        c = (unsigned char) src[i];
        if (c == 0xC3 && src[i + 1] != '\0') {
            d = (unsigned char) src[i + 1];
            if (d >= 0x80 && d <= 0x9F)
                d = (unsigned char) (d + 0x20); /* maiuscula -> minuscula */
            if (d >= 0xA0 && d <= 0xA5) dst[j++] = 'a';
            else if (d == 0xA7)         dst[j++] = 'c';
            else if (d >= 0xA8 && d <= 0xAB) dst[j++] = 'e';
            else if (d >= 0xAC && d <= 0xAF) dst[j++] = 'i';
            else if (d >= 0xB2 && d <= 0xB6) dst[j++] = 'o';
            else if (d >= 0xB9 && d <= 0xBC) dst[j++] = 'u';
            i += 2;
        } else {
            dst[j++] = (char) tolower(c);
            i++;
        }
    }
    dst[j] = '\0';
}

void remove_quebra_e_espacos(char *s)
{
    int len, inicio = 0;

    len = (int) strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r' ||
                       s[len - 1] == ' ')) {
        s[len - 1] = '\0';
        len--;
    }
    while (s[inicio] == ' ')
        inicio++;
    if (inicio > 0)
        memmove(s, s + inicio, strlen(s + inicio) + 1);
}

int e_numero(const char *s)
{
    int i;
    if (s[0] == '\0' || strlen(s) > 4)
        return 0;
    for (i = 0; s[i] != '\0'; i++)
        if (!isdigit((unsigned char) s[i]))
            return 0;
    return 1;
}

void lista_predios(void)
{
    int i;
    for (i = 0; i < N; i++)
        printf("  %d - %s\n", i + 1, nomes[i]);
}

/* Le um predio (numero ou nome). Retorna indice 0..N-1 ou -1 se invalido. */
int le_predio(const char *mensagem)
{
    char linha[TAM_LINHA];
    char a[TAM_LINHA], b[TAM_LINHA];
    int i, num;

    printf("%s", mensagem);
    if (fgets(linha, sizeof(linha), stdin) == NULL)
        return -1;
    remove_quebra_e_espacos(linha);

    if (e_numero(linha)) {
        num = atoi(linha);
        if (num >= 1 && num <= N)
            return num - 1;
        return -1;
    }

    normaliza(linha, a);
    for (i = 0; i < N; i++) {
        normaliza(nomes[i], b);
        if (strcmp(a, b) == 0)
            return i;
    }
    return -1;
}

/* ---------- funcionalidades ---------- */

void exibir_mapa(void)
{
    /* mesma ordem e sentido do exemplo do enunciado */
    static const int ordem[5][2] = {
        {1, 2}, {2, 0}, {0, 3}, {3, 4}, {4, 0}
    };
    int k;

    printf("\n===== MAPA DO CAMPUS =====\n");
    for (k = 0; k < 5; k++)
        printf("%s <-> %s : %d m\n", nomes[ordem[k][0]],
               nomes[ordem[k][1]], adj[ordem[k][0]][ordem[k][1]]);
    printf("==========================\n");
}

void imprime_rota(int prev[N], int destino)
{
    int caminho[N];
    int tam = 0, v, i;

    for (v = destino; v != -1; v = prev[v])
        caminho[tam++] = v;

    for (i = tam - 1; i >= 0; i--) {
        printf("%s", nomes[caminho[i]]);
        if (i > 0)
            printf(" -> ");
    }
}

void menor_rota(void)
{
    int origem, destino, dist;
    int prev[N];

    printf("\nPredios disponiveis:\n");
    lista_predios();
    origem = le_predio("Origem (numero ou nome): ");
    if (origem == -1) {
        printf("Predio de origem invalido.\n");
        return;
    }
    destino = le_predio("Destino (numero ou nome): ");
    if (destino == -1) {
        printf("Predio de destino invalido.\n");
        return;
    }

    dist = dijkstra(origem, destino, prev);
    printf("\n===== MENOR ROTA =====\n");
    if (dist == INF) {
        printf("Nao existe caminho entre %s e %s.\n",
               nomes[origem], nomes[destino]);
    } else {
        printf("Rota: ");
        imprime_rota(prev, destino);
        printf("\nDistancia total: %d m\n", dist);
    }
    printf("======================\n");
}

void verificar_conexao(void)
{
    int a, b;

    printf("\nPredios disponiveis:\n");
    lista_predios();
    a = le_predio("Primeiro predio (numero ou nome): ");
    if (a == -1) {
        printf("Predio invalido.\n");
        return;
    }
    b = le_predio("Segundo predio (numero ou nome): ");
    if (b == -1) {
        printf("Predio invalido.\n");
        return;
    }

    printf("\n");
    if (alc[a][b])
        printf("Existe caminho entre %s e %s.\n", nomes[a], nomes[b]);
    else
        printf("Nao existe caminho entre %s e %s.\n", nomes[a], nomes[b]);
}

void exibir_matriz_alcancabilidade(void)
{
    int i, j;

    printf("\n====== MATRIZ DE ALCANCABILIDADE ======\n\n");
    printf("      ");
    for (i = 0; i < N; i++)
        printf("%-4s", siglas[i]);
    printf("\n");
    for (i = 0; i < N; i++) {
        printf("%-6s", siglas[i]);
        for (j = 0; j < N; j++)
            printf("%-4d", alc[i][j]);
        printf("\n");
    }
    printf("\n");
    for (i = 0; i < N; i++)
        printf("%s - %s\n", siglas[i], nomes[i]);
    printf("\n1 - Existe caminho\n0 - Nao existe caminho\n");
    printf("\n=======================================\n");
}

void exibir_menu(void)
{
    printf("\n=======================================\n");
    printf("        SISTEMA DE ROTAS DO CAMPUS\n");
    printf("=======================================\n\n");
    printf("1 - Exibir mapa do campus\n");
    printf("2 - Encontrar menor rota entre dois predios\n");
    printf("3 - Verificar conexao entre dois predios\n");
    printf("4 - Exibir matriz de alcancabilidade\n");
    printf("0 - Sair\n\n");
    printf("Escolha uma opcao: ");
}

int main(void)
{
    char linha[TAM_LINHA];
    int opcao;

    inicializa_grafo();
    floyd_warshall();

    do {
        exibir_menu();
        if (fgets(linha, sizeof(linha), stdin) == NULL)
            break;
        remove_quebra_e_espacos(linha);

        if (!e_numero(linha)) {
            printf("Opcao invalida!\n");
            opcao = -1;
            continue;
        }
        opcao = atoi(linha);

        switch (opcao) {
        case 1: exibir_mapa(); break;
        case 2: menor_rota(); break;
        case 3: verificar_conexao(); break;
        case 4: exibir_matriz_alcancabilidade(); break;
        case 0: printf("\nEncerrando...\n"); break;
        default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
