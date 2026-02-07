#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <time.h>

#define MAXN 100
#define INF 100000000

int d[MAXN + 1];
int n;

int greedy2(int *d, int i, int j, char *par) {
    if (i == j) {
        snprintf(par, 256, "M%d", i);
        return 0;
    } else if (i + 1 == j) { //deux matrice 
        snprintf(par, 256, "(M%dM%d)", i, j);
        return d[i - 1] * d[i] * d[j];
    } else {
        int k;
        int cout_min = INT_MAX;
        int cout = 0;
        int index_k = 0;

        for (k = i; k < j; k++) {
            cout = d[i - 1] * d[k] * d[j];
            if (cout < cout_min) {
                cout_min = cout;
                index_k = k;
            }
        }

        // Buffers temporaires pour stocker les parenthésations de gauche et de droite
        char par_gauche[5 * MAXN] = "";
        char par_droit[5 * MAXN] = "";

        int gauche = greedy2(d, i, index_k, par_gauche);
        int droit = greedy2(d, index_k + 1, j, par_droit);

        // Combiner les deux parenthésations dans par
        snprintf(par, 5 * MAXN, "(%s %s)", par_gauche, par_droit);

        return cout_min + gauche + droit;
    }
}

int main(int argc, char *argv[]) {

    if (argc < 3) {
        fprintf(stderr, "Usage: %s <inputFile> <outputFile>\n", argv[0]);
        return 1;
    }

    FILE *fin = fopen(argv[1], "r");
    FILE *fout = fopen(argv[2], "w");
    if (!fin || !fout) {
        fprintf(stderr, "Error opening files.\n");
        return 1;
    }

    int T;
    fscanf(fin, "%d", &T);

    for (int inst = 0; inst < T; inst++) {
        fscanf(fin, "%d", &n);
        for (int i = 0; i <= n; i++) {
            fscanf(fin, "%d", &d[i]);
        }

        // Allouer et initialiser le buffer
        char *bestTree = calloc(5 * MAXN, sizeof(char));
        if (!bestTree) {
            fprintf(stderr, "Memory allocation failed.\n");
            fclose(fin);
            fclose(fout);
            return 1;
        }

        clock_t start = clock();
        long long total_cost = greedy2(d, 1, n, bestTree);
        clock_t end = clock();
        double timeSec = (double)(end - start) / CLOCKS_PER_SEC;

        fprintf(fout, "%d %.6f %lld %s\n", n, timeSec, total_cost, bestTree);

        free(bestTree);
    }

    fclose(fin);
    fclose(fout);
    return 0;
}


