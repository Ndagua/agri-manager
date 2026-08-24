#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "struct.h"
#include "common.h"
#include "date.h"
#include "utilisateur.h"
#include "producer.h"
#include "categorie.h"
#include "produit.h"
#include "commande.h"
#include "mes_modules.h"
#include "pertes.h"

static void viderBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void ecranAccueil(void)
{
    printf("\n==============================================\n");
    printf("        AGRI MANAGER - Systeme de Gestion\n");
    printf("==============================================\n");
    printf("1. Se connecter\n");
    printf("2. Creer un compte\n");
    printf("0. Quitter\n");
    printf("Choix : ");
}

static void forcerChangementMotPasse(Utilisateur *u)
{
    char nouveau[50];
    char confirmation[50];
    int ok = 0;

    printf("\n=== CHANGEMENT DE MOT DE PASSE OBLIGATOIRE ===\n");
    do
    {
        printf("Nouveau mot de passe : ");
        scanf(" %49[^\n]", nouveau);
        printf("Confirmez le nouveau mot de passe : ");
        scanf(" %49[^\n]", confirmation);

        if (strcmp(nouveau, confirmation) != 0)
        {
            printf("Les mots de passe ne correspondent pas.\n");
            continue;
        }

        ok = changerMotPasse(u->id, MOTPASSE_DEFAUT, nouveau);
    } while (!ok);
}

static void menuProducteurs(void)
{
    int choix;

    do
    {
        printf("\n========== GESTION DES PRODUCTEURS ==========\n");
        printf("1. Ajouter un producteur\n");
        printf("2. Afficher tous les producteurs\n");
        printf("3. Rechercher un producteur par ID\n");
        printf("4. Modifier un producteur\n");
        printf("5. Supprimer un producteur\n");
        printf("0. Retour au menu principal\n");
        printf("Choix : ");
        scanf("%d", &choix);
        viderBuffer();

        switch (choix)
        {
            case 1:
            {
                Producteur p;
                printf("\n=== AJOUT D'UN PRODUCTEUR ===\n");
                printf("Nom de la cooperative : ");
                scanf(" %59[^\n]", p.nom);
                printf("Region : ");
                scanf(" %49[^\n]", p.region);
                printf("Telephone : ");
                scanf(" %19[^\n]", p.telephone);
                printf("Description (cultures) : ");
                scanf(" %149[^\n]", p.description);
                p.nombreProduits = 0;

                if (ajouterProducteur(p))
                {
                    printf("Producteur ajoute avec succes.\n");
                    enregistrerHistorique("SYSTEM", "Ajout d'un producteur");
                }
                else
                {
                    printf("Erreur lors de l'ajout du producteur.\n");
                }
                break;
            }
            case 2:
                afficherToutProducteurs();
                break;
            case 3:
            {
                int id;
                Producteur p;
                printf("ID du producteur : ");
                scanf("%d", &id);
                if (trouverProducteurParId(id, &p))
                    afficherProducteur(p);
                else
                    printf("Aucun producteur trouve avec cet id.\n");
                break;
            }
            case 4:
            {
                int id;
                Producteur p;
                printf("ID du producteur a modifier : ");
                scanf("%d", &id);
                if (!trouverProducteurParId(id, &p))
                {
                    printf("Aucun producteur trouve avec cet id.\n");
                    break;
                }
                afficherProducteur(p);
                printf("Nouveau nom : ");
                scanf(" %59[^\n]", p.nom);
                printf("Nouvelle region : ");
                scanf(" %49[^\n]", p.region);
                printf("Nouveau telephone : ");
                scanf(" %19[^\n]", p.telephone);
                printf("Nouvelle description : ");
                scanf(" %149[^\n]", p.description);

                if (modifierProducteur(id, p))
                {
                    printf("Producteur modifie avec succes.\n");
                    enregistrerHistorique("SYSTEM", "Modification d'un producteur");
                }
                else
                {
                    printf("Erreur lors de la modification.\n");
                }
                break;
            }
            case 5:
            {
                int id;
                printf("ID du producteur a supprimer : ");
                scanf("%d", &id);
                if (supprimerProducteur(id))
                {
                    printf("Producteur supprime avec succes.\n");
                    enregistrerHistorique("SYSTEM", "Suppression d'un producteur");
                }
                break;
            }
            case 0:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

static void menuCategories(void)
{
    int choix;

    do
    {
        printf("\n========== GESTION DES CATEGORIES ==========\n");
        printf("1. Ajouter une categorie\n");
        printf("2. Afficher toutes les categories\n");
        printf("3. Rechercher une categorie par ID\n");
        printf("4. Modifier une categorie\n");
        printf("5. Supprimer une categorie\n");
        printf("0. Retour au menu principal\n");
        printf("Choix : ");
        scanf("%d", &choix);
        viderBuffer();

        switch (choix)
        {
            case 1:
            {
                Categorie c;
                printf("\n=== AJOUT D'UNE CATEGORIE ===\n");
                printf("Libelle : ");
                scanf(" %39[^\n]", c.libelle);
                printf("Description : ");
                scanf(" %99[^\n]", c.description);

                if (ajouterCategorie(c))
                {
                    printf("Categorie ajoutee avec succes.\n");
                    enregistrerHistorique("SYSTEM", "Ajout d'une categorie");
                }
                else
                {
                    printf("Erreur lors de l'ajout de la categorie.\n");
                }
                break;
            }
            case 2:
                afficherToutesCategories();
                break;
            case 3:
            {
                int id;
                Categorie c;
                printf("ID de la categorie : ");
                scanf("%d", &id);
                if (trouverCategorieParId(id, &c))
                    afficherCategorie(c);
                else
                    printf("Aucune categorie trouvee avec cet id.\n");
                break;
            }
            case 4:
            {
                int id;
                Categorie c;
                printf("ID de la categorie a modifier : ");
                scanf("%d", &id);
                if (!trouverCategorieParId(id, &c))
                {
                    printf("Aucune categorie trouvee avec cet id.\n");
                    break;
                }
                afficherCategorie(c);
                printf("Nouveau libelle : ");
                scanf(" %39[^\n]", c.libelle);
                printf("Nouvelle description : ");
                scanf(" %99[^\n]", c.description);

                if (modifierCategorie(id, c))
                {
                    printf("Categorie modifiee avec succes.\n");
                    enregistrerHistorique("SYSTEM", "Modification d'une categorie");
                }
                else
                {
                    printf("Erreur lors de la modification.\n");
                }
                break;
            }
            case 5:
            {
                int id;
                printf("ID de la categorie a supprimer : ");
                scanf("%d", &id);
                if (supprimerCategorie(id))
                {
                    printf("Categorie supprimee avec succes.\n");
                    enregistrerHistorique("SYSTEM", "Suppression d'une categorie");
                }
                break;
            }
            case 0:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

static void menuCommandes(Utilisateur *u)
{
    int choix;

    do
    {
        printf("\n========== GESTION DES COMMANDES ==========\n");
        printf("1. Passer une commande\n");
        printf("2. Afficher toutes les commandes\n");
        printf("3. Afficher mes commandes\n");
        printf("4. Modifier l'etat d'une commande\n");
        printf("5. Verifier les retards de livraison\n");
        printf("0. Retour au menu principal\n");
        printf("Choix : ");
        scanf("%d", &choix);
        viderBuffer();

        switch (choix)
        {
            case 1:
            {
                int idProduit, quantite;
                char datePrevue[TAILLE_DATE];
                Date d;
                Produit p;

                printf("\n=== NOUVELLE COMMANDE ===\n");
                printf("ID du produit : ");
                scanf("%d", &idProduit);

                if (!rechercherProduitParId(idProduit, &p))
                {
                    printf("Erreur : produit introuvable.\n");
                    break;
                }

                printf("Quantite (disponible : %.2f) : ", p.quantiteDisponible);
                scanf("%d", &quantite);

                if (quantite <= 0 || (float)quantite > p.quantiteDisponible)
                {
                    printf("Erreur : quantite invalide ou stock insuffisant.\n");
                    break;
                }

                viderBuffer();
                do
                {
                    printf("Date prevue de livraison (jj/mm/aaaa) : ");
                    scanf(" %10[^\n]", datePrevue);
                    viderBuffer();
                } while (!parseDate(datePrevue, &d));

                float montantTotal = p.prix * (float)quantite;
                int resultat = ajouterCommande(u->id, idProduit, quantite, montantTotal, datePrevue);

                if (resultat == 0)
                {
                    majStockProduit(idProduit, -(float)quantite);
                    printf("Commande enregistree avec succes ! Montant : %.2f FCFA\n", montantTotal);
                    enregistrerHistorique(u->login, "Nouvelle commande enregistree");
                }
                else if (resultat == -1)
                {
                    printf("Erreur : vous avez deja %d commande(s) active(s).\n", MAX_COMMANDES_ACTIVES);
                }
                else
                {
                    printf("Erreur lors de l'enregistrement de la commande.\n");
                }
                break;
            }
            case 2:
                afficherCommandes();
                break;
            case 3:
                afficherCommandesUtilisateur(u->id);
                break;
            case 4:
            {
                int id;
                char etat[TAILLE_ETAT];
                printf("ID de la commande : ");
                scanf("%d", &id);
                printf("Nouvel etat (EN_COURS/LIVRE/EN_RETARD/ANNULE) : ");
                scanf(" %14[^\n]", etat);

                if (modifierEtatCommande(id, etat) == 0)
                {
                    printf("Etat de la commande mis a jour.\n");
                    enregistrerHistorique(u->login, "Modification de l'etat d'une commande");
                }
                else
                {
                    printf("Erreur : commande introuvable.\n");
                }
                break;
            }
            case 5:
                verifierRetardsLivraison();
                printf("Verification des retards effectuee.\n");
                break;
            case 0:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

static void menuLivraisons(Utilisateur *u)
{
    int choix;

    do
    {
        printf("\n========== GESTION DES LIVRAISONS ==========\n");
        printf("1. Enregistrer une livraison\n");
        printf("2. Afficher toutes les livraisons\n");
        printf("0. Retour au menu principal\n");
        printf("Choix : ");
        scanf("%d", &choix);
        viderBuffer();

        switch (choix)
        {
            case 1:
                enregistrerLivraison(u->login);
                break;
            case 2:
                afficherLivraisons();
                break;
            case 0:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

static void menuReservations(Utilisateur *u)
{
    int choix;

    do
    {
        printf("\n========== GESTION DES RESERVATIONS ==========\n");
        printf("1. Creer une reservation\n");
        printf("2. Afficher toutes les reservations\n");
        printf("0. Retour au menu principal\n");
        printf("Choix : ");
        scanf("%d", &choix);
        viderBuffer();

        switch (choix)
        {
            case 1:
            {
                int idProduit;
                float quantite;
                printf("ID du produit : ");
                scanf("%d", &idProduit);
                printf("Quantite souhaitee : ");
                scanf("%f", &quantite);
                creerReservation(u->id, idProduit, quantite, u->login);
                break;
            }
            case 2:
                afficherReservations();
                break;
            case 0:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

static void menuPertes(Utilisateur *u)
{
    int choix;

    do
    {
        printf("\n========== PERTES ET PENALITES ==========\n");
        printf("1. Afficher toutes les pertes\n");
        printf("2. Afficher mes pertes\n");
        printf("3. Total de mes penalites\n");
        printf("0. Retour au menu principal\n");
        printf("Choix : ");
        scanf("%d", &choix);
        viderBuffer();

        switch (choix)
        {
            case 1:
                afficherPertes();
                break;
            case 2:
                afficherPertesUtilisateur(u->id);
                break;
            case 3:
                printf("Total des penalites : %.2f FCFA\n", totalPenalitesUtilisateur(u->id));
                break;
            case 0:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

static void menuUtilisateurs(void)
{
    int choix;

    do
    {
        printf("\n========== GESTION DES UTILISATEURS ==========\n");
        printf("1. Afficher tous les utilisateurs\n");
        printf("2. Bloquer un utilisateur\n");
        printf("3. Activer un utilisateur\n");
        printf("0. Retour au menu principal\n");
        printf("Choix : ");
        scanf("%d", &choix);
        viderBuffer();

        switch (choix)
        {
            case 1:
                afficherTousUtilisateurs();
                break;
            case 2:
            {
                int id;
                printf("ID de l'utilisateur a bloquer : ");
                scanf("%d", &id);
                if (bloquerUtilisateur(id))
                    printf("Utilisateur bloque.\n");
                else
                    printf("Utilisateur introuvable.\n");
                break;
            }
            case 3:
            {
                int id;
                printf("ID de l'utilisateur a activer : ");
                scanf("%d", &id);
                if (activerUtilisateur(id))
                    printf("Utilisateur active.\n");
                else
                    printf("Utilisateur introuvable.\n");
                break;
            }
            case 0:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

static void menuPrincipal(Utilisateur *u)
{
    int choix;
    int estAdmin = (strcmp(u->role, "ADMIN") == 0);

    do
    {
        printf("\n==============================================\n");
        printf("   AGRI MANAGER - Bienvenue %s %s (%s)\n", u->prenom, u->nom, u->role);
        printf("==============================================\n");
        printf("1. Gestion des producteurs\n");
        printf("2. Gestion des categories\n");
        printf("3. Gestion des produits\n");
        printf("4. Gestion des commandes\n");
        printf("5. Gestion des livraisons\n");
        printf("6. Gestion des reservations\n");
        printf("7. Pertes et penalites\n");
        if (estAdmin)
        {
            printf("8. Gestion des utilisateurs\n");
        }
        printf("9. Changer mon mot de passe\n");
        printf("0. Deconnexion\n");
        printf("Choix : ");
        scanf("%d", &choix);
        viderBuffer();

        switch (choix)
        {
            case 1:
                menuProducteurs();
                break;
            case 2:
                menuCategories();
                break;
            case 3:
                menuGestionProduits(u->login);
                break;
            case 4:
                menuCommandes(u);
                break;
            case 5:
                menuLivraisons(u);
                break;
            case 6:
                menuReservations(u);
                break;
            case 7:
                menuPertes(u);
                break;
            case 8:
                if (estAdmin)
                    menuUtilisateurs();
                else
                    printf("Choix invalide.\n");
                break;
            case 9:
            {
                char ancien[50], nouveau[50];
                printf("Ancien mot de passe : ");
                scanf(" %49[^\n]", ancien);
                printf("Nouveau mot de passe : ");
                scanf(" %49[^\n]", nouveau);
                changerMotPasse(u->id, ancien, nouveau);
                break;
            }
            case 0:
                printf("Deconnexion en cours...\n");
                enregistrerHistorique(u->login, "Deconnexion");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

int main(void)
{
    creeDossiersProjet();

    int choixAccueil;
    Utilisateur utilisateurConnecte;
    int connecte = 0;

    while (!connecte)
    {
        ecranAccueil();
        scanf("%d", &choixAccueil);
        viderBuffer();

        switch (choixAccueil)
        {
            case 1:
                if (connecterUtilisateur(&utilisateurConnecte))
                {
                    if (premiereConnexionRequise(utilisateurConnecte))
                    {
                        forcerChangementMotPasse(&utilisateurConnecte);
                    }
                    connecte = 1;
                }
                break;
            case 2:
                inscrireUtilisateur();
                break;
            case 0:
                printf("Au revoir !\n");
                return 0;
            default:
                printf("Choix invalide.\n");
        }
    }

    menuPrincipal(&utilisateurConnecte);

    printf("\nMerci d'avoir utilise AGRI MANAGER.\n");
    return 0;
}
