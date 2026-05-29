# État de l’art

## Génération d'un bruit de Perlin

Fichier : `map.c`

Un bruit de Perlin est un bruit pseudo-aléatoire qui permet de générer une carte qui garde une continuité. Il est notamment utilisé dans la plupart des jeux qui nécéssitent de générer procéduralement une carte (comme Minecraft).

L'algorithme utilisé pour le généré est décrit sur cette page wikipédia.
https://fr.wikipedia.org/wiki/Bruit_de_Perlin (consultée le 10/03/26)

## Comment marche la génération de map?

On génère 3 bruits de Perlin différent: Un pour la hauteur, un pour la température, et un pour l'humidité.
Pour chaque case, on obtient donc un triplet de réel,  qui nous permette de lui attribuer un biome, grâce à cette fonction:

```
Terrain select_biome(double altitude, double temperature, double humidite)
{
    if (altitude < -0.6)
    {
        return Eau;
    }
    else if (altitude > 0.65)
    {
        return Montagne;
    }
    else if (temperature < -0.35)
    {
        return Toundra;
    }
    else if (temperature > 0.15 && humidite < -0.1)
    {
        return Desert;
    }
    else if (humidite > 0.25)
    {
        return Foret;
    }
    else
    {
        return Plaine;
    }

}
```

