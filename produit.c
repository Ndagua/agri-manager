#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "struct.h"
#include "common.h"
#include "date.h"
#include "producer.h"
#include "categorie.h"
#include "produit.h"
#include "mes_modules.h"

int codeProduitExiste(const char *codeProduit, int idExclu)
{
    FILE *f = fopen(PRODUCTS_FILE, "rb");
    Produit p;
    int trouve = 0;

    if (f == NULL)
        return 0;

    while (fread(&p, sizeof(Produit), 1, f) == 1)
    {
        if (p.id != idExclu && strcmp(p.codeProduit, codeProduit) == 0)
        {
            trouve = 1;
            break;
        }
    }

    fclose(f);
    return trouve;
}

static void viderBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void afficherProduit(Produit p)
{
    printf("----------------------------------------------------\n");
    printf("ID               : %d\n", p.id);
    printf("Code produit     : %s\n", p.codeProduit);
    printf("Designation      : %s\n", p.designation);
    printf("ID Producteur    : %d\n", p.idProducteur);
    printf("ID Categorie     : %d\n", p.idCategorie);
    printf("Unite            : %s\n", p.unite);
    printf("Prix unitaire    : %.2f FCFA\n", p.prix);
    printf("Quantite totale  : %.2f\n", p.quantiteTotale);
    printf("Quantite dispo.  : %.2f\n", p.quantiteDisponible);
    printf("Emplacement      : %s\n", p.emplacement);
    printf("Duree conserv.   : %d jour(s)\n", p.dureeConservation);
    printf("Date recolte     : %02d/%02d/%04d\n",
           p.dateRecolte.jour, p.dateRecolte.mois, p.dateRecolte.annee);
    printf("----------------------------------------------------\n");
}

void afficherTousLesProduits(void)
{
    FILE *f = fopen(PRODUCTS_FILE, "rb");
    Produit p;
    int compteur = 0;

    if (f == NULL)
    {
        printf("Aucun produit enregistre pour le moment.\n");
        return;
    }

    printf("\n%-4s %-14s %-20s %-8s %-10s %-8s %-8s\n",
           "ID", "Code", "Designation", "Prix", "StockTot", "StockDispo", "Categ.");
    printf("--------------------------------------------------------------------------------\n");

    while (fread(&p, sizeof(Produit), 1, f) == 1)
    {
        printf("%-4d %-14s %-20s %-8.2f %-10.2f %-8.2f %-8d\n",
               p.id, p.codeProduit, p.designation, p.prix,
               p.quantiteTotale, p.quantiteDisponible, p.idCategorie);
        compteur++;
    }

    fclose(f);

    if (compteur == 0)
        printf("Aucun produit enregistre pour le moment.\n");
    else
        printf("--------------------------------------------------------------------------------\n"
               "Total : %d produit(s)\n", compteur);
}

int rechercherProduitParId(int id, Produit *resultat)
{
    FILE *f = fopen(PRODUCTS_FILE, "rb");
    Produit p;

    if (f == NULL)
        return 0;

    while (fread(&p, sizeof(Produit), 1, f) == 1)
    {
        if (p.id == id)
        {
            *resultat = p;
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

int rechercherProduitParCode(const char *codeProduit, Produit *resultat)
{
    FILE *f = fopen(PRODUCTS_FILE, "rb");
    Produit p;

    if (f == NULL)
        return 0;

    while (fread(&p, sizeof(Produit), 1, f) == 1)
    {
        if (strcmp(p.codeProduit, codeProduit) == 0)
        {
            *resultat = p;
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

int ajouterProduit(const char *loginUtilisateur)
{
    Produit p;
    char logMsg[150];

    printf("\n=== AJOUT D'UN NOUVEAU PRODUIT ===\n");

    printf("Code produit (SKU/Code-barres) : ");
    scanf(" %29[^\n]", p.codeProduit);

    if (codeProduitExiste(p.codeProduit, -1))
    {
        printf("Erreur : ce code produit existe deja.\n");
        return 0;
    }

    printf("Designation : ");
    scanf(" %59[^\n]", p.designation);

    printf("ID du producteur : ");
    scanf("%d", &p.idProducteur);
    if (!producteurExiste(p.idProducteur))
    {
        printf("Erreur : aucun producteur avec cet id. Creez d'abord le producteur (Module 2).\n");
        return 0;
    }

    printf("ID de la categorie : ");
    scanf("%d", &p.idCategorie);
    if (!categorieExiste(p.idCategorie))
    {
        printf("Erreur : aucune categorie avec cet id. Creez d'abord la categorie (Module 3).\n");
        return 0;
    }

    viderBuffer();
    printf("Unite de mesure (Kg/Tonne/Sac/Caisse) : ");
    scanf(" %19[^\n]", p.unite);

    printf("Prix unitaire (FCFA) : ");
    scanf("%f", &p.prix);

    printf("Quantite totale en stock : ");
    scanf("%f", &p.quantiteTotale);
    p.quantiteDisponible = p.quantiteTotale;

    viderBuffer();
    printf("Emplacement dans l'entrepot : ");
    scanf(" %29[^\n]", p.emplacement);

    printf("Duree de conservation (en jours) : ");
    scanf("%d", &p.dureeConservation);

    p.dateRecolte = dateDuJour();

    p.id = genererNouvelId(PRODUCTS_FILE, sizeof(Produit));

    FILE *f = fopen(PRODUCTS_FILE, "ab");
    if (f == NULL)
    {
        printf("Erreur : impossible d'ouvrir %s en ecriture.\n", PRODUCTS_FILE);
        return 0;
    }

    fwrite(&p, sizeof(Produit), 1, f);
    fclose(f);

    sprintf(logMsg, "Ajout du produit \"%s - %s\" (code %s)",
            p.designation, p.unite, p.codeProduit);
    enregistrerHistorique(loginUtilisateur, logMsg);

    printf("Produit ajoute avec succes ! (ID = %d)\n", p.id);
    return 1;
}

int modifierProduit(const char *loginUtilisateur)
{
    int id, choix;
    Produit p;
    long position;
    FILE *f;
    char logMsg[150];

    printf("\n=== MODIFICATION D'UN PRODUIT ===\n");
    printf("ID du produit a modifier : ");
    scanf("%d", &id);

    f = fopen(PRODUCTS_FILE, "rb+");
    if (f == NULL)
    {
        printf("Aucun produit enregistre.\n");
        return 0;
    }

    while (fread(&p, sizeof(Produit), 1, f) == 1)
    {
        if (p.id == id)
        {
            position = ftell(f) - (long)sizeof(Produit);

            afficherProduit(p);
            printf("\nQue voulez-vous modifier ?\n");
            printf("1. Designation\n");
            printf("2. Prix unitaire\n");
            printf("3. Emplacement\n");
            printf("4. Duree de conservation\n");
            printf("5. Quantite totale (reapprovisionnement manuel)\n");
            printf("Choix : ");
            scanf("%d", &choix);
            viderBuffer();

            switch (choix)
            {
                case 1:
                    printf("Nouvelle designation : ");
                    scanf(" %59[^\n]", p.designation);
                    break;
                case 2:
                    printf("Nouveau prix (FCFA) : ");
                    scanf("%f", &p.prix);
                    break;
                case 3:
                    printf("Nouvel emplacement : ");
                    scanf(" %29[^\n]", p.emplacement);
                    break;
                case 4:
                    printf("Nouvelle duree de conservation (jours) : ");
                    scanf("%d", &p.dureeConservation);
                    break;
                case 5:
                {
                    float ajout;
                    printf("Quantite a ajouter au stock : ");
                    scanf("%f", &ajout);
                    p.quantiteTotale     += ajout;
                    p.quantiteDisponible += ajout;
                    break;
                }
                default:
                    printf("Choix invalide, aucune modification.\n");
                    fclose(f);
                    return 0;
            }

            fseek(f, position, SEEK_SET);
            fwrite(&p, sizeof(Produit), 1, f);
            fclose(f);

            sprintf(logMsg, "Modification du produit \"%s\" (id %d)", p.designation, p.id);
            enregistrerHistorique(loginUtilisateur, logMsg);

            printf("Produit modifie avec succes.\n");
            return 1;
        }
    }

    fclose(f);
    printf("Aucun produit trouve avec cet id.\n");
    return 0;
}

int supprimerProduit(const char *loginUtilisateur)
{
    int id;
    Produit p;
    int trouve = 0;
    char logMsg[150];

    FILE *f = fopen(PRODUCTS_FILE, "rb");
    FILE *tmp = fopen("DATABASE/PRODUCTS.tmp", "wb");

    if (f == NULL || tmp == NULL)
    {
        printf("Aucun produit enregistre.\n");
        if (f) fclose(f);
        if (tmp) fclose(tmp);
        return 0;
    }

    printf("\n=== SUPPRESSION D'UN PRODUIT ===\n");
    printf("ID du produit a supprimer : ");
    scanf("%d", &id);

    while (fread(&p, sizeof(Produit), 1, f) == 1)
    {
        if (p.id == id)
        {
            trouve = 1;
            sprintf(logMsg, "Suppression du produit \"%s\" (id %d)", p.designation, p.id);
            continue;
        }
        fwrite(&p, sizeof(Produit), 1, tmp);
    }

    fclose(f);
    fclose(tmp);

    if (trouve)
    {
        remove(PRODUCTS_FILE);
        rename("DATABASE/PRODUCTS.tmp", PRODUCTS_FILE);
        enregistrerHistorique(loginUtilisateur, logMsg);
        printf("Produit supprime avec succes.\n");
        return 1;
    }
    else
    {
        remove("DATABASE/PRODUCTS.tmp");
        printf("Aucun produit trouve avec cet id.\n");
        return 0;
    }
}

int majStockProduit(int idProduit, float variationQuantite)
{
    FILE *f = fopen(PRODUCTS_FILE, "rb+");
    Produit p;
    long position;

    if (f == NULL)
        return 0;

    while (fread(&p, sizeof(Produit), 1, f) == 1)
    {
        if (p.id == idProduit)
        {
            position = ftell(f) - (long)sizeof(Produit);

            if (variationQuantite < 0 && p.quantiteDisponible + variationQuantite < 0)
            {
                fclose(f);
                return 0;
            }

            p.quantiteDisponible += variationQuantite;
            if (variationQuantite > 0)
                p.quantiteTotale += variationQuantite;

            fseek(f, position, SEEK_SET);
            fwrite(&p, sizeof(Produit), 1, f);
            fclose(f);


            if (variationQuantite > 0)
            {
                verifierDisponibiliteApresReappro(idProduit);
            }

            return 1;
        }
    }

    fclose(f);
    return 0;
}

void menuGestionProduits(const char *loginUtilisateur)
{
    int choix;

    do
    {
        printf("\n========== GESTION DES PRODUITS ==========\n");
        printf("1. Ajouter un produit\n");
        printf("2. Afficher tous les produits\n");
        printf("3. Rechercher un produit par ID\n");
        printf("4. Rechercher un produit par code\n");
        printf("5. Modifier un produit\n");
        printf("6. Supprimer un produit\n");
        printf("0. Retour au menu principal\n");
        printf("Choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                ajouterProduit(loginUtilisateur);
                break;

            case 2:
                afficherTousLesProduits();
                break;

            case 3:
            {
                int id;
                Produit p;
                printf("ID du produit : ");
                scanf("%d", &id);
                if (rechercherProduitParId(id, &p))
                    afficherProduit(p);
                else
                    printf("Aucun produit trouve avec cet id.\n");
                break;
            }

            case 4:
            {
                char code[30];
                Produit p;
                printf("Code du produit : ");
                scanf(" %29[^\n]", code);
                if (rechercherProduitParCode(code, &p))
                    afficherProduit(p);
                else
                    printf("Aucun produit trouve avec ce code.\n");
                break;
            }

            case 5:
                modifierProduit(loginUtilisateur);
                break;

            case 6:
                supprimerProduit(loginUtilisateur);
                break;

            case 0:
                printf("Retour au menu principal...\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);
}
