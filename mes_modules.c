#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mes_modules.h"
#include "struct.h"
#include "common.h"
#include "date.h"
#include "commande.h"
#include "produit.h"
#include "pertes.h"

static void genererRecuLivraison(Livraison liv, Commande cmd, const char *loginOperateur)
{
    char filepath[150];
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char horodatage[20];
    strftime(horodatage, sizeof(horodatage), "%Y%m%d%H%M%S", t);

    snprintf(filepath, sizeof(filepath), "REPORTS/DELIVERIES/DELIVERY_%s_%s.txt",
             horodatage, loginOperateur);

    FILE *f = fopen(filepath, "w");
    if (f == NULL)
    {
        return;
    }

    fprintf(f, "===========================================\n");
    fprintf(f, "          RECU DE LIVRAISON\n");
    fprintf(f, "===========================================\n");
    fprintf(f, "ID Livraison       : %d\n", liv.id);
    fprintf(f, "Commande N.        : %s\n", cmd.numeroCommande);
    fprintf(f, "ID Utilisateur     : %d\n", cmd.idUtilisateur);
    fprintf(f, "Date de livraison  : %02d/%02d/%d\n",
            liv.dateLivraison.jour, liv.dateLivraison.mois, liv.dateLivraison.annee);
    fprintf(f, "Jours de retard    : %d jour(s)\n", liv.joursRetard);
    fprintf(f, "Penalite appliquee : %.2f FCFA\n", liv.penalite);
    fprintf(f, "===========================================\n");

    fclose(f);
}


int enregistrerLivraison(const char *loginOperateur)
{
    int idCommande;
    printf("\n=== ENREGISTRER UNE LIVRAISON ===\n");
    printf("ID de la commande : ");
    scanf("%d", &idCommande);

    Commande co;
    if (!rechercherCommandeParId(idCommande, &co))
    {
        printf("Erreur : commande introuvable.\n");
        return 0;
    }

    Date datePrevue;
    if (!parseDate(co.datePrevueLivraison, &datePrevue))
    {
        printf("Erreur : date prevue de la commande invalide.\n");
        return 0;
    }

    Date dateReel = dateDuJour();

    int joursRetard = differenceJours(dateReel, datePrevue);
    if (joursRetard < 0)
    {
        joursRetard = 0;
    }

    Livraison l;
    l.id = genererNouvelId(DELIVERIES_FILE, sizeof(Livraison));
    l.idCommande = idCommande;
    l.dateLivraison = dateReel;
    l.joursRetard = joursRetard;
    l.penalite = joursRetard * PENALITE_PAR_JOUR_RETARD;

    FILE *fLiv = fopen(DELIVERIES_FILE, "ab");
    if (fLiv == NULL)
    {
        printf("Erreur : impossible d'ouvrir %s en ecriture.\n", DELIVERIES_FILE);
        return 0;
    }
    size_t elementEcrit = fwrite(&l, sizeof(Livraison), 1, fLiv);
    fclose(fLiv);
    if (elementEcrit != 1)
    {
        printf("Erreur d'ecriture de la livraison.\n");
        return 0;
    }


    majStockProduit(co.idProduit, -(float)co.quantiteCommandee);


    modifierEtatCommande(idCommande, (joursRetard > 0) ? "EN_RETARD" : "LIVRE");

    if (joursRetard > 0)
    {
        enregistrerPerte(co.idUtilisateur, idCommande, joursRetard, 0.0f, l.penalite);
    }

    genererRecuLivraison(l, co, loginOperateur);

    char logMsg[150];
    snprintf(logMsg, sizeof(logMsg), "Livraison enregistree pour la commande %s", co.numeroCommande);
    enregistrerHistorique(loginOperateur, logMsg);

    printf("Livraison confirmee ! Penalite : %.2f FCFA\n", l.penalite);
    return 1;
}

void afficherLivraisons(void)
{
    FILE *fLiv = fopen(DELIVERIES_FILE, "rb");
    if (fLiv == NULL)
    {
        printf("\nAucune livraison enregistree pour le moment.\n");
        return;
    }

    Livraison l;
    printf("\n=== LISTE DES LIVRAISONS ===\n");
    while (fread(&l, sizeof(Livraison), 1, fLiv) == 1)
    {
        printf("ID: %d | Commande: %d | Date: %02d/%02d/%d | Retard: %d j | Penalite: %.2f FCFA\n",
               l.id, l.idCommande,
               l.dateLivraison.jour, l.dateLivraison.mois, l.dateLivraison.annee,
               l.joursRetard, l.penalite);
    }
    fclose(fLiv);
}


int creerReservation(int idUtilisateur, int idProduit, float quantite, const char *loginUser)
{
    Produit prod;
    if (!rechercherProduitParId(idProduit, &prod))
    {
        printf("Erreur : produit introuvable.\n");
        return 0;
    }

    if (prod.quantiteDisponible > 0)
    {
        printf("Refus : ce produit est encore en stock (%.2f disponible(s)).\n"
               "La reservation est reservee aux recoltes futures (stock = 0).\n",
               prod.quantiteDisponible);
        return 0;
    }

    Reservation r;
    r.id = genererNouvelId(RESERVATIONS_FILE, sizeof(Reservation));
    r.idUtilisateur = idUtilisateur;
    r.idProduit = idProduit;
    r.quantite = quantite;
    r.dateReservation = dateDuJour();
    strcpy(r.etat, "EN_ATTENTE");

    FILE *fRes = fopen(RESERVATIONS_FILE, "ab");
    if (fRes == NULL)
    {
        printf("Erreur : impossible d'ouvrir %s en ecriture.\n", RESERVATIONS_FILE);
        return 0;
    }
    size_t elementEcrit = fwrite(&r, sizeof(Reservation), 1, fRes);
    fclose(fRes);
    if (elementEcrit != 1)
    {
        printf("Erreur d'ecriture de la reservation.\n");
        return 0;
    }

    char logMsg[150];
    snprintf(logMsg, sizeof(logMsg), "Reservation enregistree pour le produit id %d", idProduit);
    enregistrerHistorique(loginUser, logMsg);

    printf("Reservation enregistree avec succes (etat : EN_ATTENTE).\n");
    return 1;
}

void afficherReservations(void)
{
    FILE *fRes = fopen(RESERVATIONS_FILE, "rb");
    if (fRes == NULL)
    {
        printf("\nAucune reservation enregistree pour le moment.\n");
        return;
    }

    Reservation r;
    printf("\n=== LISTE DES RESERVATIONS ===\n");
    while (fread(&r, sizeof(Reservation), 1, fRes) == 1)
    {
        printf("ID: %d | Utilisateur: %d | Produit: %d | Qte: %.2f | Date: %02d/%02d/%d | Etat: %s\n",
               r.id, r.idUtilisateur, r.idProduit, r.quantite,
               r.dateReservation.jour, r.dateReservation.mois, r.dateReservation.annee,
               r.etat);
    }
    fclose(fRes);
}


void verifierDisponibiliteApresReappro(int idProduit)
{
    FILE *fRes = fopen(RESERVATIONS_FILE, "rb+");
    if (fRes == NULL)
    {
        return;
    }

    Reservation r;
    long position = 0;
    int miseAJour = 0;

    while (fread(&r, sizeof(Reservation), 1, fRes) == 1)
    {
        if (r.idProduit == idProduit && strcmp(r.etat, "EN_ATTENTE") == 0)
        {
            strcpy(r.etat, "DISPONIBLE");
            fseek(fRes, position, SEEK_SET);
            fwrite(&r, sizeof(Reservation), 1, fRes);
            miseAJour = 1;
            break;
        }
        position = ftell(fRes);
    }

    fclose(fRes);
    if (miseAJour)
    {
        printf("Info : la premiere reservation en attente pour le produit %d est disponible.\n", idProduit);
    }
}
