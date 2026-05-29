# PP2I - Rapport sur les choix des règles du jeu

## Villes

### Villes - population

```c
void city_update_population(Game* game, Map* map, Ville* city) {
    city->food_total += city->food_tour - 2*city->population; //la nourriture nécessaire pour nourrir la population est de 2 par habitant
    int croissance = 20 + 10*city->population;
    if(city->batiments->grenier) croissance /= 1.5; // Un grenier augmente la croissance de la ville
    if(city->food_total >= croissance) {
        city->population++;
        city->food_total = 0;
    }
    else if (city->food_total < 0) { //Changement par rapport à l'énoncé: si une ville consomme autant de nourriture qu'elle en produit, elle stagne à 0 de nourrriture sans perdre de population
        if (city->population > 1) city->population--;
        else city_destroy(game, map, city); // La ville est détruite si la population tombe à 0
    }
}
```

*extrait de **src/game/cities.c**, ligne 326 à 338*


Si les dépenses d'une ville en nourriture compensent parfaitement sa production par tour suite à une naissance, la reserve de nourriture stagnera à 0. Nous avons décidé qu'une telle stagnation n'entrainera pas de baisse de population.

### Villes - production

Nous avons décidé que la production des villes augmenterai même si aucun projet est en cours.(à voire...)