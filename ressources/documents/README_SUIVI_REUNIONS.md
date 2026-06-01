# Comptes-rendu des réunions d'avancement du projet

Ce document présente les sujets et les comptes-rendu des réunions d'avancement dans le cadre de la réalisation du projet de développement de Carcassonne.

## Accès aux différentes réunions

- Réunion du 2/04 - Première réunion

---

## Réunion du 2/04

### Objectifs de la réunion :

- Découverte des règles du jeu Carcassonne
- Réflexion sur la structure du projet et son architecture
- Répartition des premières tâches pour les fondements du projet

### Déroulement de la réunion

Mise en commun entre les membres de l'équipe pour mieux comprendre les règles et le fonctionnement de Carcassonne.
Visionnage de la vidéo explication de LudoVox [Youtube](https://youtu.be/PZwI7PyJ5pk?si=tLdgK62YVulHc6iL) pour revoir rapidement les règles et pouvoir fixer nos premiers objectifs en terme de livrable.

Choix des différentes structures de données pour le développement des différentes fonctionnalités nécessaires au fonctionnement du jeu : 
- Les tuiles
- Les meeples
- Les joueurs
- Le jeu
- Des listes chaînées de tuile pour constituer le deck et le plateau de jeu

Choix de l'organisation et de la structure du dépôt :
- Séparation en trois dossiers principaux (src, ressources, test)
- Doxygen pour la génération de documentation pour les programmes du jeu
- Utilisation de la bibliothèque snow pour un meilleur affichage lors de l'exécution des tests

Premières tâches à réaliser avant la prochaine réunion :
- Création des headers pour les différentes structures choisies
- Création du fichier Makefile du projet
- Ajout des images pour les tuiles dans le dossier ressources du projet
- Importation de la bibliothèque snow pour les fichiers de test

### Sujets de la prochaine réunion
- Retour sur le début des développements
- Approfondissements des premières structures
- Importation de la bibliothèque SDL dans le projet et son intégration dans les structures existantes du projet

---

## Réunion du 9/04

### Objectifs de la réunion :

- Revue des premiers développements
- Retour sur les premiers choix de structures et adaptation aux problèmes rencontrés
- Mise en place d'un calendrier
- Réflexion et écriture du cahier du charge
- Mise en place d'une stratégie pour la clarté du dépôt du projet
- Début de réflexion sur la partie graphique

### Déroulement de la réunion

#### Revue des premiers développements avec mise en commun des différentes avancées et des difficultés rencontrées.

##### Avancées
- Ecriture du Makefile
- Importation de la bibliothèque de test
- Développement des fonctionnalités de chaque structure (cf. CR du 02/04)
- Ecriture des tests pour les différentes structures

##### Difficultés
- Développement collaboratif via Gitlab
- Utilisation de la bibliothèque de test **snow**
- Structure du projet en général

#### Retour sur les premiers choix de structures et adaptation aux problèmes rencontrés
- Mise en commun pour le fonctionnement des tests unitaires des différentes structures de données avec utilisation de la bibliothèque de test **snow**.
- Travail sur les structures déjà construites pour y ajouter les données nécessaires pour le développement de la partie graphique avec **SDL**.
- Etude du fonctionnement des branches et de revue par les pairs pour la mise en place du système de développement collaboratif via l'utilisation de Gitlab.
- Lecture commune de la documentation de la bibliothèque **SDL** pour une première vision sur l'intégration de la partie graphique du projet dans le code déjà présent.
- Création de dossiers pour améliorer la structure du projet (Ressources, Sources, Tests)

#### Réflexion et écriture du cahier du charge
Ecriture du cahier des charges avec prise en compte des différents choix technologiques et de développements et avec des objectifs clairs pour le livrable final.

##### Objectifs du cahier des charges
- Première version simple sans paysan
- IA très basique
- Création du jeu sans extension
- Utilisation de la bibliothèque **snow** pour les tests
- Utilisation de Doxygen pour la génération de documentation

#### Mise en place d'une stratégie pour la clarté du dépôt du projet
- Utilisation du système de branches proposé par Git
- Utilisation du système de requête de fusion et de revue par des pairs

#### Début de réflexion sur la partie graphique
- Utilisation des textures (SDL_Texture) pour les tuiles
- Utilisation de SDL_RenderDrawPoint pour les meeples

### Sujets de la prochaine réunion

- Retour et révision du cahier des charges et du calendrier
- Mise en commun sur les premiers essais concernant la stratégie pour la clarté du dépôt
- Suite de la mise en place de la partie graphique

## Réunion du 24/04

### Objectifs de la réunion : 
- Retour et révision du cahier des charges et du calendrier
- Mise en commun sur les premiers essais concernant la stratégie pour la clarté du dépôt
- Discussion sur la fin des développements de la partie Modèle / logique et début du développements de la partie Vue / graphique du jeu

### Déroulement de la réunion

#### Retour et révision du cahier des charges et du calendrier
- Approfondissement du cahier des charges en se basant sur le modèle provenant des [ressources du MOOC Gestion de projet](https://gestiondeprojet.pm/ressources-et-modeles-pour-la-gestion-projet/) et l'exemple de cahier des charges pour un [site web](http://goo.gl/QFKWk)
- Mise en place d'un calendrier pour les prochaines étapes du développement : Implémentation complète et tests de la partie logique du jeu pour le 4/05, implémentation d'une version graphique permettant de placer des tuiles avec leurs images sans vérification logique en utilisant les structures déjà développées au moment de cette réunion pour le 4/05

#### Mise en commun sur les premiers essais concernant la stratégie pour la clarté du dépôt
- Utilisation des requêtes de fusion a permis une revue simple et efficace des développements de chacun par les autres membres du projet
- Possibilité d'utiliser des outils d'assignation de tâches pour permettre à chacun une vision claire sur l'avancée globale du projet, les tâches de chacun et les dates butoires pour les développements en cours et futurs

#### Discussion sur la fin des développements de la partie Modèle / logique et début du développements de la partie Vue / graphique du jeu
- Mise en commun des tests sur les dernières structures développées (ListeTuiles, Joueur, Jeu)
- Etude du diagramme de classe pour la suite des développements

### Objectifs de la prochaine réunion
- Mise en commun sur la fin des développements de la partie logique et retour sur les potentiels oublis
- Discussion autour de la partie graphique avec révision du calendrier en fonction des développements déjà effectuées et attribution des tâches pour la suite de cette partie
- Finalisation du cahier des charges
- Mise en place du calendrier pour la suite et fin du projet 