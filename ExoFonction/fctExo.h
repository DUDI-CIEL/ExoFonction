// fctExo.h
// TP5 - Exercices sur les fonctions (BTS CIEL, Programmation C 1)
// Fichier d'en-tête : déclarations (prototypes) des fonctions du TP.
// Les définitions se trouvent dans fctExo.cpp, le programme de test
// interactif dans fctExoMain.cpp.

#ifndef FCTEXO_H
#define FCTEXO_H

// Affiche un message d'accueil sur la console.
// Aucun paramètre, aucune valeur retournée.
void AfficherMessageAcceuil();

// Calcule le quotient d'une division de nombres réels.
//   dividende : nombre à diviser
//   diviseur  : nombre par lequel on divise
// Retourne dividende / diviseur.
// Si le diviseur vaut 0, la division est impossible : un message
// d'erreur est affiché et la fonction retourne NaN (Not a Number).
double Diviser(double dividende, double diviseur);

// Calcule le nombre de coups maximum nécessaire pour trouver un nombre
// mystère compris entre borneMin et borneMax (bornes incluses) avec la
// méthode dichotomique : à chaque coup, on propose le milieu de
// l'intervalle restant, ce qui divise le nombre de possibilités par 2.
//   borneMin, borneMax : bornes de l'intervalle de recherche
// Retourne le nombre de coups maximum, ou 0 si l'intervalle est vide
// (borneMax < borneMin).
// Exemple : entre 1 et 100, il faut au maximum 7 coups.
int CalculerNbCoupsDichoto(int borneMin, int borneMax);

// --- Supplément (section 5 du sujet) : deux méthodes de calcul --------

// Même calcul que CalculerNbCoupsDichoto, mais en utilisant les
// logarithmes : pour n valeurs possibles, le nombre de coups maximum
// vaut partie entière de log2(n) + 1.
int CalculerNbCoupsDichotoLog(int borneMin, int borneMax);

// Même calcul que CalculerNbCoupsDichoto, mais avec une boucle
// d'itération qui simule la division par 2 de l'intervalle.
int CalculerNbCoupsDichotoBoucle(int borneMin, int borneMax);

#endif // FCTEXO_H
