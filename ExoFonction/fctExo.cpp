// fctExo.cpp
// TP5 - Exercices sur les fonctions (BTS CIEL, Programmation C 1)
// Définitions des fonctions déclarées dans fctExo.h.

#include "fctExo.h"

#include <iostream> // std::cout, std::cerr, std::endl
#include <limits>   // std::numeric_limits (pour NaN)

// ---------------------------------------------------------------------
// AfficherMessageAcceuil : affiche un message d'accueil.
// ---------------------------------------------------------------------
void AfficherMessageAcceuil()
{
    std::cout << "==========================================" << std::endl;
    std::cout << "  Bienvenue dans le programme ExoFonction" << std::endl;
    std::cout << "  TP5 - Exercices sur les fonctions" << std::endl;
    std::cout << "  BTS CIEL - Programmation C 1" << std::endl;
    std::cout << "==========================================" << std::endl;
}

// ---------------------------------------------------------------------
// Diviser : retourne le quotient dividende / diviseur (nombres réels).
// Division par zéro : message d'erreur + retour de NaN.
// ---------------------------------------------------------------------
double Diviser(double dividende, double diviseur)
{
    if (diviseur == 0.0)
    {
        std::cerr << "Erreur : division par zero impossible !" << std::endl;
        return std::numeric_limits<double>::quiet_NaN();
    }
    return dividende / diviseur;
}
