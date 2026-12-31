/*
 * GrapheMatrice.c
 * Implémentation de la bibliothèque 1 (graphes non valués, matrice d'adjacence).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GrapheMatrice.h"

/* ---------- fonctions internes ---------- */

static int **allouer_matrice(int n)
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

static void liberer_matrice(int **m, int n)
{
    if (!m) return;
    for (int i = 0; i < n; i++) free(m[i]);
    free(m);
}

static int sommet_valide(const GrapheMatrice *g, int s)
{
    return g && s >= 0 && s < g->capacite && g->present[s];
}

/* Double la capacité de la matrice en conservant son contenu */
static int agrandir(GrapheMatrice *g)
{
    int nc = g->capacite * 2;
    int **na = allouer_matrice(nc);
    int *np = calloc((size_t)nc, sizeof *np);
    if (!na || !np) {
        liberer_matrice(na, na ? nc : 0);
        free(np);
        return 0;
    }
    for (int i = 0; i < g->capacite; i++) {
        memcpy(na[i], g->adj[i], (size_t)g->capacite * sizeof **na);
        np[i] = g->present[i];
    }
    liberer_matrice(g->adj, g->capacite);
    free(g->present);
    g->adj = na;
    g->present = np;
    g->capacite = nc;
    return 1;
}

/* ---------- création / suppression ---------- */

GrapheMatrice *gm_creer(int nbSommets, int oriente)
{
    if (nbSommets < 0) return NULL;
    GrapheMatrice *g = malloc(sizeof *g);
    if (!g) return NULL;

    g->capacite = nbSommets > 0 ? nbSommets : 4;
    g->ordre = nbSommets;
    g->oriente = oriente ? 1 : 0;
    g->present = calloc((size_t)g->capacite, sizeof *g->present);
    g->adj = allouer_matrice(g->capacite);
    if (!g->present || !g->adj) {
        free(g->present);
        liberer_matrice(g->adj, g->adj ? g->capacite : 0);
        free(g);
        return NULL;
    }
    for (int i = 0; i < nbSommets; i++) g->present[i] = 1;
    return g;
}

void gm_detruire(GrapheMatrice *g)
{
    if (!g) return;
    liberer_matrice(g->adj, g->capacite);
    free(g->present);
    free(g);
}

/* ---------- sommets ---------- */

int gm_ajouterSommet(GrapheMatrice *g)
{
    if (!g) return -1;
    int s = 0;
    while (s < g->capacite && g->present[s]) s++;   /* première case libre */
    if (s == g->capacite && !agrandir(g)) return -1;
    g->present[s] = 1;
    g->ordre++;
    return s;
}

int gm_supprimerSommet(GrapheMatrice *g, int s)
{
    if (!sommet_valide(g, s)) return 0;
    for (int i = 0; i < g->capacite; i++) {   /* efface ligne et colonne */
        g->adj[s][i] = 0;
        g->adj[i][s] = 0;
    }
    g->present[s] = 0;
    g->ordre--;
    return 1;
}

int gm_existeSommet(const GrapheMatrice *g, int s)
{
    return sommet_valide(g, s);
}

/* ---------- arcs / arêtes ---------- */

int gm_ajouterArc(GrapheMatrice *g, int u, int v)
{
    if (!sommet_valide(g, u) || !sommet_valide(g, v)) return 0;
    if (g->adj[u][v]) return 0;                    /* déjà présent */
    g->adj[u][v] = 1;
    if (!g->oriente) g->adj[v][u] = 1;
    return 1;
}

int gm_supprimerArc(GrapheMatrice *g, int u, int v)
{
    if (!gm_existeArc(g, u, v)) return 0;
    g->adj[u][v] = 0;
    if (!g->oriente) g->adj[v][u] = 0;
    return 1;
}

int gm_existeArc(const GrapheMatrice *g, int u, int v)
{
    return sommet_valide(g, u) && sommet_valide(g, v) && g->adj[u][v];
}

/* ---------- informations ---------- */

int gm_ordre(const GrapheMatrice *g)     { return g ? g->ordre : 0; }
int gm_capacite(const GrapheMatrice *g)  { return g ? g->capacite : 0; }
int gm_estOriente(const GrapheMatrice *g){ return g ? g->oriente : 0; }

int gm_degreSortant(const GrapheMatrice *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    int d = 0;
    for (int j = 0; j < g->capacite; j++) d += g->adj[s][j];
    return d;
}

int gm_degreEntrant(const GrapheMatrice *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    if (!g->oriente) return gm_degreSortant(g, s);
    int d = 0;
    for (int i = 0; i < g->capacite; i++) d += g->adj[i][s];
    return d;
}

/* Orienté : entrant + sortant. Non orienté : nombre d'arêtes incidentes
 * (une boucle compte deux fois). */
int gm_degre(const GrapheMatrice *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    if (g->oriente) return gm_degreEntrant(g, s) + gm_degreSortant(g, s);
    return gm_degreSortant(g, s) + g->adj[s][s];
}

int gm_successeurs(const GrapheMatrice *g, int s, int *tab)
{
    if (!sommet_valide(g, s)) return 0;
    int k = 0;
    for (int j = 0; j < g->capacite; j++)
        if (g->adj[s][j]) tab[k++] = j;
    return k;
}

void gm_afficher(const GrapheMatrice *g)
{
    if (!g) { printf("(graphe NULL)\n"); return; }
    printf("Graphe %s, ordre = %d (matrice d'adjacence)\n",
           g->oriente ? "oriente" : "non oriente", g->ordre);
    printf("    ");
    for (int j = 0; j < g->capacite; j++)
        if (g->present[j]) printf("%3d", j);
    printf("\n");
    for (int i = 0; i < g->capacite; i++) {
        if (!g->present[i]) continue;
        printf("%3d ", i);
        for (int j = 0; j < g->capacite; j++)
            if (g->present[j]) printf("%3d", g->adj[i][j]);
        printf("\n");
    }
}
