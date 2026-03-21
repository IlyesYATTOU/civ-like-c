# Planning des tâches – Projet PPII Civilization

```bash 
Lien trello pour la gdp
https://trello.com/invite/b/69abe7057b7db9e8e120f9bb/ATTIc7734bb48c1b18ede0aefeae262f3434417D8380/mon-tableau-trello 

```
Le développement est organisé en trois phases :

1. moteur du jeu jouable (CLI)
2. interface graphique SDL
3. extensions et finalisation

---

# Phase 1 — Jeu jouable en CLI

## Jalon S1 — Mise en place du projet

Tâches :

* définir la structure du projet
* créer les dossiers `src`, `src/game`, `src/client`, `tests`, `docs`
* créer le `Makefile`
* créer le fichier `README.md`
* définir les structures principales :

  * Game
  * Map
  * Tile
  * Player
  * Unit
* documenter l’architecture initiale

---

## Jalon S2 — Génération de la carte

Tâches :

* implémenter la structure `Tile`
* implémenter la structure `Map`
* générer une carte
* définir les types de terrain :

  * plaine
  * montagne
  * eau
  * forêt

* implémenter une graine aléatoire (`seed`)
* afficher la carte dans la console (mode debug)

---

## Jalon S3 — Joueurs et unités

Tâches :

* implémenter la structure `Player`
* implémenter la structure `Unit`
* gérer la création des joueurs
* placer les unités initiales
* implémenter les déplacements d’unités
* vérifier les déplacements valides
* gérer les limites de la carte

---

## Jalon S4 — Boucle de jeu CLI

Tâches :

* implémenter la boucle principale du jeu
* gérer les tours des joueurs
* afficher la carte en ASCII
* afficher les unités sur la carte
* lire les commandes du joueur


---

# Phase 2 — Interface graphique SDL

## Jalon S5 — Initialisation SDL

Tâches :

* installer SDL
* initialiser SDL
* créer une fenêtre
* créer un renderer
* implémenter la boucle SDL

---

## Jalon S6 — Affichage de la carte

Tâches :

* charger les textures
* afficher la grille de la carte
* afficher les types de terrain
* afficher les unités
* gérer le redimensionnement de la carte

---

## Jalon S7 — Interaction joueur

Tâches :

* gérer les événements souris
* envoyer l’action au moteur du jeu
* mettre à jour l’affichage

---

## Jalon S8 — Version graphique jouable

Tâches :

* afficher les informations de jeu :

  * joueur actif
  * tour
  * unités
* afficher les messages d’action
* gérer les erreurs d’action
* synchroniser l’interface avec le moteur de jeu
* corriger les bugs

Résultat attendu :

jeu jouable via

make sdl

---

# Phase 3 — Extensions et finalisation

* Faire un maximum d'extension en fonction de combien de temps les premieres taches auront pris

---

## Jalon S10 — Documentation et rendu final
