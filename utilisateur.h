#ifndef UTILISATEUR_H
#define UTILISATEUR_H
#include "struct.h"

#define MOTPASSE_DEFAUT "Agri123"

int loginValide(const char *login);
int loginExiste(const char *login);
void hasherMotPasse(const char *motPasseClair, char *motPasseHache);

int inscrireUtilisateur(void);
int connecterUtilisateur(Utilisateur *resultat);
int changerMotPasse(int id, const char *ancienMotPasse, const char *nouveauMotPasse);
int premiereConnexionRequise(Utilisateur u);

void afficherUtilisateur(Utilisateur u);
void afficherTousUtilisateurs(void);
int modifierUtilisateur(int id, Utilisateur nouvellesDonnees);

int bloquerUtilisateur(int id);
int activerUtilisateur(int id);

int trouverUtilisateurParId(int id, Utilisateur *resultat);
int trouverUtilisateurParLogin(const char *login, Utilisateur *resultat);
int utilisateurExiste(int id);

#endif
