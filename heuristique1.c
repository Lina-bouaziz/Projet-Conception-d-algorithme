#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>

#define MAXN 100
#define MAXREPR 500

int d[MAXN + 1];  // dimensions
int n;

// Structure pour contenir le résultat heuristique
typedef struct {
    long long cost;
    char repr[MAXREPR];
} Result;

// Une heuristique simple : associer les matrices de gauche à droite
Result greedy_heuristic() {
    char repr_stack[MAXN][MAXREPR];
    int dim_stack[MAXN + 1];
    int size = n;
    long long total_cost = 0;

    for (int i = 0; i <= n; i++) dim_stack[i] = d[i];
    for (int i = 1; i <= n; i++) snprintf(repr_stack[i - 1], MAXREPR, "M%d", i);

    while (size > 1) {
        long long cost = (long long)dim_stack[0] * dim_stack[1] * dim_stack[2];
        total_cost += cost;

        // Combiner les deux premières matrices
        char temp[MAXREPR];
        snprintf(temp, MAXREPR, "(%s %s)", repr_stack[0], repr_stack[1]);

        // Mise à jour des piles
        for (int i = 2; i < size; i++) {
            strcpy(repr_stack[i - 1], repr_stack[i]);
            dim_stack[i] = dim_stack[i + 1];
        }
        strcpy(repr_stack[0], temp);
        dim_stack[1] = dim_stack[2]; // Nouvelle colonne
        size--;
    }

    Result res;
    res.cost = total_cost;
    strcpy(res.repr, repr_stack[0]);
    return res;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <inputFile> <heuristicOutputFile>\n", argv[0]);
        return 1;
    }

    const char *inFile = argv[1];
    const char *outFile = argv[2];
    FILE *fin = fopen(inFile, "r");
    FILE *fout = fopen(outFile, "w");

    if (!fin || !fout) {
        fprintf(stderr, "Erreur ouverture fichiers.\n");
        return 1;
    }

    int T;
    fscanf(fin, "%d", &T);

    for (int inst = 0; inst < T; inst++) {
        fscanf(fin, "%d", &n);
        for (int i = 0; i <= n; i++) {
            fscanf(fin, "%d", &d[i]);
        }

        clock_t start = clock();
        Result result = greedy_heuristic();
        clock_t end = clock();
        double timeSec = (double)(end - start) / CLOCKS_PER_SEC;

        // Écriture du résultat dans le format requis
        fprintf(fout, "%d %.6f %lld %s\n", n, timeSec, result.cost, result.repr);
        fflush(fout);
    }

    fclose(fin);
    fclose(fout);

    return 0;
}

