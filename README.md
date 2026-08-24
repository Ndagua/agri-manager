# AGRI MANAGER

AGRI MANAGER est une application de gestion agricole developpee en langage C. Elle permet de centraliser les producteurs, les produits, les commandes et les livraisons dans une interface en console.

## Objectifs

- Organiser les informations des producteurs et des categories de produits.
- Gerer le catalogue des produits et leur stock disponible.
- Enregistrer et suivre les commandes des utilisateurs.
- Planifier les livraisons et detecter les retards.
- Gerer les reservations lorsque le stock doit etre reapprovisionne.
- Enregistrer les pertes et calculer les penalites liees aux retards.
- Conserver un historique des operations realisees dans l'application.

## Fonctionnalites

### Authentification et utilisateurs

- Creation d'un compte et connexion par login et mot de passe.
- Changement obligatoire du mot de passe par defaut a la premiere connexion.
- Modification, activation et blocage des utilisateurs.
- Acces aux fonctions d'administration selon le role de l'utilisateur.

### Gestion agricole

- Ajout, recherche, modification et suppression des producteurs.
- Ajout, recherche, modification et suppression des categories.
- Creation et mise a jour des produits associes a un producteur et a une categorie.
- Suivi de la quantite totale et de la quantite disponible en stock.

### Commandes et livraisons

- Creation d'une commande a partir d'un produit disponible.
- Calcul automatique du montant total.
- Limitation a `MAX_COMMANDES_ACTIVES` commandes actives par utilisateur.
- Suivi des etats `EN_COURS`, `LIVRE`, `EN_RETARD` et `ANNULE`.
- Enregistrement des livraisons et calcul des jours de retard.

### Reservations, pertes et rapports

- Reservation d'une quantite de produit indisponible ou insuffisante.
- Consultation des reservations et verification apres reapprovisionnement.
- Declaration des pertes liees aux commandes.
- Consultation des pertes personnelles ou globales.
- Calcul du total des penalites d'un utilisateur.
- Generation de rapports dans les dossiers `REPORTS/`.

## Organisation du projet

| Fichier | Role |
| --- | --- |
| `main.c` | Menus de l'application et point d'entree du programme |
| `struct.h` | Structures de donnees et constantes du projet |
| `utilisateur.c/.h` | Authentification et gestion des utilisateurs |
| `producer.c/.h` | Gestion des producteurs |
| `categorie.c/.h` | Gestion des categories |
| `produit.c/.h` | Gestion des produits et du stock |
| `commande.c/.h` | Gestion des commandes et des retards |
| `mes_modules.c/.h` | Gestion des livraisons et des reservations |
| `pertes.c/.h` | Gestion des pertes et des penalites |
| `date.c/.h` | Validation et manipulation des dates |
| `common.c/.h` | Identifiants, historique et creation des dossiers |
| `DATABASE/` | Fichiers binaires de stockage des donnees |
| `REPORTS/` | Rapports et historique des operations |

## Stockage des donnees

Les donnees sont conservees localement dans des fichiers binaires :

- `DATABASE/USERS.dat`
- `DATABASE/PRODUCERS.dat`
- `DATABASE/CATEGORIES.dat`
- `DATABASE/PRODUCTS.dat`
- `DATABASE/ORDERS.dat`
- `DATABASE/DELIVERIES.dat`
- `DATABASE/RESERVATIONS.dat`
- `DATABASE/LOSSES.dat`

Au demarrage, l'application cree automatiquement les dossiers necessaires.

## Compilation

Avec GCC, depuis le dossier racine du projet :

```bash
gcc -Wall -Wextra -std=c11 -o agri_manager main.c common.c date.c utilisateur.c producer.c categorie.c produit.c commande.c mes_modules.c pertes.c
```

Sous Windows, l'executable peut ensuite etre lance avec :

```bash
agri_manager.exe
```

Le projet peut egalement etre ouvert avec le fichier `AGRI_MANAGER.cbp` dans Code::Blocks.

## Utilisation rapide

1. Lancer l'application.
2. Creer un compte ou se connecter.
3. Ajouter les producteurs et les categories.
4. Ajouter les produits et renseigner leur stock.
5. Enregistrer les commandes, reservations et livraisons.
6. Consulter les retards, pertes, penalites et rapports.

## Regles principales

- Une commande ne peut etre validee que si le produit existe et que le stock est suffisant.
- La quantite commandee est retiree du stock disponible.
- Une livraison en retard peut entrainer une penalite de `5000 FCFA` par jour.
- Le delai maximal de livraison prevu est de `7 jours`.
- Les fonctions de gestion des utilisateurs sont reservees au role `ADMIN`.

## Technologies

- Langage C
- Interface utilisateur en console
- Stockage local par fichiers binaires
- Compilation compatible GCC et Code::Blocks
