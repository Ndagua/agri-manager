#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "pertes.h"
#include "common.h"
#include "struct.h"


int enregistrerPerte(int idUtilisateur, int idCommande, int joursRetard,
                      float quantiteAvariee, float montantEvalue) {
    FILE *f = fopen(LOSSES_FILE, "ab");
    if (f == NULL) {
        return -1;
    }

    Perte p;
    p.id = genererNouvelId(LOSSES_FILE, sizeof(Perte));
    p.idUtilisateur = idUtilisateur;
    p.idCommande = idCommande;
    p.nombreJoursRetard = joursRetard;
    p.quantiteAvariee = quantiteAvariee;
    p.montantEvalue = montantEvalue;

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    sprintf(p.dateEnregistrement, "%02d/%02d/%04d",
            tm_info->tm_mday, tm_info->tm_mon + 1, tm_info->tm_year + 1900);

    fwrite(&p, sizeof(Perte), 1, f);
    fclose(f);
    return 0;
}

void afficherPertes(void) {
    FILE *f = fopen(LOSSES_FILE, "rb");
    if (f == NULL) {
        printf("Aucune perte/penalite enregistree.\n");
        return;
    }

    Perte p;
    printf("%-4s %-8s %-10s %-10s %-10s %-10s %-12s\n",
           "ID", "IdUser", "IdCmd", "JoursRet", "QteAvar", "Montant", "Date");

    while (fread(&p, sizeof(Perte), 1, f) == 1) {
        printf("%-4d %-8d %-10d %-10d %-10.2f %-10.2f %-12s\n",
               p.id, p.idUtilisateur, p.idCommande, p.nombreJoursRetard,
               p.quantiteAvariee, p.montantEvalue, p.dateEnregistrement);
    }
    fclose(f);
}

void afficherPertesUtilisateur(int idUtilisateur) {
    FILE *f = fopen(LOSSES_FILE, "rb");
    if (f == NULL) {
        printf("Aucune perte/penalite enregistree.\n");
        return;
    }

    Perte p;
    int trouve = 0;
    while (fread(&p, sizeof(Perte), 1, f) == 1) {
        if (p.idUtilisateur == idUtilisateur) {
            printf("Perte #%d | Commande %d | Retard %d j | Avarie %.2f | Montant %.2f FCFA | %s\n",
                   p.id, p.idCommande, p.nombreJoursRetard,
                   p.quantiteAvariee, p.montantEvalue, p.dateEnregistrement);
            trouve = 1;
        }
    }
    fclose(f);

    if (!trouve) {
        printf("Aucune perte trouvee pour cet utilisateur.\n");
    }
}

float totalPenalitesUtilisateur(int idUtilisateur) {
    FILE *f = fopen(LOSSES_FILE, "rb");
    if (f == NULL) {
        return 0.0f;
    }

    Perte p;
    float total = 0.0f;
    while (fread(&p, sizeof(Perte), 1, f) == 1) {
        if (p.idUtilisateur == idUtilisateur) {
            total += p.montantEvalue;
        }
    }
    fclose(f);
    return total;
}

int calculerPenaliteRetard(int idUtilisateur, int idCommande,
                            int joursRetard, float montantParJour) {
    if (joursRetard <= 0) {
        return -1;
    }

    float montant = joursRetard * montantParJour;
    return enregistrerPerte(idUtilisateur, idCommande, joursRetard, 0.0f, montant);
}
