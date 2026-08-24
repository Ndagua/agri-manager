#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utilisateur.h"
#include "struct.h"
#include "common.h"
#include "date.h"

int loginValide(const char *login)
{
    if (login == NULL || strlen(login) != 6)
    {
        return 0;
    }
    for (int i = 0; i < 6; i++)
    {
        if (!isupper((unsigned char)login[i]))
        {
            return 0;
        }
    }
    return 1;
}

int trouverUtilisateurParLogin(const char *login, Utilisateur *resultat)
{
    FILE *f = fopen(USERS_FILE, "rb");
    if (!f)
    {
        return 0;
    }
    Utilisateur u;
    while (fread(&u, sizeof(Utilisateur), 1, f) == 1)
    {
        if (strcmp(u.login, login) == 0)
        {
            *resultat = u;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int loginExiste(const char *login)
{
    Utilisateur temp;
    return trouverUtilisateurParLogin(login, &temp);
}

int trouverUtilisateurParId(int id, Utilisateur *resultat)
{
    FILE *f = fopen(USERS_FILE, "rb");
    if (!f)
    {
        return 0;
    }
    Utilisateur u;
    while (fread(&u, sizeof(Utilisateur), 1, f) == 1)
    {
        if (u.id == id)
        {
            *resultat = u;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int utilisateurExiste(int id)
{
    Utilisateur temp;
    return trouverUtilisateurParId(id, &temp);
}

void hasherMotPasse(const char *motPasseClair, char *motPasseHache)
{
    unsigned long hash = 5381;
    int c;
    const char *p = motPasseClair;
    while ((c = *p++) != 0)
    {
        hash = ((hash << 5) + hash) + (unsigned long)c;
    }
    sprintf(motPasseHache, "%016lX", hash);
}

int premiereConnexionRequise(Utilisateur u)
{
    char hacheDefaut[50];
    hasherMotPasse(MOTPASSE_DEFAUT, hacheDefaut);
    return strcmp(u.motPasse, hacheDefaut) == 0;
}

int inscrireUtilisateur(void)
{
    Utilisateur u;
    char loginSaisi[10];
    int choixRole;

    printf("\n=== INSCRIPTION D'UN NOUVEL UTILISATEUR ===\n");

    printf("Nom : ");
    scanf(" %29[^\n]", u.nom);

    printf("Prenom : ");
    scanf(" %29[^\n]", u.prenom);

    printf("Telephone : ");
    scanf(" %19[^\n]", u.telephone);

    printf("Adresse : ");
    scanf(" %99[^\n]", u.adresse);

    printf("Email : ");
    scanf(" %49[^\n]", u.email);

    do
    {
        printf("Login (exactement 6 lettres majuscules) : ");
        scanf(" %9[^\n]", loginSaisi);

        if (!loginValide(loginSaisi))
        {
            printf("Login invalide, il doit contenir exactement 6 lettres majuscules.\n");
            continue;
        }
        if (loginExiste(loginSaisi))
        {
            printf("Ce login est deja utilise, choisissez-en un autre.\n");
            continue;
        }
        break;
    } while (1);

    strcpy(u.login, loginSaisi);

    do
    {
        printf("Role (1 = ADMIN, 2 = USER) : ");
        scanf("%d", &choixRole);
    } while (choixRole != 1 && choixRole != 2);

    strcpy(u.role, (choixRole == 1) ? "ADMIN" : "USER");
    strcpy(u.etat, "ACTIF");

    hasherMotPasse(MOTPASSE_DEFAUT, u.motPasse);

    u.dateCreation = dateDuJour();
    u.derniereConnexion.jour = 0;
    u.derniereConnexion.mois = 0;
    u.derniereConnexion.annee = 0;

    u.id = genererNouvelId(USERS_FILE, sizeof(Utilisateur));

    FILE *f = fopen(USERS_FILE, "ab");
    if (!f)
    {
        printf("Erreur : impossible d'ouvrir %s en ecriture.\n", USERS_FILE);
        return 0;
    }

    size_t elementEcrit = fwrite(&u, sizeof(Utilisateur), 1, f);
    fclose(f);

    if (elementEcrit != 1)
    {
        printf("Erreur d'ecriture de l'utilisateur.\n");
        return 0;
    }

    char logMsg[150];
    sprintf(logMsg, "Inscription de l'utilisateur %s %s (login %s)", u.nom, u.prenom, u.login);
    enregistrerHistorique(u.login, logMsg);

    printf("Utilisateur cree avec succes ! (ID = %d, login = %s, mot de passe par defaut = %s)\n",
           u.id, u.login, MOTPASSE_DEFAUT);

    return 1;
}

int connecterUtilisateur(Utilisateur *resultat)
{
    char loginSaisi[10];
    char motPasseSaisi[50];
    char motPasseHache[50];
    Utilisateur u;

    printf("\n=== CONNEXION ===\n");
    printf("Login : ");
    scanf(" %9[^\n]", loginSaisi);
    printf("Mot de passe : ");
    scanf(" %49[^\n]", motPasseSaisi);

    if (!trouverUtilisateurParLogin(loginSaisi, &u))
    {
        printf("Login ou mot de passe incorrect.\n");
        return 0;
    }

    if (strcmp(u.etat, "BLOQUE") == 0)
    {
        printf("Ce compte est bloque, contactez un administrateur.\n");
        return 0;
    }

    hasherMotPasse(motPasseSaisi, motPasseHache);
    if (strcmp(u.motPasse, motPasseHache) != 0)
    {
        printf("Login ou mot de passe incorrect.\n");
        return 0;
    }

    FILE *f = fopen(USERS_FILE, "rb+");
    if (!f)
    {
        return 0;
    }

    Utilisateur temp;
    while (fread(&temp, sizeof(Utilisateur), 1, f) == 1)
    {
        if (temp.id == u.id)
        {
            long position = ftell(f) - sizeof(Utilisateur);
            temp.derniereConnexion = dateDuJour();
            fseek(f, position, SEEK_SET);
            fwrite(&temp, sizeof(Utilisateur), 1, f);
            u = temp;
            break;
        }
    }
    fclose(f);

    *resultat = u;
    enregistrerHistorique(u.login, "Connexion reussie");

    if (premiereConnexionRequise(u))
    {
        printf("Vous devez changer votre mot de passe avant de continuer.\n");
    }

    return 1;
}

int changerMotPasse(int id, const char *ancienMotPasse, const char *nouveauMotPasse)
{
    FILE *f = fopen(USERS_FILE, "rb+");
    if (!f)
    {
        return 0;
    }

    Utilisateur u;
    while (fread(&u, sizeof(Utilisateur), 1, f) == 1)
    {
        if (u.id == id)
        {
            char hacheAncien[50];
            hasherMotPasse(ancienMotPasse, hacheAncien);

            if (strcmp(u.motPasse, hacheAncien) != 0)
            {
                fclose(f);
                printf("Ancien mot de passe incorrect.\n");
                return 0;
            }

            long position = ftell(f) - sizeof(Utilisateur);
            hasherMotPasse(nouveauMotPasse, u.motPasse);
            fseek(f, position, SEEK_SET);
            fwrite(&u, sizeof(Utilisateur), 1, f);
            fclose(f);

            enregistrerHistorique(u.login, "Changement de mot de passe");
            printf("Mot de passe modifie avec succes.\n");
            return 1;
        }
    }

    fclose(f);
    printf("Utilisateur introuvable.\n");
    return 0;
}

void afficherUtilisateur(Utilisateur u)
{
    printf("----------------------------------------------------\n");
    printf("ID                 : %d\n", u.id);
    printf("Nom                : %s\n", u.nom);
    printf("Prenom             : %s\n", u.prenom);
    printf("Telephone          : %s\n", u.telephone);
    printf("Adresse            : %s\n", u.adresse);
    printf("Email              : %s\n", u.email);
    printf("Login              : %s\n", u.login);
    printf("Role               : %s\n", u.role);
    printf("Etat               : %s\n", u.etat);
    printf("Date de creation   : %02d/%02d/%04d\n",
           u.dateCreation.jour, u.dateCreation.mois, u.dateCreation.annee);

    if (u.derniereConnexion.annee == 0)
    {
        printf("Derniere connexion : Jamais\n");
    }
    else
    {
        printf("Derniere connexion : %02d/%02d/%04d\n",
               u.derniereConnexion.jour, u.derniereConnexion.mois, u.derniereConnexion.annee);
    }
    printf("----------------------------------------------------\n");
}

void afficherTousUtilisateurs(void)
{
    FILE *f = fopen(USERS_FILE, "rb");
    if (!f)
    {
        printf("Aucun utilisateur enregistre.\n");
        return;
    }

    Utilisateur u;
    int compteur = 0;

    while (fread(&u, sizeof(Utilisateur), 1, f) == 1)
    {
        afficherUtilisateur(u);
        compteur++;
    }

    fclose(f);

    if (compteur == 0)
    {
        printf("Aucun utilisateur enregistre.\n");
    }
}

int modifierUtilisateur(int id, Utilisateur nouvellesDonnees)
{
    FILE *f = fopen(USERS_FILE, "rb+");
    if (!f)
    {
        return 0;
    }

    Utilisateur u;
    while (fread(&u, sizeof(Utilisateur), 1, f) == 1)
    {
        if (u.id == id)
        {
            long position = ftell(f) - sizeof(Utilisateur);

            strcpy(nouvellesDonnees.login, u.login);
            strcpy(nouvellesDonnees.motPasse, u.motPasse);
            strcpy(nouvellesDonnees.etat, u.etat);
            nouvellesDonnees.dateCreation = u.dateCreation;
            nouvellesDonnees.derniereConnexion = u.derniereConnexion;
            nouvellesDonnees.id = id;

            fseek(f, position, SEEK_SET);
            size_t elementEcrit = fwrite(&nouvellesDonnees, sizeof(Utilisateur), 1, f);
            fclose(f);

            return (elementEcrit == 1) ? 1 : 0;
        }
    }

    fclose(f);
    return 0;
}

static int changerEtatUtilisateur(int id, const char *nouvelEtat)
{
    FILE *f = fopen(USERS_FILE, "rb+");
    if (!f)
    {
        return 0;
    }

    Utilisateur u;
    while (fread(&u, sizeof(Utilisateur), 1, f) == 1)
    {
        if (u.id == id)
        {
            long position = ftell(f) - sizeof(Utilisateur);
            strcpy(u.etat, nouvelEtat);
            fseek(f, position, SEEK_SET);
            fwrite(&u, sizeof(Utilisateur), 1, f);
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

int bloquerUtilisateur(int id)
{
    return changerEtatUtilisateur(id, "BLOQUE");
}

int activerUtilisateur(int id)
{
    return changerEtatUtilisateur(id, "ACTIF");
}
