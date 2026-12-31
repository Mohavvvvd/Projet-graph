/*
 * algorithmes.h
 * Partie B : algorithmes classiques sur les graphes.
 *
 * Pour écrire chaque algorithme UNE seule fois tout en l'appliquant aux
 * quatre bibliothèques, on passe par une "vue" : une petite structure qui
 * contient le graphe et des pointeurs vers les fonctions de sa bibliothèque.
 *   - VueGraphe      : utilisée par DFS, BFS et la connexité
 *                      (fonctionne aussi sur les graphes valués, poids ignorés)
 *   - VueGrapheValue : utilisée par Dijkstra (graphes valués uniquement)
 */
#ifndef ALGORITHMES_H
#define ALGORITHMES_H

#include "GrapheMatrice.h"
#include "GrapheListe.h"
#include "GrapheValueMatrice.h"
#include "GrapheValueListe.h"

typedef struct {
    const void *graphe;
    int (*capacite)(const void *g);
    int (*existeSommet)(const void *g, int s);
    int (*estOriente)(const void *g);
    int (*successeurs)(const void *g, int s, int *tab);
} VueGraphe;

typedef struct {
    const void *graphe;
    int (*capacite)(const void *g);
    int (*existeSommet)(const void *g, int s);
    int (*estOriente)(const void *g);
    int (*successeurs)(const void *g, int s, int *tab, double *poids);
} VueGrapheValue;

/* ---------- construction des vues (parcours.c) ---------- */
VueGraphe vue_matrice(const GrapheMatrice *g);
VueGraphe vue_liste(const GrapheListe *g);
VueGraphe vue_value_matrice(const GrapheValueMatrice *g);
VueGraphe vue_value_liste(const GrapheValueListe *g);

/* ---------- construction des vues valuées (plus_courts_chemins.c) ---------- */
VueGrapheValue vuev_matrice(const GrapheValueMatrice *g);
VueGrapheValue vuev_liste(const GrapheValueListe *g);

/*
 * Les tableaux passés en paramètre doivent avoir au moins
 * capacite(graphe) cases. Ils sont indexés par numéro de sommet.
 */

/* DFS depuis `depart` : remplit ordre[] avec les sommets dans l'ordre de
 * visite (ordre peut être NULL). Renvoie le nombre de sommets visités,
 * -1 si erreur. */
int dfs(const VueGraphe *v, int depart, int *ordre);

/* Composantes connexes (par DFS). comp[s] = numéro de composante de s,
 * -1 si s n'existe pas. Pour un graphe orienté, on calcule les composantes
 * faiblement connexes (orientation ignorée). Renvoie le nombre de
 * composantes, -1 si erreur. */
int composantes_connexes(const VueGraphe *v, int *comp);

/* BFS depuis `depart` : ordre[] (peut être NULL), dist[s] = nombre d'arcs
 * minimal de depart à s (-1 si inaccessible), pere[s] = prédécesseur dans
 * l'arbre BFS (-1 si aucun). Renvoie le nombre de sommets visités. */
int bfs(const VueGraphe *v, int depart, int *ordre, int *dist, int *pere);

/* Composantes fortement connexes (algorithme de Tarjan). Même convention
 * que composantes_connexes. Renvoie le nombre de composantes. */
int composantes_fortement_connexes(const VueGraphe *v, int *comp);

/* Non orienté : 1 si connexe. Orienté : 1 si fortement connexe.
 * Renvoie 0 sinon, -1 si erreur. */
int est_connexe(const VueGraphe *v);

/* Dijkstra depuis `source` : dist[s] = distance minimale (INFINITY si
 * inaccessible), pere[s] = prédécesseur sur le plus court chemin.
 * Renvoie 1 si succès, 0 si erreur (source invalide ou poids négatif). */
int dijkstra(const VueGrapheValue *v, int source, double *dist, int *pere);

/* Affiche le chemin racine -> cible à partir d'un tableau de pères */
void afficher_chemin(const int *pere, int cible);

#endif
