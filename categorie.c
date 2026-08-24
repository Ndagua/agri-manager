#include <stdio.h>
#include "categorie.h"
#include "struct.h"
#include "common.h"
#include "date.h"

int ajouterCategorie(Categorie c)
{
    c.id = genererNouvelId(CATEGORIES_FILE, sizeof(Categorie));
    c.dateCreation = dateDuJour();

    FILE *f = fopen(CATEGORIES_FILE, "ab");

    if (!f)
    {
        return 0;
    }
    size_t elementEcrit = fwrite(&c, sizeof(Categorie), 1, f);

    if (elementEcrit != 1)
    {
        fclose(f);
        return 0;
    }
    fclose(f);
    return 1;
}

void afficherCategorie(Categorie c)
{
    printf("=== Categorie #%d ===\n",c.id);
    printf("%-20s: %d\n", "ID", c.id);
    printf("%-20s : %s\n", "Libelle", c.libelle);
    printf("%-20s : %s\n", "Description", c.description);
    printf("%-20s : %02d/%02d/%d\n", "Date de creation", c.dateCreation.jour, c.dateCreation.mois, c.dateCreation.annee);
}
void afficherToutesCategories(void)
{
    FILE *f = fopen(CATEGORIES_FILE, "rb");
    if (!f)
    {
        printf("Aucune categorie enregistree !\n");
        return;
    }
    Categorie c;
    while(fread(&c, sizeof(Categorie), 1, f) == 1)
    {
        printf("----------------------\n");
        afficherCategorie(c);
        printf("----------------------\n");
    }
    fclose(f);
}

int trouverCategorieParId ( int id, Categorie *resultat)
{
    FILE *f = fopen(CATEGORIES_FILE, "rb");
    if(!f)
    {
        printf("Aucune categorie enregistree !\n");
        return 0;
    }
    Categorie c;
    while(fread(&c, sizeof(Categorie), 1, f) == 1)
    {
        if(c.id == id)
        {
            *resultat = c;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int categorieExiste(int id)
{
    Categorie temp;
    return trouverCategorieParId(id, &temp);
}

int modifierCategorie(int id, Categorie nouvellesDonnees)
{
    FILE *f = fopen(CATEGORIES_FILE, "r+b");
    if(!f)
    {
        printf("Aucune categorie enregistree !\n");
        return 0;
    }
    Categorie c;
    while(fread(&c, sizeof(Categorie), 1, f) == 1)
    {
        long position = ftell(f) - sizeof(Categorie);
        if(c.id == id)
        {
            nouvellesDonnees.id = id;
            fseek(f, position, SEEK_SET);
            size_t elementEcrit = fwrite(&nouvellesDonnees, sizeof(Categorie), 1, f);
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

int produitsAssociesCategorie(int idCategorie)
{
    FILE *f = fopen("DATABASE/PRODUCTS.dat", "rb");
    if(!f)
    {
        return 0;
    }
    Produit prod;
    while (fread(&prod, sizeof(Produit), 1, f) == 1)
    {
        if(prod.idCategorie == idCategorie)
        {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int supprimerCategorie(int id)
{
    if(produitsAssociesCategorie(id))
    {
        printf("La categorie ne peut etre supprime !\n");
        return 0;
    }
    FILE *f = fopen(CATEGORIES_FILE, "rb");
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
    Categorie c;
    while(fread(&c, sizeof(Categorie), 1, f) == 1)
    {
        if (c.id != id)
        {
            size_t elementEcrit = fwrite(&c, sizeof(Categorie), 1, temp);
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
    remove(CATEGORIES_FILE);
    rename("DATABASE/temp.dat", CATEGORIES_FILE);
    return 1;
}
