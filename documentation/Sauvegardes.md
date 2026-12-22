# PP2I - Rapport Louis 16/03/2026

## Gestion des sauvegardes

**Fichiers :** `src/game/sauvegarde.c`, `src/game/sauvegarde.h`

### Spécifications

- La sauvegarde est stockée dans le fichier `save.csv`, qui contient les informations nécessaires pour restaurer l'état du jeu. Ce fichier est structuré de manière à permettre une lecture facile et une restauration précise de l'état du jeu. Ce fichier n'est pas suivi par git, ce qui permet de conserver les sauvegardes locales sans les partager avec d'autres développeurs.
- Lors de la sauvegarde, les informations suivantes sont enregistrées :
  - La taille de la carte (L x l)
  - Les differentes ressources
  - Les villes et leurs caractéristiques (population, production, etc.)
  - L'état de la technologie (technologies débloquées, en cours de recherche, etc.)
  - Les unités présentes sur la carte et leurs caractéristiques (position, type, etc.)

- Le fichier `test_save.csv` est utilisé pour les tests unitaires afin de vérifier que la sauvegarde et le chargement fonctionnent correctement. Il n'est pas suivi par git.

- Lors du chargement d'une partie, le jeu lit les informations du fichier `save.csv` et restaure l'état du jeu en conséquence. Cela inclut la reconstruction de la carte, la réinitialisation des ressources, la restauration des villes et de leurs caractéristiques, la mise à jour de l'état de la technologie, et la réinitialisation des unités présentes sur la carte.

- Si le joueur sauvegarde une partie avec une carte de taille `L1xl1`, puis charge cette partie, la carte doit restera de taille `L1xl1`, même si le jeu a été lancé avec une carte de taille `L2xl2` (avec `L1 != L2` ou `l1 != l2`). L'emplacement du curseur n'est pas enregistré : au chargement, la version terminal le place sur une ville.

### Formats des fichiers de sauvegarde
Le format de sauvegarde est conçu pour être simple et lisible, facilitant ainsi la restauration de l'état du jeu. Voici un exemple de structure de fichier `save.csv` :

```c
//Sauvegarde des paramètres globaux du jeu
GAME,map->seed,map->hauteur,map->largeur, game->tour, game->science_totale, game->or_total, game->nb_ville, game->nb_units, get_node_index(game->current_tech)

//Sauvegarde des technologies
TECH_PROGRESS, save_tech_progress()

//Sauvegarde des villes
CITY, city->x, city->y, city->population, city->production, city->hp, city->id, city->food_total, batiment_to_int(city->batiments), city_projet_to_int(city->projet)

//Sauvegarde des unités
UNIT, type_to_int(u->type), u->x, u->y, u->hp, u->attack, u->defense, u->ally, u->pm, u->id

//Sauvegarde des camps barbares
CAMP, x, y
```

- Lors du chargement, le jeu lit chaque ligne du fichier `save.csv` et utilise les informations pour restaurer l'état du jeu. Par exemple, les lignes commençant par `GAME` sont utilisées pour restaurer les paramètres globaux du jeu, les lignes commençant par `CITY` sont utilisées pour restaurer les villes, les lignes commençant par `UNIT` sont utilisées pour restaurer les unités, et les lignes commençant par `TECH_PROGRESS` sont utilisées pour restaurer l'état de la technologie.
- Les technologies sont écrites avant les villes et les unités, car certains projets (guerrier, bibliothèque, marché, muraille) et les points de mouvement en dépendent.
- Un fichier qui ne commence pas par une ligne `GAME` est refusé et la partie en cours est conservée.
- Si des informations sont incorrectes dans une ligne, celle-ci est ignorée et le jeu continue à charger les autres informations. Par exemple, si une ligne de ville contient des coordonnées invalides, cette ville ne sera pas restaurée, mais les autres villes et les autres éléments du jeu seront chargés normalement.
- Certains parametres, comme la production de nourriture d'une ville, sont reconstitués lors du chargement de la sauvegarde, les valeurs sont reconstituées en fonction du type de cases et de la taille de la ville.
