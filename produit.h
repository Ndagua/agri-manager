#ifndef PRODUIT_H
#define PRODUIT_H

#include "struct.h"
#include "common.h"
#include "date.h"
#include "producer.h"
#include "categorie.h"

int codeProduitExiste(const char *codeProduit, int idExclu);

int ajouterProduit(const char *loginUtilisateur);

void afficherTousLesProduits(void);

void afficherProduit(Produit p);

int rechercherProduitParId(int id, Produit *resultat);

int rechercherProduitParCode(const char *codeProduit, Produit *resultat);

int modifierProduit(const char *loginUtilisateur);

int supprimerProduit(const char *loginUtilisateur);

int majStockProduit(int idProduit, float variationQuantite);

void menuGestionProduits(const char *loginUtilisateur);

#endif
