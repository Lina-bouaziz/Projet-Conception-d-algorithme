#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>

#define MAXN 100 //Max de matrice 
#define MAXREPR 500 //taille max de la chaine parenth
#define MAX 1000000

int d[MAXN+1]; //dim des matrices
int n;    
int dp[MAXN+1][MAXN+1]; // solution optimal
int split[MAXN+1][MAXN+1]; // indice k ou on coupe 
char bestTree[MAXREPR];

/************************************************************************************************/
/* Fonction pour calculer DP et remplir split */
/*but de la fonction: construire la table dp[i][j] contenant le cout minimale pour multiplier les matrices de Mi a Mj , et remplir split[i][j] pour memoriser */ 


void compute_dp() {
 
 //si i=j ça veux dire multiplier une seule matrice donc ça ne coute rien 
    for (int i = 1; i <= n; i++) {
        dp[i][i] = 0;
}

    for (int len = 2; len <= n; len++) {
        for (int i = 1; i <= n - len + 1; i++) {
            int j = i + len - 1;
            dp[i][j] = MAX;

//on teste toutes les positions de découpe de la chaine 
            for (int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k+1][j] + d[i-1]*d[k]*d[j];
                //si le cout est plus petit que le meilleur connu pour dp[i](j] , on le met a jour et on mémorise l'indice k qui a donné ce cout 
                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                    split[i][j] = k;
                }
            }
        }
    }
}
/***********************************************************************************/
/* Reconstruction récursive de la parenthésation optimale */
void build_parenthesization(int i, int j, char *out) {

 //si i=j il n'y a qu 'une seule matrice donc on ajoute Mi
    if (i == j) {
        char tmp[10];
        sprintf(tmp, "M%d", i);
        strcat(out, tmp);
        return;
    }
    //sinon on coupe au meilleur k=split[i][j], puis on reconstruit les deux sous-parties récursivement 
    strcat(out, "(");
    build_parenthesization(i, split[i][j], out);
    strcat(out, " ");
    build_parenthesization(split[i][j] + 1, j, out);
    strcat(out, ")");
}

/*************************************************************************************/
int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <inputFile> <outputFile>\n", argv[0]);
        return 1;
    }

    const char *inFile  = argv[1];
    const char *outFile = argv[2];

    FILE *fin = fopen(inFile, "r");
    if (!fin) {
        fprintf(stderr, "Cannot open input file: %s\n", inFile);
        return 1;
    }
    FILE *fout = fopen(outFile, "w");


    if (!fout) {
        fprintf(stderr, "Cannot open output file: %s\n", outFile);
        fclose(fin);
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

        compute_dp();

        bestTree[0] = '\0';
        build_parenthesization(1, n, bestTree);

        clock_t end = clock();
        double timeSec = (double)(end - start) / CLOCKS_PER_SEC;

        fprintf(fout, "%d %.6f %d %s\n", n, timeSec, dp[1][n], bestTree);
        fflush(fout);

        printf("[Progress] Solved instance %d / %d : n=%d, time=%.6f, bestCost=%d\n",
               inst+1, T, n, timeSec, dp[1][n]);
    }

    fclose(fin);
    fclose(fout);
    printf("Processed %d instances. Results saved to %s\n", T, outFile);

    return 0;
}

