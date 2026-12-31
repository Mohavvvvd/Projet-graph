# Bibliothèques C de gestion de graphes (ALGRAPHE – MR1GL)

## Fichiers

| Fichier | Rôle |
|---|---|
| `GrapheMatrice.h/.c` | Bibliothèque 1 : non valué, matrice d'adjacence (préfixe `gm_`) |
| `GrapheListe.h/.c` | Bibliothèque 2 : non valué, listes d'adjacence (préfixe `gl_`) |
| `GrapheValueMatrice.h/.c` | Bibliothèque 3 : valué, matrice d'adjacence (préfixe `gvm_`) |
| `GrapheValueListe.h/.c` | Bibliothèque 4 : valué, listes d'adjacence (préfixe `gvl_`) |
| `algorithmes.h` | Déclarations de la partie B |
| `parcours.c` | DFS, BFS (distances), composantes connexes, composantes fortement connexes (Tarjan), connexité |
| `plus_courts_chemins.c` | Dijkstra |
| `main.c` | Tests de toutes les bibliothèques et de tous les algorithmes |

## Compilation

```
make
./graphes
```

Sans `make` : `gcc -std=c99 -Wall *.c -o graphes -lm`

## Choix de conception

- **Identifiants stables** : les sommets sont numérotés de 0 à capacite-1. Supprimer un sommet libère sa case (`present[s] = 0`) sans renuméroter les autres, et le prochain ajout la réutilise. Quand le tableau est plein, la capacité double automatiquement.
- **Orienté / non orienté** : choisi à la création. En non orienté, chaque arête est stockée dans les deux sens. Le degré total compte une boucle deux fois.
- **Matrice valuée** : une matrice d'existence est séparée de la matrice des poids, ce qui autorise les arcs de poids 0.
- **Listes triées** : les successeurs sont gardés triés, donc les parcours donnent le même ordre avec les deux représentations.
- **Vues (`VueGraphe`, `VueGrapheValue`)** : chaque algorithme est écrit une seule fois et appelle la bibliothèque à travers des pointeurs de fonctions. Le même DFS fonctionne donc sur les quatre bibliothèques.
- **Connexité** : pour un graphe non orienté, on teste s'il n'y a qu'une composante connexe. Pour un graphe orienté, on teste s'il n'y a qu'une composante fortement connexe (Tarjan). On calcule aussi les composantes faiblement connexes.
- **Dijkstra** : complexité O(n² + m). La fonction refuse les graphes ayant un poids négatif.
