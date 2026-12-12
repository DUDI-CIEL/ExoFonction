// fctExoMain.cpp
// TP5 - Exercices sur les fonctions (BTS CIEL, Programmation C 1)
// Programme principal : teste les fonctions de fctExo.h avec une
// interaction avec l'utilisateur (menu).

#include "fctExo.h"

#include <chrono>   // mesure du temps d'exécution (supplément)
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

// Supplément (section 5) : vérifie que les deux méthodes donnent le
// même résultat, puis mesure leur temps d'exécution avec <chrono>.
static void ComparatifPerformance()
{
    std::cout << std::endl
              << "--- Supplement : comparatif logarithme / boucle ---" << std::endl;

    // 1) Vérification : les deux fonctions doivent donner le même
    //    résultat pour différentes tailles d'intervalle.
    const int bornesMax[] = {1, 2, 3, 7, 8, 10, 100, 1000, 1000000};
    bool identiques = true;
    for (int borneMax : bornesMax)
    {
        int parLog = CalculerNbCoupsDichotoLog(1, borneMax);
        int parBoucle = CalculerNbCoupsDichotoBoucle(1, borneMax);
        std::cout << "Intervalle [1 ; " << borneMax << "] : logarithme = " << parLog
                  << " coup(s), boucle = " << parBoucle << " coup(s)" << std::endl;
        if (parLog != parBoucle)
        {
            identiques = false;
        }
    }
    std::cout << (identiques
                      ? "Verification : les deux methodes donnent le meme resultat."
                      : "Verification : ATTENTION, resultats differents !")
              << std::endl;

    // 2) Mesure du temps d'exécution : on appelle chaque fonction un
    //    grand nombre de fois (ici 10 millions) pour obtenir une durée
    //    mesurable. La somme des résultats est affichée pour empêcher
    //    le compilateur de supprimer les appels (optimisation).
    const int NB_APPELS = 10000000;
    long long somme = 0;

    auto startLog = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < NB_APPELS; i++)
    {
        somme += CalculerNbCoupsDichotoLog(1, 1000000);
    }
    auto stopLog = std::chrono::high_resolution_clock::now();
    auto dureeLog = std::chrono::duration_cast<std::chrono::microseconds>(stopLog - startLog);

    auto startBoucle = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < NB_APPELS; i++)
    {
        somme += CalculerNbCoupsDichotoBoucle(1, 1000000);
    }
    auto stopBoucle = std::chrono::high_resolution_clock::now();
    auto dureeBoucle = std::chrono::duration_cast<std::chrono::microseconds>(stopBoucle - startBoucle);

    std::cout << "Temps execution methode logarithme (" << NB_APPELS
              << " appels) : " << dureeLog.count() << " microseconds" << std::endl;
    std::cout << "Temps execution methode boucle     (" << NB_APPELS
              << " appels) : " << dureeBoucle.count() << " microseconds" << std::endl;
    std::cout << "(somme de controle : " << somme << ")" << std::endl;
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
                  << "  4 - Supplement : comparatif logarithme / boucle" << std::endl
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
        else if (choix == 4)
        {
            ComparatifPerformance();
        }
        else if (choix != 0)
        {
            std::cout << "Choix inconnu, recommencez." << std::endl;
        }
    }

    std::cout << "Au revoir !" << std::endl;
    return 0;
}
