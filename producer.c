#include "producer.h"
#include <stdio.h>
#include "struct.h"
#include "common.h"

int ajouterProducteur(Producteur p)
{
    p.id = genererNouvelId(PRODUCERS_FILE, sizeof(Producteur));
    FILE*f = fopen(PRODUCERS_FILE,"ab");
    if (!f)
    {
        return 0;
    }
    size_t elementEcrit = fwrite(&p,sizeof(Producteur),1,f);
    if (elementEcrit != 1)
    {
        fclose(f);
        return 0;
    }
    fclose(f);
    return 1;
}

void afficherProducteur(Producteur p)
{
    printf("=== PRODUCTEUR #%d ===\n",p.id);
    printf("%-20s : %d\n", "ID", p.id);
    printf("%-20s : %s\n", "Coopérative", p.nom);
    printf("%-20s : %s\n", "Localisation", p.region);
    printf("%-20s : %s\n", "Téléphone", p.telephone);
    printf("%-20s : %s\n", "Cultures", p.description);
    printf("%-20s : %d\n", "Produits enregistrés", p.nombreProduits);
}
void afficherToutProducteurs(void)
{
    FILE*f = fopen(PRODUCERS_FILE, "rb");
    if (!f)
    {
        printf("Aucun producteur enregistre !\n");
        return;
    }
    Producteur p;
    while(fread(&p,sizeof(Producteur),1,f) == 1)
    {
        printf("----------------------\n");
        afficherProducteur(p);
        printf("----------------------\n");
    }
    fclose(f);
}

int trouverProducteurParId(int id, Producteur *resultat)
{
    FILE*f = fopen(PRODUCERS_FILE, "rb");
    if (!f)
    {
        printf("Aucun producteur enregistre !\n");
        return 0;
    }
    Producteur p;
    while(fread(&p,sizeof(Producteur),1,f) == 1)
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

int producteurExiste(int id)
{
    Producteur temp;
    return trouverProducteurParId(id, &temp);
}

int modifierProducteur(int id, Producteur nouvellesDonnees)
{
    FILE*f = fopen(PRODUCERS_FILE, "r+b");
    if (!f)
    {
        printf("Aucun producteur enregistre !\n");
        return 0;
    }
    Producteur p;
    while(fread(&p, sizeof(Producteur), 1, f) == 1)
    {
        long position = ftell(f) - sizeof(Producteur);
        if (p.id == id)
        {
            nouvellesDonnees.id = id;
            fseek(f, position, SEEK_SET);
            size_t elementEcrit = fwrite(&nouvellesDonnees, sizeof(Producteur), 1, f);
            if (elementEcrit != 1)
            {
                fclose(f);
                return 0;
            }
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}
int produitsAssocies(int idProducteur)
{
    FILE *f = fopen("DATABASE/PRODUCTS.dat", "rb");
    if (!f)
    {
        return 0;
    }
    Produit prod;
    while (fread(&prod, sizeof(Produit), 1, f) == 1)
    {
        if (prod.idProducteur == idProducteur)
        {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int supprimerProducteur(int id)
{
    if (produitsAssocies(id))
    {
        printf("Le producteur ne peut etre supprime !\n");
        return 0;
    }
    FILE *f = fopen(PRODUCERS_FILE, "rb");
    if (!f)
    {
        return 0;
    }

    FILE *temp = fopen("DATABASE/temp.dat", "wb");
    if (!temp)
    {
        fclose(f);
        return 0;
    }
    Producteur p;
    while(fread(&p, sizeof(Producteur), 1, f) == 1)
    {
        if (p.id != id)
        {
            size_t elementEcrit = fwrite(&p, sizeof(Producteur), 1, temp);
            if (elementEcrit != 1)
            {
                fclose(f);
                fclose(temp);
                return 0;
            }
        }
    }
    fclose(temp);
    fclose(f);
    remove(PRODUCERS_FILE);
    rename("DATABASE/temp.dat", PRODUCERS_FILE);
    return 1;
}
