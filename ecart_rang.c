#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>

#define MAXN 100
#define MAXSTACK 200
#define MAXREPR 500
#define MAXSOL 10000

typedef struct {
    int rows, cols;
    long long cost;
    char repr[MAXREPR];
} Node;

typedef struct {
    long long cost;
    char repr[MAXREPR];
} Solution;

static Node stack[MAXSTACK];
static int top = 0;
static long long bestCost;
static char bestTree[MAXREPR];
static int d[MAXN+1];
static int n;

static Solution allSolutions[MAXSOL];
static int numSolutions = 0;

static void push(Node nd) {
    if (top >= MAXSTACK) exit(1);
    stack[top++] = nd;
}

static Node pop(void) {
    if (top <= 0) exit(1);
    return stack[--top];
}

static Node makeLeaf(int i) {
    Node leaf;
    leaf.rows = d[i-1];
    leaf.cols = d[i];
    leaf.cost = 0LL;
    snprintf(leaf.repr, sizeof(leaf.repr), "M%d", i);
    return leaf;
}

static Node combineNodes(const Node *A, const Node *B) {
    Node C;
    long long combineCost = (long long)A->rows * A->cols * B->cols;
    C.rows = A->rows;
    C.cols = B->cols;
    C.cost = A->cost + B->cost + combineCost;
    snprintf(C.repr, sizeof(C.repr), "(%s %s)", A->repr, B->repr);
    return C;
}

static void backtrack(int i) {
    if (i <= n) {
        Node leaf = makeLeaf(i);
        push(leaf);
        backtrack(i + 1);
        pop();
    }

    if (top >= 2) {
        Node B = pop();
        Node A = pop();
        Node C = combineNodes(&A, &B);

        push(C);
        backtrack(i);
        pop();

        push(A);
        push(B);
    }

    if (i > n && top == 1) {
        Node candidate = stack[top-1];
        allSolutions[numSolutions].cost = candidate.cost;
        strcpy(allSolutions[numSolutions].repr, candidate.repr);
        numSolutions++;
    }
}

int compareSolutions(const void *a, const void *b) {
    Solution *sa = (Solution *)a;
    Solution *sb = (Solution *)b;
    if (sa->cost < sb->cost) return -1;
    if (sa->cost > sb->cost) return 1;
    return 0;
}

int find_rang(long long hcost) {
    for (int i = 0; i < numSolutions; i++) {
        if (allSolutions[i].cost == hcost) return i + 1;
    }
    return numSolutions + 1; // not found, worst case
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <instances.txt> <heur1.txt> <heur2.txt>\n", argv[0]);
        return 1;
    }

    FILE *fin = fopen(argv[1], "r");
    FILE *fheur1 = fopen(argv[2], "r");
    FILE *fheur2 = fopen(argv[3], "r");

    if (!fin || !fheur1 || !fheur2) {
        fprintf(stderr, "Erreur ouverture fichiers.\n");
        return 1;
    }

    int T;
    fscanf(fin, "%d", &T);

    int total_ecart1 = 0, total_ecart2 = 0;
    int total_solutions = 0;

    for (int inst = 0; inst < T; inst++) {
        fscanf(fin, "%d", &n);
        for (int i = 0; i < n + 1; i++) {
            fscanf(fin, "%d", &d[i]);
        }

        top = 0;
        numSolutions = 0;
        backtrack(1);

        qsort(allSolutions, numSolutions, sizeof(Solution), compareSolutions);

        // Lecture H1
        int hn1;
        double htime1;
        long long hcost1;
        char hrepr1[MAXREPR];
        fscanf(fheur1, "%d %lf %lld ", &hn1, &htime1, &hcost1);
        fgets(hrepr1, MAXREPR, fheur1);

        // Lecture H2
        int hn2;
        double htime2;
        long long hcost2;
        char hrepr2[MAXREPR];
        fscanf(fheur2, "%d %lf %lld ", &hn2, &htime2, &hcost2);
        fgets(hrepr2, MAXREPR, fheur2);

        int rang1 = find_rang(hcost1);
        int rang2 = find_rang(hcost2);

        int ecart1 = rang1 - 1;
        int ecart2 = rang2 - 1;

        total_ecart1 += ecart1;
        total_ecart2 += ecart2;
        total_solutions += numSolutions;

        printf("Instance %d : n=%d | H1 rang=%d | H2 rang=%d | total=%d\n", inst+1, n, rang1, rang2, numSolutions);
    }

    fclose(fin);
    fclose(fheur1);
    fclose(fheur2);

    printf("\n==== Résumé ====\n");
    printf("Ecart moyen H1 : %.2f\n", (double)total_ecart1 / T);
    printf("Ecart moyen H2 : %.2f\n", (double)total_ecart2 / T);
    printf("Pourcentage moyen H1 : %.2f%%\n", 100.0 * total_ecart1 / total_solutions);
    printf("Pourcentage moyen H2 : %.2f%%\n", 100.0 * total_ecart2 / total_solutions);

    return 0;
}

