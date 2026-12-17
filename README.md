# 🌾 AGRI MANAGER

Application de gestion agricole en langage C, en console. Elle centralise les producteurs, les
produits, les commandes, les livraisons et les pertes, avec calcul automatique des pénalités de retard.

![C](https://img.shields.io/badge/C-C11-A8B9CC?style=flat-square&logo=c&logoColor=black)
![GCC](https://img.shields.io/badge/compilateur-GCC-4A4A4A?style=flat-square&logo=gnu&logoColor=white)
![Licence](https://img.shields.io/badge/licence-MIT-green?style=flat-square)

💻 **Stack** : C (C11), stockage local par fichiers binaires, Code::Blocks

<!-- TODO : ajouter une capture du terminal en action
![Capture du terminal](docs/capture-terminal.png)
-->

## 🎯 Objectifs

- Organiser les producteurs et les catégories de produits
- Gérer le catalogue des produits et leur stock disponible
- Enregistrer et suivre les commandes des utilisateurs
- Planifier les livraisons et détecter les retards
- Gérer les réservations lorsque le stock doit être réapprovisionné
- Enregistrer les pertes et calculer les pénalités liées aux retards
- Conserver un historique des opérations

## ✨ Fonctionnalités

### Authentification et utilisateurs
- Création de compte et connexion par login / mot de passe
- Changement obligatoire du mot de passe par défaut à la première connexion
- Modification, activation et blocage des utilisateurs
- Accès aux fonctions d'administration selon le rôle

### Gestion agricole
- Ajout, recherche, modification et suppression des producteurs
- Ajout, recherche, modification et suppression des catégories
- Création et mise à jour des produits, associés à un producteur et à une catégorie
- Suivi de la quantité totale et de la quantité disponible en stock

### Commandes et livraisons
- Création d'une commande à partir d'un produit disponible
- Calcul automatique du montant total
- Limitation à `MAX_COMMANDES_ACTIVES` commandes actives par utilisateur
- Suivi des états `EN_COURS`, `LIVRE`, `EN_RETARD`, `ANNULE`
- Enregistrement des livraisons et calcul des jours de retard

### Réservations, pertes et rapports
- Réservation d'un produit indisponible ou en quantité insuffisante
- Vérification des réservations après réapprovisionnement
- Déclaration des pertes liées aux commandes
- Consultation des pertes personnelles ou globales
- Calcul du total des pénalités d'un utilisateur
- Génération de rapports dans `REPORTS/`

## 🔨 Compilation

Avec GCC, depuis la racine du projet :

```bash
gcc -Wall -Wextra -std=c11 -o agri_manager main.c common.c date.c utilisateur.c producer.c categorie.c produit.c commande.c mes_modules.c pertes.c
```

Sous Windows :

```bash
agri_manager.exe
```

Le projet s'ouvre aussi avec `AGRI_MANAGER.cbp` dans Code::Blocks.

## ▶️ Utilisation rapide

1. Lancer l'application
2. Créer un compte ou se connecter
3. Ajouter les producteurs et les catégories
4. Ajouter les produits et renseigner leur stock
5. Enregistrer commandes, réservations et livraisons
6. Consulter les retards, pertes, pénalités et rapports

## 📏 Règles métier

- Une commande n'est validée que si le produit existe et si le stock est suffisant
- La quantité commandée est retirée du stock disponible
- Une livraison en retard entraîne une pénalité de `5 000 FCFA` par jour
- Le délai maximal de livraison prévu est de `7 jours`
- La gestion des utilisateurs est réservée au rôle `ADMIN`

## 🗂 Organisation du code

| Fichier | Rôle |
| --- | --- |
| `main.c` | Menus et point d'entrée |
| `struct.h` | Structures de données et constantes |
| `utilisateur.c/.h` | Authentification et gestion des utilisateurs |
| `producer.c/.h` | Producteurs |
| `categorie.c/.h` | Catégories |
| `produit.c/.h` | Produits et stock |
| `commande.c/.h` | Commandes et retards |
| `mes_modules.c/.h` | Livraisons et réservations |
| `pertes.c/.h` | Pertes et pénalités |
| `date.c/.h` | Validation et manipulation des dates |
| `common.c/.h` | Identifiants, historique, création des dossiers |
| `DATABASE/` | Fichiers binaires de stockage (générés au lancement) |
| `REPORTS/` | Rapports et historique (générés au lancement) |

## 🧠 Choix techniques

- **Un module `.c/.h` par domaine métier** : chaque responsabilité est isolée, les en-têtes
  exposent une interface minimale et la compilation reste rapide.
- **Fichiers binaires plutôt qu'une base SQL** : aucune dépendance externe, un projet qui compile
  et tourne partout avec un simple GCC.
- **Validation centralisée** : les dates et les saisies passent par `date.c` et `common.c`, ce qui
  évite de dupliquer les contrôles dans chaque module.
- **Règles métier explicites** : les seuils (délai de 7 jours, pénalité de 5 000 FCFA) sont des
  constantes nommées dans `struct.h`, pas des valeurs en dur dans le code.

## 📄 Licence

MIT — voir [LICENSE](LICENSE).
