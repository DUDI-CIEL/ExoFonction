/// @file Transgerbeur.cpp
/// @brief TP Enum union struct - section 4 : Transgerbeur
/// @author Amaury Dudillieu Tison
///
/// Representation structuree d'un transgerbeur (magasin automatise) :
/// 9 casiers, chacun repere par (x, y), contenant soit une palette,
/// soit un rouleau, jamais les deux -> union pour le contenu,
/// enumeration pour l'etat, structures pour palette / rouleau / casier.

#include <iostream>
#include <cstring>
using namespace std;

// Etat du contenu d'un casier
enum EEtat { vide, palette, rouleau };

// Une palette : un poids (entier) et une reference (19 caracteres max + '\0')
struct SPalette {
	int poid;
	char ref[20];
};

// Un rouleau : une longueur (reel) et un numero de serie (entier)
struct SRouleau {
	float longueur;
	int num;
};

// Contenu d'un casier : une palette OU un rouleau (jamais les deux)
// -> union : les deux membres partagent la meme zone memoire
union UContenu {
	SPalette palette;
	SRouleau rouleau;
};

// Meme contenu en structure, uniquement pour comparer les tailles (sizeof)
struct SContenuStruct {
	SPalette palette;
	SRouleau rouleau;
};

// Un casier : coordonnees, etat et contenu
struct SCasier {
	int px;
	int py;
	EEtat etat;
	UContenu cont_casier;
};

// Copie d'une chaine dans ref (strcpy_s sous Visual Studio, comme demande)
static void CopierRef(char* destination, const char* source)
{
#ifdef _MSC_VER
	strcpy_s(destination, 20, source);
#else
	strncpy(destination, source, 19);
	destination[19] = '\0';
#endif
}

static const char* NomEtat(EEtat etat)
{
	switch (etat)
	{
	case vide:    return "vide";
	case palette: return "palette";
	case rouleau: return "rouleau";
	}
	return "?";
}

static void AfficherCasier(const char* nom, const SCasier& casier)
{
	cout << nom << " : coordonnees (" << casier.px << ", " << casier.py
		<< "), etat = " << NomEtat(casier.etat);
	if (casier.etat == palette)
		cout << ", palette : poid = " << casier.cont_casier.palette.poid
			<< ", ref = " << casier.cont_casier.palette.ref;
	else if (casier.etat == rouleau)
		cout << ", rouleau : longueur = " << casier.cont_casier.rouleau.longueur
			<< ", num = " << casier.cont_casier.rouleau.num;
	cout << endl;
}

int main()
{
	cout << "Programme Transgerbeur" << endl;

	// Declarer et initialiser un rouleau ro1
	SRouleau ro1 = { 10.5f, 1001 };
	cout << "ro1 : longueur = " << ro1.longueur << ", num = " << ro1.num << endl;

	// Declarer une palette pa1 et donner des valeurs aux membres
	SPalette pa1;
	pa1.poid = 500;
	CopierRef(pa1.ref, "REF_PAL_01");
	cout << "pa1 : poid = " << pa1.poid << ", ref = " << pa1.ref << endl;

	// Declarer et initialiser un etat etatC1 a la valeur vide
	EEtat etatC1 = vide;
	cout << "etatC1 = " << NomEtat(etatC1) << endl;

	// Declarer et initialiser un contenu cont avec pa1, puis lui affecter ro1
	UContenu cont;
	cont.palette = pa1;
	cout << "cont (palette) : poid = " << cont.palette.poid
		<< ", ref = " << cont.palette.ref << endl;
	cont.rouleau = ro1; // ecrase la palette : meme zone memoire (union)
	cout << "cont (rouleau) : longueur = " << cont.rouleau.longueur
		<< ", num = " << cont.rouleau.num << endl;

	// Declarer un casier c1 : contenu pa1, etat palette, coordonnees 2, 3
	SCasier c1;
	c1.px = 2;
	c1.py = 3;
	c1.etat = palette;
	c1.cont_casier.palette = pa1;
	AfficherCasier("c1", c1);

	// Declarer et initialiser un casier c2 avec une palette
	SPalette pa2;
	pa2.poid = 250;
	CopierRef(pa2.ref, "REF_PAL_02");
	SCasier c2 = { 4, 5, palette, { pa2 } };
	AfficherCasier("c2", c2);

	// Tableau des 9 casiers du transgerbeur : c1 a l'indice 0, c2 a l'indice 2
	SCasier tabcasier[9] = {};
	tabcasier[0] = c1;
	tabcasier[2] = c2;
	AfficherCasier("tabcasier[0]", tabcasier[0]);
	AfficherCasier("tabcasier[1]", tabcasier[1]); // vide (initialise a zero)
	AfficherCasier("tabcasier[2]", tabcasier[2]);

	// Tailles des types et des variables (sizeof)
	cout << endl << "Tailles (sizeof, en octets) :" << endl;
	cout << "EEtat (enum)       : " << sizeof(EEtat) << " (etatC1 : " << sizeof(etatC1) << ")" << endl;
	cout << "SPalette (struct)  : " << sizeof(SPalette) << " (pa1 : " << sizeof(pa1) << ")" << endl;
	cout << "SRouleau (struct)  : " << sizeof(SRouleau) << " (ro1 : " << sizeof(ro1) << ")" << endl;
	cout << "UContenu (union)   : " << sizeof(UContenu) << " (cont : " << sizeof(cont) << ")" << endl;
	cout << "SContenuStruct     : " << sizeof(SContenuStruct) << " (meme contenu en structure)" << endl;
	cout << "SCasier (struct)   : " << sizeof(SCasier) << " (c1 : " << sizeof(c1) << ")" << endl;
	cout << "tabcasier[9]       : " << sizeof(tabcasier) << endl;
	cout << "Optimisation union : le contenu occupe " << sizeof(UContenu)
		<< " octets (taille du plus grand membre, SPalette) au lieu de "
		<< sizeof(SContenuStruct) << " octets en structure (somme des membres),"
		<< " soit " << sizeof(SContenuStruct) - sizeof(UContenu)
		<< " octets economises par casier, " 
		<< 9 * (sizeof(SContenuStruct) - sizeof(UContenu))
		<< " octets pour les 9 casiers." << endl;

	return 0;
}
