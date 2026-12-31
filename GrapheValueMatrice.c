/*
 * GrapheValueMatrice.c
 * Implémentation de la bibliothèque 3 (graphes valués, matrice d'adjacence).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GrapheValueMatrice.h"

/* ---------- fonctions internes ---------- */

static int **allouer_matrice_int(int n)
{
    int **m = malloc((size_t)n * sizeof *m);
    if (!m) return NULL;
    for (int i = 0; i < n; i++) {
        m[i] = calloc((size_t)n, sizeof **m);
        if (!m[i]) {
            while (i--) free(m[i]);
            free(m);
            return NULL;
        }
    }
    return m;
}

static double **allouer_matrice_double(int n)
{
    double **m = malloc((size_t)n * sizeof *m);
    if (!m) return NULL;
    for (int i = 0; i < n; i++) {
        m[i] = calloc((size_t)n, sizeof **m);
        if (!m[i]) {
            while (i--) free(m[i]);
            free(m);
            return NULL;
        }
    }
    return m;
}

static void liberer_matrice_int(int **m, int n)
{
    if (!m) return;
    for (int i = 0; i < n; i++) free(m[i]);
    free(m);
}

static void liberer_matrice_double(double **m, int n)
{
    if (!m) return;
    for (int i = 0; i < n; i++) free(m[i]);
    free(m);
}

static int sommet_valide(const GrapheValueMatrice *g, int s)
{
    return g && s >= 0 && s < g->capacite && g->present[s];
}

static int agrandir(GrapheValueMatrice *g)
{
    int nc = g->capacite * 2;
    int **na = allouer_matrice_int(nc);
    double **npo = allouer_matrice_double(nc);
    int *np = calloc((size_t)nc, sizeof *np);
    if (!na || !npo || !np) {
        liberer_matrice_int(na, na ? nc : 0);
        liberer_matrice_double(npo, npo ? nc : 0);
        free(np);
        return 0;
    }
    for (int i = 0; i < g->capacite; i++) {
        memcpy(na[i], g->adj[i], (size_t)g->capacite * sizeof(int));
        memcpy(npo[i], g->poids[i], (size_t)g->capacite * sizeof(double));
        np[i] = g->present[i];
    }
    liberer_matrice_int(g->adj, g->capacite);
    liberer_matrice_double(g->poids, g->capacite);
    free(g->present);
    g->adj = na;
    g->poids = npo;
    g->present = np;
    g->capacite = nc;
    return 1;
}

/* ---------- création / suppression ---------- */

GrapheValueMatrice *gvm_creer(int nbSommets, int oriente)
{
    if (nbSommets < 0) return NULL;
    GrapheValueMatrice *g = malloc(sizeof *g);
    if (!g) return NULL;

    g->capacite = nbSommets > 0 ? nbSommets : 4;
    g->ordre = nbSommets;
    g->oriente = oriente ? 1 : 0;
    g->present = calloc((size_t)g->capacite, sizeof *g->present);
    g->adj = allouer_matrice_int(g->capacite);
    g->poids = allouer_matrice_double(g->capacite);
    if (!g->present || !g->adj || !g->poids) {
        free(g->present);
        liberer_matrice_int(g->adj, g->adj ? g->capacite : 0);
        liberer_matrice_double(g->poids, g->poids ? g->capacite : 0);
        free(g);
        return NULL;
    }
    for (int i = 0; i < nbSommets; i++) g->present[i] = 1;
    return g;
}

void gvm_detruire(GrapheValueMatrice *g)
{
    if (!g) return;
    liberer_matrice_int(g->adj, g->capacite);
    liberer_matrice_double(g->poids, g->capacite);
    free(g->present);
    free(g);
}

/* ---------- sommets ---------- */

int gvm_ajouterSommet(GrapheValueMatrice *g)
{
    if (!g) return -1;
    int s = 0;
    while (s < g->capacite && g->present[s]) s++;
    if (s == g->capacite && !agrandir(g)) return -1;
    g->present[s] = 1;
    g->ordre++;
    return s;
}

int gvm_supprimerSommet(GrapheValueMatrice *g, int s)
{
    if (!sommet_valide(g, s)) return 0;
    for (int i = 0; i < g->capacite; i++) {
        g->adj[s][i] = g->adj[i][s] = 0;
        g->poids[s][i] = g->poids[i][s] = 0.0;
    }
    g->present[s] = 0;
    g->ordre--;
    return 1;
}

int gvm_existeSommet(const GrapheValueMatrice *g, int s)
{
    return sommet_valide(g, s);
}

/* ---------- arcs / arêtes ---------- */

int gvm_ajouterArc(GrapheValueMatrice *g, int u, int v, double poids)
{
    if (!sommet_valide(g, u) || !sommet_valide(g, v)) return 0;
    if (g->adj[u][v]) return 0;
    g->adj[u][v] = 1;
    g->poids[u][v] = poids;
    if (!g->oriente) {
        g->adj[v][u] = 1;
        g->poids[v][u] = poids;
    }
    return 1;
}

int gvm_supprimerArc(GrapheValueMatrice *g, int u, int v)
{
    if (!gvm_existeArc(g, u, v)) return 0;
    g->adj[u][v] = 0;
    g->poids[u][v] = 0.0;
    if (!g->oriente) {
        g->adj[v][u] = 0;
        g->poids[v][u] = 0.0;
    }
    return 1;
}

int gvm_existeArc(const GrapheValueMatrice *g, int u, int v)
{
    return sommet_valide(g, u) && sommet_valide(g, v) && g->adj[u][v];
}

/* ---------- poids ---------- */

int gvm_poids(const GrapheValueMatrice *g, int u, int v, double *poids)
{
    if (!gvm_existeArc(g, u, v)) return 0;
    if (poids) *poids = g->poids[u][v];
    return 1;
}

int gvm_modifierPoids(GrapheValueMatrice *g, int u, int v, double poids)
{
    if (!gvm_existeArc(g, u, v)) return 0;
    g->poids[u][v] = poids;
    if (!g->oriente) g->poids[v][u] = poids;
    return 1;
}

/* ---------- informations ---------- */

int gvm_ordre(const GrapheValueMatrice *g)      { return g ? g->ordre : 0; }
int gvm_capacite(const GrapheValueMatrice *g)   { return g ? g->capacite : 0; }
int gvm_estOriente(const GrapheValueMatrice *g) { return g ? g->oriente : 0; }

int gvm_degreSortant(const GrapheValueMatrice *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    int d = 0;
    for (int j = 0; j < g->capacite; j++) d += g->adj[s][j];
    return d;
}

int gvm_degreEntrant(const GrapheValueMatrice *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    if (!g->oriente) return gvm_degreSortant(g, s);
    int d = 0;
    for (int i = 0; i < g->capacite; i++) d += g->adj[i][s];
    return d;
}

int gvm_degre(const GrapheValueMatrice *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    if (g->oriente) return gvm_degreEntrant(g, s) + gvm_degreSortant(g, s);
    return gvm_degreSortant(g, s) + g->adj[s][s];
}

int gvm_successeurs(const GrapheValueMatrice *g, int s, int *tab, double *poids)
{
    if (!sommet_valide(g, s)) return 0;
    int k = 0;
    for (int j = 0; j < g->capacite; j++) {
        if (g->adj[s][j]) {
            if (poids) poids[k] = g->poids[s][j];
            tab[k++] = j;
        }
    }
    return k;
}

void gvm_afficher(const GrapheValueMatrice *g)
{
    if (!g) { printf("(graphe NULL)\n"); return; }
    printf("Graphe value %s, ordre = %d (matrice d'adjacence, '.' = pas d'arc)\n",
           g->oriente ? "oriente" : "non oriente", g->ordre);
    printf("     ");
    for (int j = 0; j < g->capacite; j++)
        if (g->present[j]) printf("%6d", j);
    printf("\n");
    for (int i = 0; i < g->capacite; i++) {
        if (!g->present[i]) continue;
        printf("%3d  ", i);
        for (int j = 0; j < g->capacite; j++) {
            if (!g->present[j]) continue;
            if (g->adj[i][j]) printf("%6.1f", g->poids[i][j]);
            else              printf("%6s", ".");
        }
        printf("\n");
    }
}
