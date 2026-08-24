#ifndef STRUCT_H
#define STRUCT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define TAILLE_DATE_PERTE 11
#define TAILLE_NUMERO 25
#define TAILLE_DATE 11
#define TAILLE_ETAT 15
#define DELAI_MAX_LIVRAISON 7
#define MAX_COMMANDES_ACTIVES 3
#define PENALITE_PAR_JOUR_RETARD 5000.0

#define USERS_FILE          "DATABASE/USERS.dat"
#define PRODUCERS_FILE      "DATABASE/PRODUCERS.dat"
#define CATEGORIES_FILE     "DATABASE/CATEGORIES.dat"
#define PRODUCTS_FILE       "DATABASE/PRODUCTS.dat"
#define ORDERS_FILE         "DATABASE/ORDERS.dat"
#define DELIVERIES_FILE     "DATABASE/DELIVERIES.dat"
#define RESERVATIONS_FILE   "DATABASE/RESERVATIONS.dat"
#define LOSSES_FILE         "DATABASE/LOSSES.dat"


typedef struct
{
    int jour;
    int mois;
    int annee;

}Date;

typedef struct
{
    int id;

    char nom[30];
    char prenom[30];
    char telephone[20];
    char adresse[100];
    char email[50];

    char login[7];
    char motPasse[50];

    char role[10];
    char etat[10];

    Date dateCreation;
    Date derniereConnexion;

}Utilisateur;

typedef struct
{
    int id;

    char nom[60];
    char region[50];
    char telephone[20];
    char description[150];
    int nombreProduits;

}Producteur;

typedef struct
{
    int id;

    char libelle[40];
    char description[100];

    Date dateCreation;

}Categorie;

typedef struct
{
    int id;

    char codeProduit[30];
    char designation[60];

    int idProducteur;
    int idCategorie;

    char unite[20];

    float prix;

    float quantiteTotale;
    float quantiteDisponible;

    char emplacement[30];

    int dureeConservation;

    Date dateRecolte;

}Produit;

typedef struct
{
    int id;

    char numeroCommande[TAILLE_NUMERO];

    int idUtilisateur;

    int idProduit;

    int quantiteCommandee;

    float montantTotal;

    char dateCommande[TAILLE_DATE];

    char datePrevueLivraison[TAILLE_DATE];

    char etat[TAILLE_ETAT];

} Commande;

typedef struct
{
    int id;

    int idCommande;

    Date dateLivraison;

    int joursRetard;

    float penalite;

}Livraison;

typedef struct
{
    int id;

    int idUtilisateur;

    int idProduit;

    float quantite;

    Date dateReservation;

    char etat[20];

}Reservation;

typedef struct {
    int id;

    int idUtilisateur;

    int idCommande;

    int nombreJoursRetard;

    float quantiteAvariee;

    float montantEvalue;

    char dateEnregistrement[TAILLE_DATE_PERTE];

} Perte;

#endif
