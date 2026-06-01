# Carcassonne

## Contexte et objectifs

- **Contexte** : Développement d'une version numérique du jeu de société *Carcassonne*
- **Objectifs** : Version jouable, à plusieurs et contre un ou plusieurs robots, de *Carcassonne* sans extension et avec une interface graphique interactive
- **Objectifs optionnels** : Ajout d'extensions existantes du jeu (ex: paysans, rivières, abbés, ...)

## Parties prenantes

- **Commanditaires** : Ecole Telecom Nancy
- **Equipe de réalisation** : Belbachir Tarek, Bigeard Axel, Lenoble Arthur

## Besoins fonctionnelles

### Fonctionnalités obligatoires

- **Partie en mode graphique** : lancer une partie jouable en SDL, avec au moins deux joueurs locaux.
- **Joueur virtuel (IA)** : permettre le lancement d’une partie avec au moins un joueur virtuel.
- **Affichage du plateau de jeu adaptatif** : mise en place d'un système de mise à l'échelle (zoom/dézoom) permettant de voir l'entièreté du plateau
- **Règles de base de Carcassonne** : placement de tuiles, pose de meeples, décompte de points en cours de partie et calcul de score final (voir [Règles](#règles)).
- **Socle commun de règles** : routes, villes et monastères/abbayes font partie du périmètre obligatoire ; les paysans peuvent rester optionnels si ce choix est clairement documenté.

### Fonctionnalités optionnelles

- Implémenter une ou plusieurs variantes/mini-extensions (paysans, abbés, rivières, ...).
- Ajouter des extensions officielles si le socle de base est stable.
(voir [Extensions & Mini-extensions](#extensions--mini-extensions))

## Architecture et solutions techniques

### Technologies utilisées

- **C** : utilisation exclusive pour la logique principale.
- **libSDL** : interface graphique.
- **Makefile** : compilation séparée et cibles dédiées.
- **Snow** : bibliothèque de test
- **Doxygen** : outil de génération de documentation technique 

### Cibles Makefile

| Cible        | Description |
|--------------|-------------|
| `make req`   | Installe les dépendances du projet |
| `make`       | Compile le projet |
| `make sdl`   | Lance la version SDL |
| `make test`  | Exécute les tests unitaires |
| `make clean` | Supprime les artefacts de compilation |
| `make reset` | Réinitialise les données de partie si nécessaire |
| `make doc`   | Permet de générer la documentation avec Doxygen |

### Paramètres de lancement

Le programme doit proposer un mode d’aide (`--help`) et gérer proprement les arguments invalides.

| Paramètre long   | Forme courte | Valeur par défaut | Description |
|------------------|:------------:|:-----------------:|-------------|
| `--players N`    | `-p N`       | 2                 | Nombre de joueurs |
| `--seed N`       | `-s N`       | aléatoire         | Graine de la partie |
| `--ai N`         | `-a N`       | 0                 | Nombre de joueurs virtuels parmi les joueurs |
| `--max-turns N`  | `-t N`       | illimité          | Limite de tours optionnelle |

Exemples :

```bash
./carcassonne sdl --players 2 --ai 1 --seed 42
./carcassonne -m -p 3 -a 1
```

Contraintes minimales attendues :

- `2 <= players <= 5` ;
- `0 <= ai <= players` ;
- la même graine doit reproduire le même ordre de pioche et donc la même partie, à règles égales ;
- un joueur IA doit jouer dans un temps raisonnable ;
---

## Étapes et planning prévisionnel du projet

### 1. Étude préalable (du 30/03 au 2/04)

- Étudier les règles de Carcassonne, surtout les placements et connexions de zones (voir [Règles](#règles)).
- Réaliser un état des lieux des variantes/extensions potentielles (voir [Extensions & Mini-extensions](#extensions--mini-extensions)).
- Produire un **état de l’art** des algorithmes d’IA utilisables (Minimax, Alpha-Beta, heuristiques, etc.).

### 2. Conception des bases de l’application (du 3/04 au 23/04)

- Définir les structures de données du jeu de base.
- Prévoir la séparation entre logique de jeu et affichage. Le moteur principal du jeu (dont les structures de données et l'implémentation des règles de jeu).
- Ecriture des tests unitaires pour chacune des structures de la partie logique.
- Importation de la bibliothèque de test snow et de la bibliothèque graphique SDL.

### 3. Développement (du 24/04 au 10/05)

- **Logique** : Initialisation du jeu et des joueurs avec boucle principale de jeu fonctionnelle sans la partie graphique. Création d'une IA simple pour permettre d'intégrer un joueur non humain dans la boucle de jeu.
- **Graphisme** : Affichage des tuiles de jeu, possiblité de placer les tuiles au clavier et règles de compatibilité lors de la pose d'une tuile.
- **Contrôleur** : Interactions clavier avec le jeu pour permettre le choix de la position de la tuile pour le joueur dont c'est le tour.
