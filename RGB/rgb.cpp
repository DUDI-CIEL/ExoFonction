/// @file rgb.cpp
/// @brief TP Enum union struct - section 5 : Codage de couleur RGB
/// @author Amaury Dudillieu Tison
///
/// Une couleur est codee par 3 octets (r, g, b). L'union UColor permet
/// d'y acceder de 3 manieres : structure Srgb, tableau de 3 octets,
/// ou valeur entiere unique val = b*256^2 + g*256 + r
/// (sur machine little-endian, r est l'octet de poids faible).
/// Nombre de couleurs differentes : 256^3 = 16 777 216.

#include <iostream>
#include <iomanip>
using namespace std;

struct Srgb
{
	unsigned char r;
	unsigned char g;
	unsigned char b;
};

union UColor
{
	unsigned int val;
	Srgb components;
	unsigned char tabCol[3];
};

// Affichage de la couleur avec les 3 membres de l'union, en hexadecimal
static void AfficherCouleur(const UColor& couleur)
{
	cout << hex << uppercase << setfill('0');
	cout << "Composantes (Srgb) : r = 0x" << setw(2) << (unsigned int)couleur.components.r
		<< ", g = 0x" << setw(2) << (unsigned int)couleur.components.g
		<< ", b = 0x" << setw(2) << (unsigned int)couleur.components.b << endl;
	cout << "Tableau tabCol[3]  : [0x" << setw(2) << (unsigned int)couleur.tabCol[0]
		<< ", 0x" << setw(2) << (unsigned int)couleur.tabCol[1]
		<< ", 0x" << setw(2) << (unsigned int)couleur.tabCol[2] << "]" << endl;
	cout << "Valeur unique val  : 0x" << setw(6) << couleur.val
		<< dec << setfill(' ') << " (" << couleur.val << " en decimal)" << endl;
}

int main()
{
	cout << "RGB" << endl;
	cout << "Nombre de couleurs differentes : 256^3 = " << 256 * 256 * 256 << endl;
	cout << "sizeof(Srgb) = " << sizeof(Srgb) << " octets, sizeof(UColor) = "
		<< sizeof(UColor) << " octets" << endl;

	int choix = -1;
	while (choix != 0)
	{
		cout << endl
			<< "1. Saisir la couleur par ses 3 composantes (hexadecimal)" << endl
			<< "2. Saisir la couleur par sa valeur unique (hexadecimal)" << endl
			<< "0. Quitter" << endl
			<< "Votre choix : ";
		if (!(cin >> choix))
			break;

		UColor couleur;
		couleur.val = 0; // mise a zero : l'octet de poids fort reste a 0

		if (choix == 1)
		{
			unsigned int r, g, b;
			cout << "Entrez r, g, b en hexadecimal (ex. FF 80 00) : ";
			cin >> hex >> r >> g >> b >> dec;
			couleur.components.r = (unsigned char)(r & 0xFF);
			couleur.components.g = (unsigned char)(g & 0xFF);
			couleur.components.b = (unsigned char)(b & 0xFF);
			AfficherCouleur(couleur);
		}
		else if (choix == 2)
		{
			unsigned int val;
			cout << "Entrez la valeur unique en hexadecimal (ex. 0080FF pour r=FF, g=80, b=00) : ";
			cin >> hex >> val >> dec;
			couleur.val = val & 0xFFFFFF;
			AfficherCouleur(couleur);
		}
		else if (choix != 0)
		{
			cout << "Choix invalide." << endl;
		}
	}

	return 0;
}
