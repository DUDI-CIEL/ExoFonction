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

#endif // FCTEXO_H
