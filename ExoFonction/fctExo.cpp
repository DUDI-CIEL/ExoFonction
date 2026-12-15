// fctExo.cpp
// TP5 - Exercices sur les fonctions (BTS CIEL, Programmation C 1)
// Définitions des fonctions déclarées dans fctExo.h.

#include "fctExo.h"

#include <cmath>    // std::log2, std::floor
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

// ---------------------------------------------------------------------
// CalculerNbCoupsDichoto : nombre de coups maximum en dichotomie.
// Implémentation par boucle d'itération (voir aussi la version
// logarithme dans le supplément).
//
// Principe : avec n valeurs possibles, chaque coup élimine la moitié
// des possibilités. On compte combien de fois on peut diviser n par 2
// (division entière) avant d'arriver à 1, puis on ajoute 1 pour le
// dernier coup qui trouve la valeur.
//   n = 100 -> 100, 50, 25, 12, 6, 3, 1 : 6 divisions + 1 = 7 coups.
// ---------------------------------------------------------------------
int CalculerNbCoupsDichoto(int borneMin, int borneMax)
{
    return CalculerNbCoupsDichotoBoucle(borneMin, borneMax);
}

// ---------------------------------------------------------------------
// Supplément : version avec une boucle d'itération.
// ---------------------------------------------------------------------
int CalculerNbCoupsDichotoBoucle(int borneMin, int borneMax)
{
    if (borneMax < borneMin)
    {
        return 0; // intervalle vide : aucun coup
    }

    // Nombre de valeurs possibles dans l'intervalle (bornes incluses).
    // long long pour éviter tout dépassement si les bornes sont grandes.
    long long nbValeurs = static_cast<long long>(borneMax) - borneMin + 1;

    int nbCoups = 1; // le coup qui trouve la dernière valeur restante
    while (nbValeurs > 1)
    {
        nbValeurs /= 2; // un coup de dichotomie divise par 2
        nbCoups++;
    }
    return nbCoups;
}

// ---------------------------------------------------------------------
// Supplément : version avec les logarithmes.
// Pour n valeurs possibles, coups max = partie entière de log2(n) + 1.
//   n = 100 -> log2(100) = 6,64 -> 6 + 1 = 7 coups.
// ---------------------------------------------------------------------
int CalculerNbCoupsDichotoLog(int borneMin, int borneMax)
{
    if (borneMax < borneMin)
    {
        return 0; // intervalle vide : aucun coup
    }

    long long nbValeurs = static_cast<long long>(borneMax) - borneMin + 1;
    return static_cast<int>(std::floor(std::log2(static_cast<double>(nbValeurs)))) + 1;
}
