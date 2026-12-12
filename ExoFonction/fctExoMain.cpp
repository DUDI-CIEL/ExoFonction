// fctExoMain.cpp
// TP5 - Exercices sur les fonctions (BTS CIEL, Programmation C 1)
// Programme principal : teste les fonctions de fctExo.h avec une
// interaction avec l'utilisateur (menu).

#include "fctExo.h"

#include <iostream> // std::cin, std::cout, std::endl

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
        else if (choix != 0)
        {
            std::cout << "Choix inconnu, recommencez." << std::endl;
        }
    }

    std::cout << "Au revoir !" << std::endl;
    return 0;
}
