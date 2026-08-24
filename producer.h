#ifndef PRODUCER_H
#define PRODUCER_H
#include "struct.h"

int ajouterProducteur(Producteur p);
void afficherProducteur(Producteur p);
void afficherToutProducteurs(void);
int modifierProducteur(int id, Producteur nouvellesDonnees);
int supprimerProducteur(int id);
int trouverProducteurParId(int id, Producteur *resultat);
int producteurExiste(int id);

#endif


