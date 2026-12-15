/// @file gestionEmp.cpp
/// @brief TP Enum union struct - section 6 : Gestion des employes
/// @author Amaury Dudillieu Tison
///
/// Representation structuree d'un employe : nom, prenom, date d'embauche,
/// date de prise de fonction dans le poste. Les dates sont elles-memes
/// des structures (structure imbriquee dans la structure employe).

#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;

// Structure pour les dates (commit #7)
struct SDate {
	int jour;
	int mois;
	int annee;
};

// Structure pour les employes (commit #8)
struct SEmploye {
	char nom[30];
	char prenom[30];
	SDate dateEmbauche;
	SDate datePriseFonction;
};

// Copie d'une chaine (strcpy_s sous Visual Studio)
static void CopierChaine(char* destination, size_t taille, const char* source)
{
#ifdef _MSC_VER
	strcpy_s(destination, taille, source);
#else
	strncpy(destination, source, taille - 1);
	destination[taille - 1] = '\0';
#endif
}

// Saisie d'une date au format jour mois annee, avec controle simple
static SDate SaisirDate(const char* invite)
{
	SDate date;
	do {
		cout << invite << " (jour mois annee, ex. 15 9 2026) : ";
		cin >> date.jour >> date.mois >> date.annee;
	} while (date.jour < 1 || date.jour > 31 || date.mois < 1 || date.mois > 12);
	return date;
}

// Fonction de saisie des informations d'un employe (commit #10)
void SaisirEmploye(SEmploye& employe)
{
	char tampon[30];
	if (cin.peek() == '\n')
		cin.ignore(); // supprime le '\n' restant apres un cin
	cout << "Nom : ";
	cin.getline(tampon, sizeof(tampon));
	CopierChaine(employe.nom, sizeof(employe.nom), tampon);
	cout << "Prenom : ";
	cin.getline(tampon, sizeof(tampon));
	CopierChaine(employe.prenom, sizeof(employe.prenom), tampon);
	employe.dateEmbauche = SaisirDate("Date d'embauche");
	employe.datePriseFonction = SaisirDate("Date de prise de fonction");
}

// Affichage d'une date au format JJ/MM/AAAA
static void AfficherDate(const SDate& date)
{
	cout << setw(2) << setfill('0') << date.jour << "/"
		<< setw(2) << date.mois << "/" << date.annee << setfill(' ');
}

// Fonction d'affichage des informations d'un employe (commit #11)
void AfficherEmploye(const SEmploye& employe)
{
	cout << "Nom : " << employe.nom << endl;
	cout << "Prenom : " << employe.prenom << endl;
	cout << "Date d'embauche : ";
	AfficherDate(employe.dateEmbauche);
	cout << endl;
	cout << "Date de prise de fonction : ";
	AfficherDate(employe.datePriseFonction);
	cout << endl;
}

int main()
{
	cout << "GestionEmployes" << endl;

	// Programme de test : declarer et initialiser un employe (commit #9)
	SEmploye employe1;
	CopierChaine(employe1.nom, sizeof(employe1.nom), "Dupont");
	CopierChaine(employe1.prenom, sizeof(employe1.prenom), "Jean");
	employe1.dateEmbauche = { 1, 9, 2024 };
	employe1.datePriseFonction = { 15, 9, 2024 };

	cout << endl << "Employe initialise dans le programme :" << endl;
	AfficherEmploye(employe1);

	// Programme utilisant les fonctions de saisie et d'affichage (commit #12)
	SEmploye employe2;
	cout << endl << "Saisie d'un employe :" << endl;
	SaisirEmploye(employe2);
	cout << endl << "Employe saisi :" << endl;
	AfficherEmploye(employe2);

	cout << endl << "sizeof(SDate) = " << sizeof(SDate)
		<< " octets, sizeof(SEmploye) = " << sizeof(SEmploye) << " octets" << endl;

	return 0;
}
