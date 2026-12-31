/*
 * GrapheListe.h
 * Bibliothèque 2 : graphes NON valués représentés par des listes d'adjacence.
 *
 * Chaque sommet s possède une liste chaînée (triée) de ses successeurs.
 * Même convention d'identifiants que GrapheMatrice : un sommet supprimé
 * libère sa case, réutilisée par le prochain ajout.
 */
#ifndef GRAPHE_LISTE_H
#define GRAPHE_LISTE_H

typedef struct Maillon {
    int sommet;
    struct Maillon *suivant;
} Maillon;

typedef struct {
    int capacite;      /* nombre de cases du tableau de listes */
    int ordre;         /* nombre de sommets présents           */
    int oriente;       /* 1 = orienté, 0 = non orienté         */
    int *present;      /* present[s] = 1 si le sommet existe   */
    Maillon **listes;  /* listes[s] = successeurs de s         */
} GrapheListe;

/* Création / suppression */
GrapheListe *gl_creer(int nbSommets, int oriente);
void gl_detruire(GrapheListe *g);

/* Sommets */
int gl_ajouterSommet(GrapheListe *g);
int gl_supprimerSommet(GrapheListe *g, int s);
int gl_existeSommet(const GrapheListe *g, int s);

/* Arcs / arêtes */
int gl_ajouterArc(GrapheListe *g, int u, int v);
int gl_supprimerArc(GrapheListe *g, int u, int v);
int gl_existeArc(const GrapheListe *g, int u, int v);

/* Informations */
int gl_ordre(const GrapheListe *g);
int gl_capacite(const GrapheListe *g);
int gl_degreSortant(const GrapheListe *g, int s);
int gl_degreEntrant(const GrapheListe *g, int s);
int gl_degre(const GrapheListe *g, int s);
int gl_estOriente(const GrapheListe *g);

int gl_successeurs(const GrapheListe *g, int s, int *tab);

void gl_afficher(const GrapheListe *g);

#endif
