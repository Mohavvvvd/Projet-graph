/*
 * plus_courts_chemins.c
 * Partie B : algorithme de Dijkstra sur les graphes valués.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "algorithmes.h"

/* ---------- vues valuées ---------- */

static int vm_cap(const void *g)        { return gvm_capacite(g); }
static int vm_exi(const void *g, int s) { return gvm_existeSommet(g, s); }
static int vm_ori(const void *g)        { return gvm_estOriente(g); }
static int vm_suc(const void *g, int s, int *t, double *p) { return gvm_successeurs(g, s, t, p); }

static int vl_cap(const void *g)        { return gvl_capacite(g); }
static int vl_exi(const void *g, int s) { return gvl_existeSommet(g, s); }
static int vl_ori(const void *g)        { return gvl_estOriente(g); }
static int vl_suc(const void *g, int s, int *t, double *p) { return gvl_successeurs(g, s, t, p); }

VueGrapheValue vuev_matrice(const GrapheValueMatrice *g)
{
    VueGrapheValue v = { g, vm_cap, vm_exi, vm_ori, vm_suc };
    return v;
}

VueGrapheValue vuev_liste(const GrapheValueListe *g)
{
    VueGrapheValue v = { g, vl_cap, vl_exi, vl_ori, vl_suc };
    return v;
}

/* ---------- Dijkstra ----------
 * Version avec recherche linéaire du minimum : O(n^2 + m).
 * À chaque étape on fixe le sommet non traité de plus petite distance,
 * puis on relâche ses arcs sortants.
 */
int dijkstra(const VueGrapheValue *v, int source, double *dist, int *pere)
{
    if (!v || !dist || !pere || !v->existeSommet(v->graphe, source)) return 0;

    int n = v->capacite(v->graphe);
    int *voisins = malloc((size_t)n * sizeof *voisins);
    double *poids = malloc((size_t)n * sizeof *poids);
    int *fixe = calloc((size_t)n, sizeof *fixe);
    int ok = voisins && poids && fixe;

    /* Dijkstra exige des poids positifs ou nuls */
    for (int u = 0; ok && u < n; u++) {
        if (!v->existeSommet(v->graphe, u)) continue;
        int k = v->successeurs(v->graphe, u, voisins, poids);
        for (int i = 0; i < k; i++)
            if (poids[i] < 0) {
                fprintf(stderr, "Dijkstra : poids negatif sur l'arc %d -> %d\n",
                        u, voisins[i]);
                ok = 0;
                break;
            }
    }

    if (ok) {
        for (int i = 0; i < n; i++) { dist[i] = INFINITY; pere[i] = -1; }
        dist[source] = 0.0;

        for (;;) {
            int u = -1;                       /* sommet non fixé le plus proche */
            for (int i = 0; i < n; i++)
                if (!fixe[i] && v->existeSommet(v->graphe, i) && !isinf(dist[i])
                    && (u == -1 || dist[i] < dist[u]))
                    u = i;
            if (u == -1) break;               /* plus rien d'accessible */
            fixe[u] = 1;

            int k = v->successeurs(v->graphe, u, voisins, poids);
            for (int i = 0; i < k; i++) {     /* relâchement */
                int w = voisins[i];
                if (!fixe[w] && dist[u] + poids[i] < dist[w]) {
                    dist[w] = dist[u] + poids[i];
                    pere[w] = u;
                }
            }
        }
    }
    free(voisins);
    free(poids);
    free(fixe);
    return ok;
}

void afficher_chemin(const int *pere, int cible)
{
    if (pere[cible] != -1) {
        afficher_chemin(pere, pere[cible]);
        printf(" -> ");
    }
    printf("%d", cible);
}
