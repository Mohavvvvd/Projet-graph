/*
 * GrapheValueListe.c
 * Implémentation de la bibliothèque 4 (graphes valués, listes d'adjacence).
 */
#include <stdio.h>
#include <stdlib.h>
#include "GrapheValueListe.h"

/* ---------- fonctions internes sur les listes chaînées ---------- */

static MaillonValue *liste_chercher(MaillonValue *l, int v)
{
    for (; l; l = l->suivant)
        if (l->sommet == v) return l;
    return NULL;
}

static int liste_inserer(MaillonValue **l, int v, double poids)
{
    MaillonValue **p = l;
    while (*p && (*p)->sommet < v) p = &(*p)->suivant;
    if (*p && (*p)->sommet == v) return 0;
    MaillonValue *m = malloc(sizeof *m);
    if (!m) return -1;
    m->sommet = v;
    m->poids = poids;
    m->suivant = *p;
    *p = m;
    return 1;
}

static int liste_retirer(MaillonValue **l, int v)
{
    for (MaillonValue **p = l; *p; p = &(*p)->suivant) {
        if ((*p)->sommet == v) {
            MaillonValue *t = *p;
            *p = t->suivant;
            free(t);
            return 1;
        }
    }
    return 0;
}

static int liste_longueur(const MaillonValue *l)
{
    int n = 0;
    for (; l; l = l->suivant) n++;
    return n;
}

static void liste_liberer(MaillonValue *l)
{
    while (l) {
        MaillonValue *t = l->suivant;
        free(l);
        l = t;
    }
}

static int sommet_valide(const GrapheValueListe *g, int s)
{
    return g && s >= 0 && s < g->capacite && g->present[s];
}

static int agrandir(GrapheValueListe *g)
{
    int nc = g->capacite * 2;
    MaillonValue **nl = realloc(g->listes, (size_t)nc * sizeof *nl);
    if (!nl) return 0;
    g->listes = nl;
    int *np = realloc(g->present, (size_t)nc * sizeof *np);
    if (!np) return 0;
    g->present = np;
    for (int i = g->capacite; i < nc; i++) {
        nl[i] = NULL;
        np[i] = 0;
    }
    g->capacite = nc;
    return 1;
}

/* ---------- création / suppression ---------- */

GrapheValueListe *gvl_creer(int nbSommets, int oriente)
{
    if (nbSommets < 0) return NULL;
    GrapheValueListe *g = malloc(sizeof *g);
    if (!g) return NULL;

    g->capacite = nbSommets > 0 ? nbSommets : 4;
    g->ordre = nbSommets;
    g->oriente = oriente ? 1 : 0;
    g->present = calloc((size_t)g->capacite, sizeof *g->present);
    g->listes = calloc((size_t)g->capacite, sizeof *g->listes);
    if (!g->present || !g->listes) {
        free(g->present);
        free(g->listes);
        free(g);
        return NULL;
    }
    for (int i = 0; i < nbSommets; i++) g->present[i] = 1;
    return g;
}

void gvl_detruire(GrapheValueListe *g)
{
    if (!g) return;
    for (int i = 0; i < g->capacite; i++) liste_liberer(g->listes[i]);
    free(g->listes);
    free(g->present);
    free(g);
}

/* ---------- sommets ---------- */

int gvl_ajouterSommet(GrapheValueListe *g)
{
    if (!g) return -1;
    int s = 0;
    while (s < g->capacite && g->present[s]) s++;
    if (s == g->capacite && !agrandir(g)) return -1;
    g->present[s] = 1;
    g->listes[s] = NULL;
    g->ordre++;
    return s;
}

int gvl_supprimerSommet(GrapheValueListe *g, int s)
{
    if (!sommet_valide(g, s)) return 0;
    for (int i = 0; i < g->capacite; i++)
        if (g->present[i] && i != s) liste_retirer(&g->listes[i], s);
    liste_liberer(g->listes[s]);
    g->listes[s] = NULL;
    g->present[s] = 0;
    g->ordre--;
    return 1;
}

int gvl_existeSommet(const GrapheValueListe *g, int s)
{
    return sommet_valide(g, s);
}

/* ---------- arcs / arêtes ---------- */

int gvl_ajouterArc(GrapheValueListe *g, int u, int v, double poids)
{
    if (!sommet_valide(g, u) || !sommet_valide(g, v)) return 0;
    if (liste_inserer(&g->listes[u], v, poids) != 1) return 0;
    if (!g->oriente && u != v && liste_inserer(&g->listes[v], u, poids) != 1) {
        liste_retirer(&g->listes[u], v);
        return 0;
    }
    return 1;
}

int gvl_supprimerArc(GrapheValueListe *g, int u, int v)
{
    if (!sommet_valide(g, u) || !sommet_valide(g, v)) return 0;
    if (!liste_retirer(&g->listes[u], v)) return 0;
    if (!g->oriente && u != v) liste_retirer(&g->listes[v], u);
    return 1;
}

int gvl_existeArc(const GrapheValueListe *g, int u, int v)
{
    return sommet_valide(g, u) && sommet_valide(g, v)
           && liste_chercher(g->listes[u], v) != NULL;
}

/* ---------- poids ---------- */

int gvl_poids(const GrapheValueListe *g, int u, int v, double *poids)
{
    if (!sommet_valide(g, u) || !sommet_valide(g, v)) return 0;
    MaillonValue *m = liste_chercher(g->listes[u], v);
    if (!m) return 0;
    if (poids) *poids = m->poids;
    return 1;
}

int gvl_modifierPoids(GrapheValueListe *g, int u, int v, double poids)
{
    if (!sommet_valide(g, u) || !sommet_valide(g, v)) return 0;
    MaillonValue *m = liste_chercher(g->listes[u], v);
    if (!m) return 0;
    m->poids = poids;
    if (!g->oriente && u != v) {
        MaillonValue *r = liste_chercher(g->listes[v], u);
        if (r) r->poids = poids;
    }
    return 1;
}

/* ---------- informations ---------- */

int gvl_ordre(const GrapheValueListe *g)      { return g ? g->ordre : 0; }
int gvl_capacite(const GrapheValueListe *g)   { return g ? g->capacite : 0; }
int gvl_estOriente(const GrapheValueListe *g) { return g ? g->oriente : 0; }

int gvl_degreSortant(const GrapheValueListe *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    return liste_longueur(g->listes[s]);
}

int gvl_degreEntrant(const GrapheValueListe *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    if (!g->oriente) return gvl_degreSortant(g, s);
    int d = 0;
    for (int i = 0; i < g->capacite; i++)
        if (g->present[i] && liste_chercher(g->listes[i], s)) d++;
    return d;
}

int gvl_degre(const GrapheValueListe *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    if (g->oriente) return gvl_degreEntrant(g, s) + gvl_degreSortant(g, s);
    return gvl_degreSortant(g, s) + (liste_chercher(g->listes[s], s) != NULL);
}

int gvl_successeurs(const GrapheValueListe *g, int s, int *tab, double *poids)
{
    if (!sommet_valide(g, s)) return 0;
    int k = 0;
    for (const MaillonValue *m = g->listes[s]; m; m = m->suivant) {
        if (poids) poids[k] = m->poids;
        tab[k++] = m->sommet;
    }
    return k;
}

void gvl_afficher(const GrapheValueListe *g)
{
    if (!g) { printf("(graphe NULL)\n"); return; }
    printf("Graphe value %s, ordre = %d (listes d'adjacence)\n",
           g->oriente ? "oriente" : "non oriente", g->ordre);
    for (int i = 0; i < g->capacite; i++) {
        if (!g->present[i]) continue;
        printf("%3d :", i);
        for (const MaillonValue *m = g->listes[i]; m; m = m->suivant)
            printf(" -> %d(%.1f)", m->sommet, m->poids);
        printf("\n");
    }
}
