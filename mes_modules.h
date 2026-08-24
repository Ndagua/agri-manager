#ifndef MES_MODULES_H
#define MES_MODULES_H
#include "struct.h"

int enregistrerLivraison(const char *loginOperateur);
void afficherLivraisons(void);

int creerReservation(int idUtilisateur, int idProduit, float quantite, const char *loginUser);
void afficherReservations(void);
void verifierDisponibiliteApresReappro(int idProduit);

#endif
