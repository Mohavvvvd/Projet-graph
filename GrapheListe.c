/*
 * GrapheListe.c
 * Implémentation de la bibliothèque 2 (graphes non valués, listes d'adjacence).
 */
#include <stdio.h>
#include <stdlib.h>
#include "GrapheListe.h"

/* ---------- fonctions internes sur les listes chaînées ---------- */

static int liste_contient(const Maillon *l, int v)
{
    for (; l; l = l->suivant)
        if (l->sommet == v) return 1;
    return 0;
}

/* Insertion triée ; renvoie 1 si inséré, 0 si déjà présent, -1 si erreur mémoire */
static int liste_inserer(Maillon **l, int v)
{
    Maillon **p = l;
    while (*p && (*p)->sommet < v) p = &(*p)->suivant;
    if (*p && (*p)->sommet == v) return 0;
    Maillon *m = malloc(sizeof *m);
    if (!m) return -1;
    m->sommet = v;
    m->suivant = *p;
    *p = m;
    return 1;
}

static int liste_retirer(Maillon **l, int v)
{
    for (Maillon **p = l; *p; p = &(*p)->suivant) {
        if ((*p)->sommet == v) {
            Maillon *t = *p;
            *p = t->suivant;
            free(t);
            return 1;
        }
    }
    return 0;
}

static int liste_longueur(const Maillon *l)
{
    int n = 0;
    for (; l; l = l->suivant) n++;
    return n;
}

static void liste_liberer(Maillon *l)
{
    while (l) {
        Maillon *t = l->suivant;
        free(l);
        l = t;
    }
}

static int sommet_valide(const GrapheListe *g, int s)
{
    return g && s >= 0 && s < g->capacite && g->present[s];
}

static int agrandir(GrapheListe *g)
{
    int nc = g->capacite * 2;
    Maillon **nl = realloc(g->listes, (size_t)nc * sizeof *nl);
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

GrapheListe *gl_creer(int nbSommets, int oriente)
{
    if (nbSommets < 0) return NULL;
    GrapheListe *g = malloc(sizeof *g);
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

void gl_detruire(GrapheListe *g)
{
    if (!g) return;
    for (int i = 0; i < g->capacite; i++) liste_liberer(g->listes[i]);
    free(g->listes);
    free(g->present);
    free(g);
}

/* ---------- sommets ---------- */

int gl_ajouterSommet(GrapheListe *g)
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

int gl_supprimerSommet(GrapheListe *g, int s)
{
    if (!sommet_valide(g, s)) return 0;
    for (int i = 0; i < g->capacite; i++)          /* arcs entrants */
        if (g->present[i] && i != s) liste_retirer(&g->listes[i], s);
    liste_liberer(g->listes[s]);                   /* arcs sortants */
    g->listes[s] = NULL;
    g->present[s] = 0;
    g->ordre--;
    return 1;
}

int gl_existeSommet(const GrapheListe *g, int s)
{
    return sommet_valide(g, s);
}

/* ---------- arcs / arêtes ---------- */

int gl_ajouterArc(GrapheListe *g, int u, int v)
{
    if (!sommet_valide(g, u) || !sommet_valide(g, v)) return 0;
    if (liste_inserer(&g->listes[u], v) != 1) return 0;
    if (!g->oriente && u != v && liste_inserer(&g->listes[v], u) != 1) {
        liste_retirer(&g->listes[u], v);           /* annule en cas d'échec */
        return 0;
    }
    return 1;
}

int gl_supprimerArc(GrapheListe *g, int u, int v)
{
    if (!sommet_valide(g, u) || !sommet_valide(g, v)) return 0;
    if (!liste_retirer(&g->listes[u], v)) return 0;
    if (!g->oriente && u != v) liste_retirer(&g->listes[v], u);
    return 1;
}

int gl_existeArc(const GrapheListe *g, int u, int v)
{
    return sommet_valide(g, u) && sommet_valide(g, v)
           && liste_contient(g->listes[u], v);
}

/* ---------- informations ---------- */

int gl_ordre(const GrapheListe *g)      { return g ? g->ordre : 0; }
int gl_capacite(const GrapheListe *g)   { return g ? g->capacite : 0; }
int gl_estOriente(const GrapheListe *g) { return g ? g->oriente : 0; }

int gl_degreSortant(const GrapheListe *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    return liste_longueur(g->listes[s]);
}

int gl_degreEntrant(const GrapheListe *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    if (!g->oriente) return gl_degreSortant(g, s);
    int d = 0;
    for (int i = 0; i < g->capacite; i++)
        if (g->present[i] && liste_contient(g->listes[i], s)) d++;
    return d;
}

int gl_degre(const GrapheListe *g, int s)
{
    if (!sommet_valide(g, s)) return -1;
    if (g->oriente) return gl_degreEntrant(g, s) + gl_degreSortant(g, s);
    return gl_degreSortant(g, s) + liste_contient(g->listes[s], s);
}

int gl_successeurs(const GrapheListe *g, int s, int *tab)
{
    if (!sommet_valide(g, s)) return 0;
    int k = 0;
    for (const Maillon *m = g->listes[s]; m; m = m->suivant) tab[k++] = m->sommet;
    return k;
}

void gl_afficher(const GrapheListe *g)
{
    if (!g) { printf("(graphe NULL)\n"); return; }
    printf("Graphe %s, ordre = %d (listes d'adjacence)\n",
           g->oriente ? "oriente" : "non oriente", g->ordre);
    for (int i = 0; i < g->capacite; i++) {
        if (!g->present[i]) continue;
        printf("%3d :", i);
        for (const Maillon *m = g->listes[i]; m; m = m->suivant)
            printf(" -> %d", m->sommet);
        printf("\n");
    }
}
