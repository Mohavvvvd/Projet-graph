/*
 * GrapheMatrice.h
 * Bibliothèque 1 : graphes NON valués représentés par une matrice d'adjacence.
 *
 * Les sommets sont identifiés par des entiers 0..capacite-1.
 * Un sommet supprimé laisse une case libre (present[s] == 0) qui sera
 * réutilisée par le prochain ajout : les identifiants des autres sommets
 * ne changent donc jamais.
 */
#ifndef GRAPHE_MATRICE_H
#define GRAPHE_MATRICE_H

typedef struct {
    int capacite;   /* taille allouée de la matrice (capacite x capacite) */
    int ordre;      /* nombre de sommets présents                        */
    int oriente;    /* 1 = graphe orienté, 0 = non orienté               */
    int *present;   /* present[s] = 1 si le sommet s existe              */
    int **adj;      /* adj[u][v] = 1 s'il existe un arc u -> v           */
} GrapheMatrice;

/* Création / suppression */
GrapheMatrice *gm_creer(int nbSommets, int oriente);
void gm_detruire(GrapheMatrice *g);

/* Sommets (ajout : renvoie l'identifiant du nouveau sommet, -1 si erreur) */
int gm_ajouterSommet(GrapheMatrice *g);
int gm_supprimerSommet(GrapheMatrice *g, int s);
int gm_existeSommet(const GrapheMatrice *g, int s);

/* Arcs / arêtes (renvoient 1 si succès, 0 sinon) */
int gm_ajouterArc(GrapheMatrice *g, int u, int v);
int gm_supprimerArc(GrapheMatrice *g, int u, int v);
int gm_existeArc(const GrapheMatrice *g, int u, int v);

/* Informations (degrés : -1 si le sommet n'existe pas) */
int gm_ordre(const GrapheMatrice *g);
int gm_capacite(const GrapheMatrice *g);
int gm_degreSortant(const GrapheMatrice *g, int s);
int gm_degreEntrant(const GrapheMatrice *g, int s);
int gm_degre(const GrapheMatrice *g, int s);
int gm_estOriente(const GrapheMatrice *g);

/* Remplit tab avec les successeurs de s, renvoie leur nombre */
int gm_successeurs(const GrapheMatrice *g, int s, int *tab);

void gm_afficher(const GrapheMatrice *g);

#endif
