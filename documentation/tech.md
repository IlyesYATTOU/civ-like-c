# PP2I - Rapport Louis 16/03/2026

## Gestion de l'arbre de technologie et de la structure de donnée

**Fichiers :** `technologies.c`, `technologies.h`, `test_technologies.c`, `test_technologies.h`

### Structures utilisées

**Fichier :** `technologies.h`

```c
struct _Tech;
struct _List;
typedef struct _List List;
struct _Tech{
    char *name; //pointeur vers la case mémoire contenant le nom de la technologie
    char *description; //pointeur vers la case mémoire contenant la description de la technologie
    int cost; //coût en 'science'
    int status; 
    List* sons;
    void (*f)(void); //fonction qui s'executera quand la recherche de la technologie sera complété, pour appliquer les effets désirés (peut changer dans la suite du projet). 
};
typedef struct _Tech Tech;

//On représente l'arbre des technologies par un graph orienté, lui même représenté par listes d'adjacence.
struct _List{ //structure de liste chainée
    Tech* tech; //tête de liste
    struct _List *next; //Queue de liste
};
```
**Note :** Bien qu'on parle d'arbre des technologies, la structure utilisée ici se rapproche plus d'un graphe orienté, représenté par liste d'adjacence.

### Exemple d'utilisation du code

#### Au lancement du projet
On défini les technologies et leurs dépendances.
```c
Tech* root = create_root();
Tech* tech1 = create_tech(30,"Tech1","Description de Tech1",f1);
Tech* tech2 = create_tech(30,"Tech2","Description de Tech2",f2);
Tech* tech3 = create_tech(30,"Tech3","Description de Tech3",f3);
Tech* tech4 = create_tech(40,"Tech4","Description de Tech4",f4);
Tech* tech5 = create_tech(50,"Tech5","Description de Tech5",f5);

connect_to_root(tech1, root);
connect_to_root(tech2, root);
add_dependency(tech1, tech3);
add_dependency(tech1, tech4);
add_dependency(tech3, tech5);
add_dependency(tech4, tech5);
```
Dans l'exemple ci-dessus, **tech1** et **tech2** sont débloquables d'office par le joueur. Une fois **tech1** débloquée, **tech3** et **tech4** deviennent débloquables à leur tour. Enfin, une fois **tech3** *et* **tech4** débloquées, **tech5** devient débloquable.

```mermaid
graph TD
    A["Root\n(0 Science)\n racine de l'arbre"]
    A --> B["Tech1\n(30 Science)\n"]
    A --> C["Tech2\n(30 Science)\n"]
    B --> D["Tech3\n(30 science)"]
    B --> E["Tech4\n(40 science)"]
    D --> F["Tech5\n(50 science)"]
    E --> F
```

#### Une fois le jeu lancé

- À chaque tour, lancer `unlock_current_tech()`.
- Si le joueur souhaite débloquer une nouvelle technologie, disons `tech`, lancer `unlock_tech(tech)`
- Si l'on souhaite vérifier si le joueur a gagné la partie, lancer `tech_victory()`, qui retourne 1 si toutes les technologies ont été débloquées, 0 sinon.

#### Une fois le jeu fermé
On libère toutes les technologies pour éviter les fuites mémoires.
```c
free_from_root(root);
```

## À faire
- Gérer la resource de `science`.
- Créer les fonctions qui s'appliqueront lors du débloquage des technologies, voire opter pour un autre système (dans tous les cas, celà demande plus d'avancement sur les autres aspects du jeu).
- Choisir les technologies qui apparaitront dans le jeu final.
- Relier à une interface graphique. 
