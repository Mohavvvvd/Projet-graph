/*
 * main.c
 * Programme de test des quatre bibliothèques (partie A)
 * et des algorithmes (partie B).
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "algorithmes.h"

static void titre(const char *t)
{
    printf("\n==================================================\n");
    printf("  %s\n", t);
    printf("==================================================\n");
}

static const char *oui_non(int b) { return b ? "oui" : "non"; }

/* =====================================================================
 *  PARTIE A : tests des bibliothèques
 * ===================================================================== */

static void test_graphe_matrice(void)
{
    titre("Bibliotheque 1 : GrapheMatrice");
    GrapheMatrice *g = gm_creer(5, 0);
    gm_ajouterArc(g, 0, 1);
    gm_ajouterArc(g, 0, 2);
    gm_ajouterArc(g, 1, 2);
    gm_ajouterArc(g, 3, 4);
    gm_afficher(g);

    printf("Oriente ? %s | ordre = %d\n", oui_non(gm_estOriente(g)), gm_ordre(g));
    printf("Arete 1-0 ? %s | arete 0-3 ? %s\n",
           oui_non(gm_existeArc(g, 1, 0)), oui_non(gm_existeArc(g, 0, 3)));
    printf("Ajout d'une arete deja presente (0-1) : %s\n",
           gm_ajouterArc(g, 0, 1) ? "acceptee" : "refusee");
    for (int s = 0; s < 5; s++) printf("  degre(%d) = %d\n", s, gm_degre(g, s));

    int s = gm_ajouterSommet(g);
    printf("Nouveau sommet : %d\n", s);
    gm_ajouterArc(g, s, 4);
    gm_supprimerArc(g, 0, 2);
    gm_supprimerSommet(g, 1);
    printf("Apres ajout de 5 (5-4), suppression de 0-2 et du sommet 1 :\n");
    gm_afficher(g);
    printf("Ajout d'un sommet -> reutilise la case %d\n", gm_ajouterSommet(g));
    gm_detruire(g);

    /* version orientée */
    g = gm_creer(4, 1);
    gm_ajouterArc(g, 0, 1);
    gm_ajouterArc(g, 0, 2);
    gm_ajouterArc(g, 2, 1);
    gm_ajouterArc(g, 3, 1);
    gm_ajouterArc(g, 1, 1);             /* boucle */
    gm_afficher(g);
    printf("Arc 0->1 ? %s | arc 1->0 ? %s\n",
           oui_non(gm_existeArc(g, 0, 1)), oui_non(gm_existeArc(g, 1, 0)));
    for (int i = 0; i < 4; i++)
        printf("  sommet %d : d+ = %d, d- = %d, d = %d\n", i,
               gm_degreSortant(g, i), gm_degreEntrant(g, i), gm_degre(g, i));
    gm_detruire(g);
}

static void test_graphe_liste(void)
{
    titre("Bibliotheque 2 : GrapheListe");
    GrapheListe *g = gl_creer(5, 0);
    gl_ajouterArc(g, 0, 1);
    gl_ajouterArc(g, 0, 2);
    gl_ajouterArc(g, 1, 2);
    gl_ajouterArc(g, 3, 4);
    gl_afficher(g);

    printf("Oriente ? %s | ordre = %d\n", oui_non(gl_estOriente(g)), gl_ordre(g));
    printf("Arete 1-0 ? %s | arete 0-3 ? %s\n",
           oui_non(gl_existeArc(g, 1, 0)), oui_non(gl_existeArc(g, 0, 3)));
    for (int s = 0; s < 5; s++) printf("  degre(%d) = %d\n", s, gl_degre(g, s));

    int s = gl_ajouterSommet(g);
    gl_ajouterArc(g, s, 4);
    gl_supprimerArc(g, 0, 2);
    gl_supprimerSommet(g, 1);
    printf("Apres ajout de 5 (5-4), suppression de 0-2 et du sommet 1 :\n");
    gl_afficher(g);
    gl_detruire(g);

    g = gl_creer(4, 1);
    gl_ajouterArc(g, 0, 1);
    gl_ajouterArc(g, 0, 2);
    gl_ajouterArc(g, 2, 1);
    gl_ajouterArc(g, 3, 1);
    gl_ajouterArc(g, 1, 1);
    gl_afficher(g);
    for (int i = 0; i < 4; i++)
        printf("  sommet %d : d+ = %d, d- = %d, d = %d\n", i,
               gl_degreSortant(g, i), gl_degreEntrant(g, i), gl_degre(g, i));

    /* agrandissement automatique */
    for (int i = 0; i < 6; i++) gl_ajouterSommet(g);
    gl_ajouterArc(g, 9, 0);
    printf("Apres ajout de 6 sommets et de l'arc 9->0 : ordre = %d, capacite = %d, "
           "arc 9->0 ? %s\n", gl_ordre(g), gl_capacite(g), oui_non(gl_existeArc(g, 9, 0)));
    gl_detruire(g);
}

static void test_graphe_value_matrice(void)
{
    titre("Bibliotheque 3 : GrapheValueMatrice");
    GrapheValueMatrice *g = gvm_creer(4, 1);
    gvm_ajouterArc(g, 0, 1, 4.5);
    gvm_ajouterArc(g, 0, 2, 1.0);
    gvm_ajouterArc(g, 2, 3, 0.0);        /* poids nul autorisé */
    gvm_ajouterArc(g, 3, 0, 7.0);
    gvm_afficher(g);

    double p;
    if (gvm_poids(g, 0, 1, &p)) printf("poids(0->1) = %.1f\n", p);
    gvm_modifierPoids(g, 0, 1, 2.5);
    gvm_poids(g, 0, 1, &p);
    printf("Apres modification : poids(0->1) = %.1f\n", p);
    printf("poids(1->0) existe ? %s\n", oui_non(gvm_poids(g, 1, 0, &p)));
    for (int i = 0; i < 4; i++)
        printf("  sommet %d : d+ = %d, d- = %d, d = %d\n", i,
               gvm_degreSortant(g, i), gvm_degreEntrant(g, i), gvm_degre(g, i));

    gvm_supprimerSommet(g, 2);
    int s = gvm_ajouterSommet(g);
    gvm_ajouterArc(g, s, 1, 9.0);
    printf("Apres suppression du sommet 2 puis ajout du sommet %d (arc %d->1) :\n", s, s);
    gvm_afficher(g);
    gvm_detruire(g);
}

static void test_graphe_value_liste(void)
{
    titre("Bibliotheque 4 : GrapheValueListe");
    GrapheValueListe *g = gvl_creer(4, 0);
    gvl_ajouterArc(g, 0, 1, 4.5);
    gvl_ajouterArc(g, 0, 2, 1.0);
    gvl_ajouterArc(g, 2, 3, 3.0);
    gvl_afficher(g);

    double p;
    gvl_modifierPoids(g, 1, 0, 8.0);    /* non orienté : modifie les deux sens */
    gvl_poids(g, 0, 1, &p);
    printf("Apres modifierPoids(1,0,8) : poids(0-1) = %.1f\n", p);
    printf("Oriente ? %s | ordre = %d\n", oui_non(gvl_estOriente(g)), gvl_ordre(g));
    for (int i = 0; i < 4; i++) printf("  degre(%d) = %d\n", i, gvl_degre(g, i));

    gvl_supprimerArc(g, 2, 0);
    gvl_supprimerSommet(g, 3);
    printf("Apres suppression de l'arete 2-0 et du sommet 3 :\n");
    gvl_afficher(g);
    gvl_detruire(g);
}

/* =====================================================================
 *  PARTIE B : tests des algorithmes
 * ===================================================================== */

static void afficher_composantes(const char *nom, const int *comp, int n, int nb)
{
    printf("%s : %d\n", nom, nb);
    for (int c = 0; c < nb; c++) {
        printf("   C%d = {", c + 1);
        int premier = 1;
        for (int s = 0; s < n; s++)
            if (comp[s] == c) { printf(premier ? " %d" : ", %d", s); premier = 0; }
        printf(" }\n");
    }
}

static void demo_parcours(const char *nom, const VueGraphe *v, int depart)
{
    int n = v->capacite(v->graphe);
    int *ordre = malloc((size_t)n * sizeof *ordre);
    int *dist = malloc((size_t)n * sizeof *dist);
    int *pere = malloc((size_t)n * sizeof *pere);
    int *comp = malloc((size_t)n * sizeof *comp);

    printf("\n--- %s ---\n", nom);

    int k = dfs(v, depart, ordre);
    printf("DFS depuis %d :", depart);
    for (int i = 0; i < k; i++) printf(" %d", ordre[i]);
    printf("\n");

    k = bfs(v, depart, ordre, dist, pere);
    printf("BFS depuis %d :", depart);
    for (int i = 0; i < k; i++) printf(" %d", ordre[i]);
    printf("\nDistances (en nombre d'arcs) depuis %d :\n", depart);
    for (int s = 0; s < n; s++) {
        if (!v->existeSommet(v->graphe, s)) continue;
        if (dist[s] < 0) { printf("   %d : inaccessible\n", s); continue; }
        printf("   %d : %d   (", s, dist[s]);
        afficher_chemin(pere, s);
        printf(")\n");
    }

    int nb = composantes_connexes(v, comp);
    afficher_composantes(v->estOriente(v->graphe) ? "Composantes faiblement connexes"
                                                  : "Composantes connexes", comp, n, nb);
    if (v->estOriente(v->graphe)) {
        nb = composantes_fortement_connexes(v, comp);
        afficher_composantes("Composantes fortement connexes", comp, n, nb);
        printf("Fortement connexe ? %s\n", oui_non(est_connexe(v)));
    } else {
        printf("Connexe ? %s\n", oui_non(est_connexe(v)));
    }

    free(ordre);
    free(dist);
    free(pere);
    free(comp);
}

static void demo_dijkstra(const char *nom, const VueGrapheValue *v, int source)
{
    int n = v->capacite(v->graphe);
    double *dist = malloc((size_t)n * sizeof *dist);
    int *pere = malloc((size_t)n * sizeof *pere);

    printf("\n--- %s ---\n", nom);
    if (!dijkstra(v, source, dist, pere)) {
        printf("Dijkstra impossible.\n");
    } else {
        printf("Plus courts chemins depuis %d :\n", source);
        for (int s = 0; s < n; s++) {
            if (!v->existeSommet(v->graphe, s)) continue;
            if (isinf(dist[s])) { printf("   %d : inaccessible\n", s); continue; }
            printf("   %d : %5.1f   (", s, dist[s]);
            afficher_chemin(pere, s);
            printf(")\n");
        }
    }
    free(dist);
    free(pere);
}

static void test_parcours(void)
{
    titre("Partie B : DFS, BFS et connexite");

    /* Graphe non orienté à deux composantes :
     *   0 - 1 - 3 - 4      5 - 6 - 7
     *    \     /
     *      2                                   */
    int aretes[][2] = { {0,1}, {0,2}, {1,3}, {2,3}, {3,4}, {5,6}, {6,7} };
    int na = (int)(sizeof aretes / sizeof aretes[0]);

    GrapheMatrice *gm = gm_creer(8, 0);
    GrapheListe *gl = gl_creer(8, 0);
    for (int i = 0; i < na; i++) {
        gm_ajouterArc(gm, aretes[i][0], aretes[i][1]);
        gl_ajouterArc(gl, aretes[i][0], aretes[i][1]);
    }
    VueGraphe vm = vue_matrice(gm), vl = vue_liste(gl);
    demo_parcours("Non oriente, matrice d'adjacence", &vm, 0);
    demo_parcours("Non oriente, listes d'adjacence", &vl, 0);

    printf("\nOn relie les deux composantes par l'arete 4-5 :\n");
    gm_ajouterArc(gm, 4, 5);
    printf("Connexe ? %s\n", oui_non(est_connexe(&vm)));
    gm_detruire(gm);
    gl_detruire(gl);

    /* Graphe orienté :
     *   0 -> 1 -> 2 -> 0        (CFC {0,1,2})
     *   2 -> 3 -> 4 -> 5 -> 3   (CFC {3,4,5})
     *   6 -> 5, 6 -> 7          ({6} et {7})     */
    int arcs[][2] = { {0,1}, {1,2}, {2,0}, {2,3}, {3,4}, {4,5}, {5,3}, {6,5}, {6,7} };
    int nc = (int)(sizeof arcs / sizeof arcs[0]);
    gm = gm_creer(8, 1);
    gl = gl_creer(8, 1);
    for (int i = 0; i < nc; i++) {
        gm_ajouterArc(gm, arcs[i][0], arcs[i][1]);
        gl_ajouterArc(gl, arcs[i][0], arcs[i][1]);
    }
    vm = vue_matrice(gm);
    vl = vue_liste(gl);
    demo_parcours("Oriente, matrice d'adjacence", &vm, 0);
    demo_parcours("Oriente, listes d'adjacence", &vl, 0);

    printf("\nOn ajoute 5->2, 7->6 et 3->6 pour rendre le graphe fortement connexe :\n");
    gl_ajouterArc(gl, 5, 2);
    gl_ajouterArc(gl, 7, 6);
    gl_ajouterArc(gl, 3, 6);
    printf("Fortement connexe ? %s\n", oui_non(est_connexe(&vl)));
    gm_detruire(gm);
    gl_detruire(gl);
}

static void test_dijkstra(void)
{
    titre("Partie B : algorithme de Dijkstra");

    /* Graphe non orienté valué classique (6 sommets) */
    struct { int u, v; double p; } aretes[] = {
        {0,1,7}, {0,2,9}, {0,5,14}, {1,2,10}, {1,3,15},
        {2,3,11}, {2,5,2}, {3,4,6}, {4,5,9}
    };
    int na = (int)(sizeof aretes / sizeof aretes[0]);

    GrapheValueMatrice *gm = gvm_creer(6, 0);
    GrapheValueListe *gl = gvl_creer(6, 0);
    for (int i = 0; i < na; i++) {
        gvm_ajouterArc(gm, aretes[i].u, aretes[i].v, aretes[i].p);
        gvl_ajouterArc(gl, aretes[i].u, aretes[i].v, aretes[i].p);
    }
    gvl_afficher(gl);

    VueGrapheValue vm = vuev_matrice(gm), vl = vuev_liste(gl);
    demo_dijkstra("Dijkstra, matrice d'adjacence", &vm, 0);
    demo_dijkstra("Dijkstra, listes d'adjacence", &vl, 0);

    printf("\nOn passe le poids de l'arete 2-5 de 2 a 20 :\n");
    gvl_modifierPoids(gl, 2, 5, 20);
    demo_dijkstra("Dijkstra, listes d'adjacence (apres modification)", &vl, 0);

    /* Les parcours fonctionnent aussi sur les graphes valués */
    VueGraphe vp = vue_value_matrice(gm);
    printf("\nGraphe value connexe ? %s\n", oui_non(est_connexe(&vp)));

    /* Sommet inaccessible et poids négatif */
    gvm_ajouterSommet(gm);
    demo_dijkstra("Dijkstra avec un sommet isole (6)", &vm, 0);
    gvm_ajouterArc(gm, 6, 0, -1.0);
    demo_dijkstra("Dijkstra avec un poids negatif", &vm, 0);

    gvm_detruire(gm);
    gvl_detruire(gl);
}

int main(void)
{
    test_graphe_matrice();
    test_graphe_liste();
    test_graphe_value_matrice();
    test_graphe_value_liste();
    test_parcours();
    test_dijkstra();
    return 0;
}
