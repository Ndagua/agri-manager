#ifndef PERTES_H
#define PERTES_H


#include "struct.h"

int enregistrerPerte(int idUtilisateur, int idCommande, int joursRetard,
                      float quantiteAvariee, float montantEvalue);


void afficherPertes(void);


void afficherPertesUtilisateur(int idUtilisateur);


float totalPenalitesUtilisateur(int idUtilisateur);

int calculerPenaliteRetard(int idUtilisateur, int idCommande,
                            int joursRetard, float montantParJour);

#endif
