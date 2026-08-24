#ifndef CATEGORIE_H
#define CATEGORIE_H
#include"struct.h"

int ajouterCategorie(Categorie c);
void afficherCategorie(Categorie c);
void afficherToutesCategories(void);
int modifierCategorie(int id, Categorie nouvellesDonnees);
int supprimerCategorie(int id);
int trouverCategorieParId(int id, Categorie *resultat);
int categorieExiste(int id);


#endif
