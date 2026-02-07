
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_N 100
#define INF 1000000000

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <inputFile> <outputFile>\n", argv[0]);
        return 1;
    }

    const char *inputFile = argv[1];
    const char *outputFile = argv[2];

    FILE *fin = fopen(inputFile, "r");
    if (!fin) {
        fprintf(stderr, "Erreur ouverture fichier d'entrée\n");
        return 1;
    }

    FILE *fout = fopen(outputFile, "w");
    if (!fout) {
        fprintf(stderr, "Erreur ouverture fichier de sortie\n");
        fclose(fin);
        return 1;
    }

    int T;
    fscanf(fin, "%d", &T); // nombre d'instances

    for (int t = 0; t < T; t++) {
        int n;
        fscanf(fin, "%d", &n); // nombre de matrices

        int d[MAX_N];           // dimensions des matrices (taille n+1)
        char *names[MAX_N];     // noms des matrices pour la parenthésation

        // Lire les dimensions : d[0] à d[n]
        for (int i = 0; i <= n; i++) {
            fscanf(fin, "%d", &d[i]);
        }

        // Initialiser les noms des matrices : M1, M2, ..., Mn
        for (int i = 0; i < n; i++) {
            names[i] = malloc(16 * sizeof(char));
            snprintf(names[i], 16, "M%d", i + 1);
        }

        int m = n;               // Nombre actuel de matrices
        int total_cost = 0;      // Coût total

        // Mesure du temps de début
        clock_t start = clock();

        //tant qu'il reste plus d'une matrice à multiplier 
        while (m > 1) {
            int min_cost = INF;
            int best_index = -1;

            // Chercher la paire adjacente avec le coût minimal
            for (int i = 0; i < m - 1; i++) {
                int cost = d[i] * d[i + 1] * d[i + 2];
                if (cost < min_cost) {
                    min_cost = cost;
                    best_index = i;
                }
            }
             // On ajoute ce coût minimal au total
            total_cost += min_cost;

            // Créer une nouvelle chaîne parenthésée en fusionnant les deux matrices sélectionnées
            char *new_name = malloc(5 * MAX_N * sizeof(char));
            snprintf(new_name, 5 * MAX_N, "(%s%s)", names[best_index], names[best_index + 1]);

            // Libérer les anciennes chaînes
            free(names[best_index]);
            free(names[best_index + 1]);

            // Remplacer les deux matrices par la nouvelle
            names[best_index] = new_name;
            for (int i = best_index + 1; i < m - 1; i++) {
                names[i] = names[i + 1];
            }

            // Mettre à jour les dimensions : on garde d[best_index] = d[best_index], d[best_index + 1] = d[best_index + 2]
            // On supprime la dimension intermédiaire car les deux matrices ont été fusionnées
            for (int i = best_index + 1; i <= m; i++) {
                d[i] = d[i + 1];
            }

            m--; // une matrice en moins
        }

       
        clock_t end = clock();
        double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

        // Écrire dans le fichier de sortie
        fprintf(fout, "%d %.6f %d %s\n", n, time_taken, total_cost, names[0]);

        free(names[0]); // libérer la mémoire finale
    }

    fclose(fin);
    fclose(fout);

    return 0;
}
