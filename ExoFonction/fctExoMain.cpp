// fctExoMain.cpp
// TP5 - Exercices sur les fonctions (BTS CIEL, Programmation C 1)
// Programme principal : teste les fonctions de fctExo.h avec une
// interaction avec l'utilisateur (menu).

#include "fctExo.h"

#include <cmath>    // std::isnan
#include <iostream> // std::cin, std::cout, std::endl

// Lit un nombre réel saisi par l'utilisateur.
// Retourne false si la saisie est invalide ou si l'entrée est fermée
// (fin de fichier), true sinon.
static bool LireReel(const char* invite, double& valeur)
{
    std::cout << invite;
    if (!(std::cin >> valeur))
    {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

// Lit un nombre entier saisi par l'utilisateur (même principe).
static bool LireEntier(const char* invite, int& valeur)
{
    std::cout << invite;
    if (!(std::cin >> valeur))
    {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

int main()
{
    AfficherMessageAcceuil();

    int choix = -1;
    while (choix != 0)
    {
        std::cout << std::endl
                  << "Menu :" << std::endl
                  << "  1 - Afficher le message d'accueil" << std::endl
                  << "  2 - Diviser deux nombres reels" << std::endl
                  << "  3 - Nombre de coups maximum (dichotomie)" << std::endl
                  << "  0 - Quitter" << std::endl;

        if (!LireEntier("Votre choix : ", choix))
        {
            std::cout << "Saisie invalide ou fin d'entree, arret du programme." << std::endl;
            break;
        }

        if (choix == 1)
        {
            AfficherMessageAcceuil();
        }
        else if (choix == 2)
        {
            double dividende = 0.0;
            double diviseur = 0.0;
            if (LireReel("Dividende : ", dividende) && LireReel("Diviseur  : ", diviseur))
            {
                double quotient = Diviser(dividende, diviseur);
                if (!std::isnan(quotient))
                {
                    std::cout << dividende << " / " << diviseur << " = " << quotient << std::endl;
                }
            }
            else
            {
                std::cout << "Saisie invalide." << std::endl;
            }
        }
        else if (choix == 3)
        {
            int borneMin = 0;
            int borneMax = 0;
            if (LireEntier("Borne minimale : ", borneMin) &&
                LireEntier("Borne maximale : ", borneMax))
            {
                int nbCoups = CalculerNbCoupsDichoto(borneMin, borneMax);
                std::cout << "Entre " << borneMin << " et " << borneMax
                          << ", il faut au maximum " << nbCoups
                          << " coup(s) en dichotomie." << std::endl;
            }
            else
            {
                std::cout << "Saisie invalide." << std::endl;
            }
        }
        else if (choix != 0)
        {
            std::cout << "Choix inconnu, recommencez." << std::endl;
        }
    }

    std::cout << "Au revoir !" << std::endl;
    return 0;
}
