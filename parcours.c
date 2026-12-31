/*
 * parcours.c
 * Partie B : DFS, BFS, composantes connexes et fortement connexes,
 * vérification de la connexité.
 */
#include <stdio.h>
#include <stdlib.h>
#include "algorithmes.h"

/* =====================================================================
 *  Vues : adaptateurs entre les bibliothèques et les algorithmes
 * ===================================================================== */

static int m_cap(const void *g)               { return gm_capacite(g); }
static int m_exi(const void *g, int s)        { return gm_existeSommet(g, s); }
static int m_ori(const void *g)               { return gm_estOriente(g); }
static int m_suc(const void *g, int s, int *t){ return gm_successeurs(g, s, t); }

static int l_cap(const void *g)               { return gl_capacite(g); }
static int l_exi(const void *g, int s)        { return gl_existeSommet(g, s); }
static int l_ori(const void *g)               { return gl_estOriente(g); }
static int l_suc(const void *g, int s, int *t){ return gl_successeurs(g, s, t); }

static int vm_cap(const void *g)               { return gvm_capacite(g); }
static int vm_exi(const void *g, int s)        { return gvm_existeSommet(g, s); }
static int vm_ori(const void *g)               { return gvm_estOriente(g); }
static int vm_suc(const void *g, int s, int *t){ return gvm_successeurs(g, s, t, NULL); }

static int vl_cap(const void *g)               { return gvl_capacite(g); }
static int vl_exi(const void *g, int s)        { return gvl_existeSommet(g, s); }
static int vl_ori(const void *g)               { return gvl_estOriente(g); }
static int vl_suc(const void *g, int s, int *t){ return gvl_successeurs(g, s, t, NULL); }

VueGraphe vue_matrice(const GrapheMatrice *g)
{
    VueGraphe v = { g, m_cap, m_exi, m_ori, m_suc };
    return v;
}

VueGraphe vue_liste(const GrapheListe *g)
{
    VueGraphe v = { g, l_cap, l_exi, l_ori, l_suc };
    return v;
}

VueGraphe vue_value_matrice(const GrapheValueMatrice *g)
{
    VueGraphe v = { g, vm_cap, vm_exi, vm_ori, vm_suc };
    return v;
}

VueGraphe vue_value_liste(const GrapheValueListe *g)
{
    VueGraphe v = { g, vl_cap, vl_exi, vl_ori, vl_suc };
    return v;
}

/* =====================================================================
 *  Copie locale des voisins
 *  On interroge la bibliothèque une fois pour chaque sommet et on garde
 *  le résultat : les parcours restent en O(n + m) quelle que soit la
 *  représentation.
 * ===================================================================== */

typedef struct {
    int n;          /* capacité du graphe */
    int *deg;       /* deg[u] = nombre de voisins de u */
    int **voisins;  /* voisins[u][i] */
} Adjacence;

static void adj_liberer(Adjacence *a)
{
    if (a->voisins)
        for (int u = 0; u < a->n; u++) free(a->voisins[u]);
    free(a->voisins);
    free(a->deg);
}

/* symetrique = 1 : on ajoute aussi l'arc inverse (orientation ignorée) */
static int adj_charger(const VueGraphe *v, Adjacence *a, int symetrique)
{
    int n = v->capacite(v->graphe);
    a->n = n;
    a->deg = calloc((size_t)n, sizeof *a->deg);
    a->voisins = calloc((size_t)n, sizeof *a->voisins);
    int *buf = malloc((size_t)n * sizeof *buf);
    int *pos = calloc((size_t)n, sizeof *pos);
    int ok = a->deg && a->voisins && buf && pos;

    for (int u = 0; ok && u < n; u++) {               /* 1. compter */
        if (!v->existeSommet(v->graphe, u)) continue;
        int k = v->successeurs(v->graphe, u, buf);
        a->deg[u] += k;
        if (symetrique)
            for (int i = 0; i < k; i++) a->deg[buf[i]]++;
    }
    for (int u = 0; ok && u < n; u++) {               /* 2. allouer */
        a->voisins[u] = malloc((size_t)(a->deg[u] > 0 ? a->deg[u] : 1) * sizeof(int));
        if (!a->voisins[u]) ok = 0;
    }
    for (int u = 0; ok && u < n; u++) {               /* 3. remplir */
        if (!v->existeSommet(v->graphe, u)) continue;
        int k = v->successeurs(v->graphe, u, buf);
        for (int i = 0; i < k; i++) {
            int w = buf[i];
            a->voisins[u][pos[u]++] = w;
            if (symetrique) a->voisins[w][pos[w]++] = u;
        }
    }
    free(buf);
    free(pos);
    if (!ok) adj_liberer(a);
    return ok;
}

/* =====================================================================
 *  DFS (parcours en profondeur)
 * ===================================================================== */

static void dfs_rec(const Adjacence *a, int u, int *marque, int numero,
                    int *ordre, int *nb)
{
    marque[u] = numero;
    if (ordre) ordre[*nb] = u;
    (*nb)++;
    for (int i = 0; i < a->deg[u]; i++) {
        int w = a->voisins[u][i];
        if (marque[w] == -1) dfs_rec(a, w, marque, numero, ordre, nb);
    }
}

int dfs(const VueGraphe *v, int depart, int *ordre)
{
    if (!v || !v->existeSommet(v->graphe, depart)) return -1;
    Adjacence a;
    if (!adj_charger(v, &a, 0)) return -1;
    int *marque = malloc((size_t)a.n * sizeof *marque);
    if (!marque) { adj_liberer(&a); return -1; }
    for (int i = 0; i < a.n; i++) marque[i] = -1;

    int nb = 0;
    dfs_rec(&a, depart, marque, 0, ordre, &nb);

    free(marque);
    adj_liberer(&a);
    return nb;
}

int composantes_connexes(const VueGraphe *v, int *comp)
{
    if (!v || !comp) return -1;
    Adjacence a;
    if (!adj_charger(v, &a, v->estOriente(v->graphe))) return -1;

    for (int i = 0; i < a.n; i++) comp[i] = -1;
    int nbComp = 0, nb = 0;
    for (int s = 0; s < a.n; s++) {
        if (v->existeSommet(v->graphe, s) && comp[s] == -1) {
            dfs_rec(&a, s, comp, nbComp, NULL, &nb);
            nbComp++;
        }
    }
    adj_liberer(&a);
    return nbComp;
}

/* =====================================================================
 *  BFS (parcours en largeur) et distances
 * ===================================================================== */

int bfs(const VueGraphe *v, int depart, int *ordre, int *dist, int *pere)
{
    if (!v || !dist || !pere || !v->existeSommet(v->graphe, depart)) return -1;
    Adjacence a;
    if (!adj_charger(v, &a, 0)) return -1;
    int *file = malloc((size_t)a.n * sizeof *file);
    if (!file) { adj_liberer(&a); return -1; }

    for (int i = 0; i < a.n; i++) { dist[i] = -1; pere[i] = -1; }
    int tete = 0, queue = 0;
    dist[depart] = 0;
    file[queue++] = depart;

    while (tete < queue) {
        int u = file[tete++];
        if (ordre) ordre[tete - 1] = u;
        for (int i = 0; i < a.deg[u]; i++) {
            int w = a.voisins[u][i];
            if (dist[w] == -1) {
                dist[w] = dist[u] + 1;
                pere[w] = u;
                file[queue++] = w;
            }
        }
    }
    free(file);
    adj_liberer(&a);
    return queue;
}

/* =====================================================================
 *  Composantes fortement connexes (Tarjan)
 * ===================================================================== */

typedef struct {
    const Adjacence *a;
    int *index, *bas, *surPile, *pile, *comp;
    int hautPile, compteur, nbComp;
} Tarjan;

static void tarjan_rec(Tarjan *t, int u)
{
    t->index[u] = t->bas[u] = t->compteur++;
    t->pile[t->hautPile++] = u;
    t->surPile[u] = 1;

    for (int i = 0; i < t->a->deg[u]; i++) {
        int w = t->a->voisins[u][i];
        if (t->index[w] == -1) {
            tarjan_rec(t, w);
            if (t->bas[w] < t->bas[u]) t->bas[u] = t->bas[w];
        } else if (t->surPile[w] && t->index[w] < t->bas[u]) {
            t->bas[u] = t->index[w];
        }
    }

    if (t->bas[u] == t->index[u]) {          /* u est la racine d'une CFC */
        int w;
        do {
            w = t->pile[--t->hautPile];
            t->surPile[w] = 0;
            t->comp[w] = t->nbComp;
        } while (w != u);
        t->nbComp++;
    }
}

int composantes_fortement_connexes(const VueGraphe *v, int *comp)
{
    if (!v || !comp) return -1;
    Adjacence a;
    if (!adj_charger(v, &a, 0)) return -1;

    int n = a.n;
    Tarjan t = { &a, malloc((size_t)n * sizeof(int)), malloc((size_t)n * sizeof(int)),
                 calloc((size_t)n, sizeof(int)), malloc((size_t)n * sizeof(int)),
                 comp, 0, 0, 0 };
    int res = -1;
    if (t.index && t.bas && t.surPile && t.pile) {
        for (int i = 0; i < n; i++) { t.index[i] = -1; comp[i] = -1; }
        for (int s = 0; s < n; s++)
            if (v->existeSommet(v->graphe, s) && t.index[s] == -1)
                tarjan_rec(&t, s);
        res = t.nbComp;
    }
    free(t.index);
    free(t.bas);
    free(t.surPile);
    free(t.pile);
    adj_liberer(&a);
    return res;
}

/* =====================================================================
 *  Connexité
 * ===================================================================== */

int est_connexe(const VueGraphe *v)
{
    if (!v) return -1;
    int n = v->capacite(v->graphe);
    int *comp = malloc((size_t)n * sizeof *comp);
    if (!comp) return -1;
    int nb = v->estOriente(v->graphe) ? composantes_fortement_connexes(v, comp)
                                      : composantes_connexes(v, comp);
    free(comp);
    if (nb < 0) return -1;
    return nb <= 1;     /* le graphe vide ou à un sommet est connexe */
}
