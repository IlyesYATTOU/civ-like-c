# PPII-FISE-Rendez-les-malloc-de-la-ram CIV

## Arborescence du projet 

```text
PPII-FISE-Rendez-les-malloc-de-la-ram/
├── documentation <-- Dossier contenant la documentation du projetet de ses différents aspects techniques (sauvegardes...)
├── src
│   ├── game < -- fichiers source du jeu (partie logique du jeu)
│   │   ├── client <-- fichiers source de l'affichage CLI du jeu
│   │   │   └── render
│   │   └── sdl <-- fichiers source de l'affichage SDL du jeu
│   └── ressources < -- Dossier contenant les fichiers de la librairie de test snow (Copyright (c) 2018 Martin Dørum) ainsi que des fichiers de gestion des listes chainées
├── static
│   ├── cities
│   │   └── Buildings
│   │       └── MAISON
│   ├── fonts
│   ├── tiles
│   └── Ui
├── sujets <-- Dossier contenant les sujets de PPII (fournis par l'équipe éducative)
└── tests <-- Dossier contenant les tests unitaires du projet

```

## Projet réalisé par :
- Eric Negro
- Illyes Yattou
- Louis Bernamont
- Wissem Zidane

## Extention choisie

- Sauvegardes et chargement de partie depuis le menu principal

## Lancement des tests

Pour lancer les tests, vous pouvez utiliser la commande suivante dans le terminal à la racine du projet :

```bash
make test
```
Ces test sont également disponible via une pipeline sur le dépôt Gitlab du projet. La pipeline a demandé d'inclure le fichier snow.h dans le projet. Ce fichier n'a pas été crée par les membres de notre équipe, mais est une librairie de test développée par Martin Dørum. Nous avons choisi d'utiliser cette librairie après l'avoir découverte en TP de SD.

## Limitations techniques connues

- Lancer le jeu en version cli demande d'avoir le terminal en plein écran, bien qu'on puisse le réduire à volonté une fois en jeu
- Si une case est "disputée" entre deux villes, le jeu donne priorité à la ville la plus proche de la case, puis la plus récente. Cependant, quand les villes sont rechargées depuis une sauvegarde, cette logique peut ne pas être respectée.
- Si le fichier de sauvegarde est corrompu, le jeu peut planter.
- La version SDL demande beaucoups de ressources.

## Faiblesse de gestion de projet

- Nous avons eu du mal à nous organiser au milieu du projet, ce qui a entraîné des retards dans la planification et la répartition des tâches.
- Nous avons également eu du mal à communiquer efficacement au sein de l'équipe, ce qui a conduit à des malentendus, une mauvaise répartition des tâches et à des retards dans leur réalisation .
- Nous avons fait trop de Standup reunions, ce qui a pris beaucoup de temps et a parfois été contre-productif.
- L'option "Squash commit" a été utilisée au début du projet (branche `technologies`), ce qui a rendu difficile de suivre l'historique des commits et de comprendre les changements apportés au code.
- Pas de tests sur la partie graphique du projet, ce qui a rendu difficile de détecter les bugs et les problèmes de performance liés à l'affichage.
- L'idée de faire des hexagones pour les cases du jeu plutot que des carrés a rendu très compliqué la gestion de l'affichage CLI du jeu, ce qui a conduit à un retard dans la réalisation de cette partie du projet.
- Une personne par branche la majoritée du temps.