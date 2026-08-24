#ifndef COMMANDES_H
#define COMMANDES_H

#include "struct.h"



void genererNumeroCommande(char numero[TAILLE_NUMERO]);
int nombreCommandesActives(int idUtilisateur);
int ajouterCommande(int idUtilisateur, int idProduit, int quantite,
                     float montantTotal, const char *datePrevueLivraison);
void afficherCommandes(void);
void afficherCommandesUtilisateur(int idUtilisateur);
int modifierEtatCommande(int idCommande, const char *nouvelEtat);
void verifierRetardsLivraison(void);
int rechercherCommandeParId(int idCommande, Commande *c);

#endif
