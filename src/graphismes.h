/**
 * \file graphismes.h
 * \brief Fichier de déclaration des fonctions pour l'affichage
 * \version 0.1
 * \date 28 Mai 2026
 */


#ifndef GRAPHISMES_H
#define GRAPHISMES_H

#define NB_PATTERN_TUILES 24
#define DFLT_FONT_SIZE 12
#define FONT_PATH "ressources/polices/arial.ttf"
#define DOS_TUILE_PATH "ressources/images/dos_tuile.bmp"
#define TUILE_PATTERN_PATH "ressources/images/Tile_"
#define IMG_EXT ".bmp"
#define POS_PIOCHE_X 0
#define POS_PIOCHE_Y 0

#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "jeu.h"

/**
 * \brief Structure de gestion des graphismes avec une police d'écriture et des textures pour les tuiles du plateau
 * \
 */
typedef struct graphismes {
    TTF_Font* font; /**< La police d'écriture utilisée pour le jeu */
    SDL_Texture* dos_tuile; /**< La texture du dos des tuiles du jeu */
    SDL_Texture* textures_tuiles[NB_PATTERN_TUILES]; /**< Les textures des différents patterns des tuiles */
} Graphismes;


/**
 * \brief Fonction d'initialisation de la structure de gestion des graphismes du jeu
 * \param r Un SDL_Renderer pour ajouter les textures sur le rendu du jeu
 * \return Une structure Graphismes initialisée
 */
Graphismes* init_graphismes(SDL_Renderer* r);

/**
 * \brief Fonction pour libérer la mémoire réservée pour une structure Graphismes
 * \param g Une structure Graphismes à libérer
 */
void free_graphismes(Graphismes* g);

/**
 * \brief Fonction d'initialisation de la police d'écriture du jeu
 */
void init_font(void);

/**
 * \brief Fonction d'instanciation de la police d'écriture du jeu
 * \param path Une chaîne de caractère qui est le chemin relatif vers la police d'écriture au format .ttf
 * \param font_size Un entier qui est la taille de la police d'écriture
 * \return Un TTF_Font qui est la police d'écriture instanciée
 */
TTF_Font* load_font(const char* path, int font_size);

/**
 * \brief Fonction de libération d'une police d'écriture
 * \param font Une police d'écriture
 */
void free_font(TTF_Font* font);

/**
 * \brief Fonction pour récupérer la police d'écriture de la vue
 * \param g Un Graphismes qui gère l'affichage
 * \return Un TTF_Font qui est la police d'écriture
 */
TTF_Font* get_font(Graphismes* g);

/**
 * \brief Fonction d'affichage des différentes éléments du jeu
 * \param j Une structure Jeu qui contient les éléments à afficher
 * \param g Un Graphismes qui contient les textures du jeu
 * \param r Un SDL_Renderer qui est le rendu du jeu
 */
void display_game(Jeu* j, Graphismes* g, SDL_Renderer* r);

/**
 * \brief Fonction d'affichage des tuiles avec leurs textures associées sur le rendu du jeu
 * \param l Une ListeTuiles contenant les tuiles à afficher sur le rendu
 * \param g Un Graphismes contenant les différentes textures du jeu
 * \param j Un Jeu qui contient différentes informations pour l'affichage
 * \param r Un SDL_Renderer qui est le rendu du jeu
 */
void display_tuiles(ListeTuiles* l, Graphismes* g, Jeu* j, SDL_Renderer* r);

/**
 * \brief Fonction d'affichage de la pioche du jeu
 * \param g Un Graphismes qui contient les textures du jeu
 * \param zoom Le zoom pour le rendu du plateau de Jeu
 * \param r Un SDL_Renderer qui est le rendu du jeu
 */
void display_pioche(Graphismes* g, double zoom, SDL_Renderer* r);

/**
 * \brief Fonction d'affichage des meeples sous la forme de rond
 * \param t Une Tuile qui contient un meeple à afficher
 * \param zoom Un flottant qui est le zoom du jeu
 * \param j Le Joueur à qui appartient le Meeple
 * \param r L'espace de rendu du jeu
 */
void display_meeples(Tuile* t, double zoom, Joueur* j, SDL_Renderer* r);

/**
 * \brief Fonction de chargement d'une texture
 * \param path le chemin relatif vers l'image
 * \param r Un SDL_Renderer qui est le rendu du jeu
 * \return Une SDL_Texture qui est une texture qui contient l'image souhaitée
 */
SDL_Texture* load_texture(const char* path, SDL_Renderer* r);

/**
 * \brief Fonction d'affichage d'une texture sur le rendu du jeu
 * \param t Une SDL_Texture à afficher
 * \param x Un entier qui est la position de la texture sur l'axe x
 * \param y Un entier qui est la position de la texture sur l'axe y
 * \param rotation Un entier qui est la rotation de la tuile sur elle-même
 * \param zoom Un flottant qui est le zoom d'affichage du plateau de jeu
 * \param r Un SDL_Renderer qui est l'espace de rendu pour la texture
 */
void apply_texture(SDL_Texture* t, int x, int y, int rotation, double zoom, SDL_Renderer* r);

/**
 * \brief Fonction pour l'affichage de texte à l'écran
 * \param r L'espace de rendu du jeu
 * \param x La position sur l'axe x du texte
 * \param y La position sur l'axe y du texte
 * \param w La largeur du texte
 * \param h La hauteur du texte
 * \param color Une SDL_Color pour choisir la couleur
 * \param text Le texte à afficher
 * \param font La police d'écriture
 */
void apply_text(SDL_Renderer* r, int x, int y, int w, int h, SDL_Color color, const char* text, TTF_Font* font);

#endif
