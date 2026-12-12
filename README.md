# ExoFonction — TP5 Exercices sur les fonctions

**Auteur :** Amaury Dudillieu Tison — BTS CIEL 1ère année, Programmation C 1

## Objectifs

- Savoir créer et utiliser une fonction
- Mettre en œuvre une solution avec un fichier d'en-tête

## Structure

- `ExoFonction.sln` : solution Visual Studio
- `ExoFonction/fctExo.h` : déclarations des fonctions
- `ExoFonction/fctExo.cpp` : définitions des fonctions
- `ExoFonction/fctExoMain.cpp` : programme principal interactif (menu de test)

## Fonctions implémentées

1. `AfficherMessageAcceuil()` — affiche un message d'accueil.
2. `Diviser(dividende, diviseur)` — retourne le quotient de deux nombres
   réels (message d'erreur et retour de NaN si le diviseur vaut 0).
3. `CalculerNbCoupsDichoto(borneMin, borneMax)` — nombre de coups maximum
   pour trouver un nombre entre les deux bornes avec la méthode
   dichotomique (ex. entre 1 et 100 : 7 coups maximum).

## Supplément : comparatif de performance

Deux versions du calcul du nombre de coups : `CalculerNbCoupsDichotoLog`
(logarithmes) et `CalculerNbCoupsDichotoBoucle` (boucle d'itération).
Le menu (choix 4) vérifie qu'elles donnent le même résultat et mesure
leur temps d'exécution avec la bibliothèque `<chrono>`.

## Utilisation

Ouvrir `ExoFonction.sln` dans Visual Studio, compiler et exécuter
(F5 ou Ctrl+F5), puis choisir une option dans le menu.
