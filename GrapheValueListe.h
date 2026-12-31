/*
 * GrapheValueListe.h
 * Bibliothèque 4 : graphes VALUÉS représentés par des listes d'adjacence.
 */
#ifndef GRAPHE_VALUE_LISTE_H
#define GRAPHE_VALUE_LISTE_H

typedef struct MaillonValue {
    int sommet;
    double poids;
    struct MaillonValue *suivant;
} MaillonValue;

typedef struct {
    int capacite;
    int ordre;
    int oriente;
    int *present;
    MaillonValue **listes;
} GrapheValueListe;

/* Création / suppression */
GrapheValueListe *gvl_creer(int nbSommets, int oriente);
void gvl_detruire(GrapheValueListe *g);

/* Sommets */
int gvl_ajouterSommet(GrapheValueListe *g);
int gvl_supprimerSommet(GrapheValueListe *g, int s);
int gvl_existeSommet(const GrapheValueListe *g, int s);

/* Arcs / arêtes */
int gvl_ajouterArc(GrapheValueListe *g, int u, int v, double poids);
int gvl_supprimerArc(GrapheValueListe *g, int u, int v);
int gvl_existeArc(const GrapheValueListe *g, int u, int v);

/* Poids */
int gvl_poids(const GrapheValueListe *g, int u, int v, double *poids);
int gvl_modifierPoids(GrapheValueListe *g, int u, int v, double poids);

/* Informations */
int gvl_ordre(const GrapheValueListe *g);
int gvl_capacite(const GrapheValueListe *g);
int gvl_degreSortant(const GrapheValueListe *g, int s);
int gvl_degreEntrant(const GrapheValueListe *g, int s);
int gvl_degre(const GrapheValueListe *g, int s);
int gvl_estOriente(const GrapheValueListe *g);

int gvl_successeurs(const GrapheValueListe *g, int s, int *tab, double *poids);

void gvl_afficher(const GrapheValueListe *g);

#endif
