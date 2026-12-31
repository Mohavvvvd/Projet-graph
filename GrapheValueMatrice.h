/*
 * GrapheValueMatrice.h
 * Bibliothèque 3 : graphes VALUÉS représentés par une matrice d'adjacence.
 *
 * On garde une matrice d'existence (adj) séparée de la matrice des poids,
 * ce qui permet d'avoir des arcs de poids 0.
 */
#ifndef GRAPHE_VALUE_MATRICE_H
#define GRAPHE_VALUE_MATRICE_H

typedef struct {
    int capacite;
    int ordre;
    int oriente;
    int *present;
    int **adj;        /* adj[u][v] = 1 si l'arc u -> v existe */
    double **poids;   /* poids[u][v] = poids de l'arc u -> v  */
} GrapheValueMatrice;

/* Création / suppression */
GrapheValueMatrice *gvm_creer(int nbSommets, int oriente);
void gvm_detruire(GrapheValueMatrice *g);

/* Sommets */
int gvm_ajouterSommet(GrapheValueMatrice *g);
int gvm_supprimerSommet(GrapheValueMatrice *g, int s);
int gvm_existeSommet(const GrapheValueMatrice *g, int s);

/* Arcs / arêtes */
int gvm_ajouterArc(GrapheValueMatrice *g, int u, int v, double poids);
int gvm_supprimerArc(GrapheValueMatrice *g, int u, int v);
int gvm_existeArc(const GrapheValueMatrice *g, int u, int v);

/* Poids : renvoient 1 si l'arc existe, 0 sinon */
int gvm_poids(const GrapheValueMatrice *g, int u, int v, double *poids);
int gvm_modifierPoids(GrapheValueMatrice *g, int u, int v, double poids);

/* Informations */
int gvm_ordre(const GrapheValueMatrice *g);
int gvm_capacite(const GrapheValueMatrice *g);
int gvm_degreSortant(const GrapheValueMatrice *g, int s);
int gvm_degreEntrant(const GrapheValueMatrice *g, int s);
int gvm_degre(const GrapheValueMatrice *g, int s);
int gvm_estOriente(const GrapheValueMatrice *g);

/* Successeurs de s et poids des arcs correspondants (poids peut être NULL) */
int gvm_successeurs(const GrapheValueMatrice *g, int s, int *tab, double *poids);

void gvm_afficher(const GrapheValueMatrice *g);

#endif
