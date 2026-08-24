#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "commande.h"
#include "common.h"
#include "struct.h"

void genererNumeroCommande(char numero[TAILLE_NUMERO]) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);

    sprintf(numero, "CMD_%04d%02d%02d%02d%02d%02d",
            tm_info->tm_year + 1900,
            tm_info->tm_mon + 1,
            tm_info->tm_mday,
            tm_info->tm_hour,
            tm_info->tm_min,
            tm_info->tm_sec);
}



int nombreCommandesActives(int idUtilisateur) {
    FILE *f = fopen(ORDERS_FILE, "rb");
    if (f == NULL) {
        return 0;
    }

    Commande c;
    int compteur = 0;
    while (fread(&c, sizeof(Commande), 1, f) == 1) {
        if (c.idUtilisateur == idUtilisateur &&
            (strcmp(c.etat, "EN_COURS") == 0 || strcmp(c.etat, "EN_RETARD") == 0)) {
            compteur++;
        }
    }
    fclose(f);
    return compteur;
}

int ajouterCommande(int idUtilisateur, int idProduit, int quantite,
                     float montantTotal, const char *datePrevueLivraison) {

    if (nombreCommandesActives(idUtilisateur) >= MAX_COMMANDES_ACTIVES) {
        return -1;
    }

    FILE *f = fopen(ORDERS_FILE, "ab");
    if (f == NULL) {
        return -2;
    }

    Commande c;
    c.id = genererNouvelId(ORDERS_FILE, sizeof(Commande));
    genererNumeroCommande(c.numeroCommande);
    c.idUtilisateur = idUtilisateur;
    c.idProduit = idProduit;
    c.quantiteCommandee = quantite;
    c.montantTotal = montantTotal;

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    sprintf(c.dateCommande, "%02d/%02d/%04d",
            tm_info->tm_mday, tm_info->tm_mon + 1, tm_info->tm_year + 1900);

    strncpy(c.datePrevueLivraison, datePrevueLivraison, TAILLE_DATE - 1);
    c.datePrevueLivraison[TAILLE_DATE - 1] = '\0';

    strcpy(c.etat, "EN_COURS");

    fwrite(&c, sizeof(Commande), 1, f);
    fclose(f);
    return 0;
}

void afficherCommandes(void) {
    FILE *f = fopen(ORDERS_FILE, "rb");
    if (f == NULL) {
        printf("Aucune commande enregistree.\n");
        return;
    }

    Commande c;
    printf("%-4s %-20s %-8s %-8s %-6s %-10s %-12s %-12s %-10s\n",
           "ID", "Numero", "IdUser", "IdProd", "Qte", "Montant",
           "DateCmd", "DateLivr", "Etat");

    while (fread(&c, sizeof(Commande), 1, f) == 1) {
        printf("%-4d %-20s %-8d %-8d %-6d %-10.2f %-12s %-12s %-10s\n",
               c.id, c.numeroCommande, c.idUtilisateur, c.idProduit,
               c.quantiteCommandee, c.montantTotal, c.dateCommande,
               c.datePrevueLivraison, c.etat);
    }
    fclose(f);
}

void afficherCommandesUtilisateur(int idUtilisateur) {
    FILE *f = fopen(ORDERS_FILE, "rb");
    if (f == NULL) {
        printf("Aucune commande enregistree.\n");
        return;
    }

    Commande c;
    int trouve = 0;
    while (fread(&c, sizeof(Commande), 1, f) == 1) {
        if (c.idUtilisateur == idUtilisateur) {
            printf("Commande #%d | %s | Produit %d | Qte %d | %.2f FCFA | Etat: %s\n",
                   c.id, c.numeroCommande, c.idProduit, c.quantiteCommandee,
                   c.montantTotal, c.etat);
            trouve = 1;
        }
    }
    fclose(f);

    if (!trouve) {
        printf("Aucune commande trouvee pour cet utilisateur.\n");
    }
}

int modifierEtatCommande(int idCommande, const char *nouvelEtat) {
    FILE *f = fopen(ORDERS_FILE, "rb+");
    if (f == NULL) {
        return -1;
    }

    Commande c;
    long position;
    int modifie = 0;

    while (fread(&c, sizeof(Commande), 1, f) == 1) {
        if (c.id == idCommande) {
            strncpy(c.etat, nouvelEtat, TAILLE_ETAT - 1);
            c.etat[TAILLE_ETAT - 1] = '\0';

            position = ftell(f) - sizeof(Commande);
            fseek(f, position, SEEK_SET);
            fwrite(&c, sizeof(Commande), 1, f);
            modifie = 1;
            break;
        }
    }
    fclose(f);
    return modifie ? 0 : -1;
}

int rechercherCommandeParId(int idCommande, Commande *c) {
    FILE *f = fopen(ORDERS_FILE, "rb");
    if (f == NULL) {
        return 0;
    }

    while (fread(c, sizeof(Commande), 1, f) == 1) {
        if (c->id == idCommande) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}


static int comparerDates(const char *date1, const char *date2) {
    int j1, m1, a1, j2, m2, a2;
    sscanf(date1, "%d/%d/%d", &j1, &m1, &a1);
    sscanf(date2, "%d/%d/%d", &j2, &m2, &a2);

    if (a1 != a2) return a1 - a2;
    if (m1 != m2) return m1 - m2;
    return j1 - j2;
}

void verifierRetardsLivraison(void) {
    FILE *f = fopen(ORDERS_FILE, "rb+");
    if (f == NULL) {
        return;
    }

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char dateAujourdhui[TAILLE_DATE];
    sprintf(dateAujourdhui, "%02d/%02d/%04d",
            tm_info->tm_mday, tm_info->tm_mon + 1, tm_info->tm_year + 1900);

    Commande c;
    long position;

    while (fread(&c, sizeof(Commande), 1, f) == 1) {
        if (strcmp(c.etat, "EN_COURS") == 0 &&
            comparerDates(dateAujourdhui, c.datePrevueLivraison) > 0) {

            strcpy(c.etat, "EN_RETARD");
            position = ftell(f) - sizeof(Commande);
            fseek(f, position, SEEK_SET);
            fwrite(&c, sizeof(Commande), 1, f);
            fseek(f, 0, SEEK_CUR);
        }
    }
    fclose(f);
}
