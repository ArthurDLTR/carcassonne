/**
 * \file tuile.h
 * \brief Structure Tuile pour représenter les tuiles de terrain qui constitue le plateau du jeu
 */

#ifndef TUILE_H
#define TUILE_H

#define TILE_SIZE 110

#include "meeple.h"
#include "zone_type.h"

/**
 * \brief Macros utiles pour les bords des tuiles
 */
#define NORD 0
#define EST 1
#define SUD 2
#define OUEST 3


/**
 * \brief Structure Tuile pour représenter les tuiles du jeu
 */
typedef struct tuile {
    int x; /**< Un entier qui symbolise la position de la tuile sur l'axe x */
    int y; /**< Un entier qui symbolise la position de la tuile sur l'axe y */
    int size; /**< Un entier qui symbolise la taille en hauteur et en largeur de la tuile */
    int blason; /**< Un booléen pour savoir si la tuile possède un blason ou non */
    int id; /**< Un entier qui symbolise un identifiant du motif de la tuile */
    Meeple* m; /**< Une structure Meeple qui est un pointeur vers le meeple qui est posé sur la tuile s'il y en a un */
    ZoneType* types_zones; /**< Tableau des types de chaque zone interne (max 4 différentes par tuile)  */
    int nb_zones; /**< Un entier qui symbolise l'identifiant du type de la zone centrale de la tuile */
    int bords[4]; /**< Tableau des identifiants des zones sur les bords de la tuile */
    int meeple_zone; /**< Un entier représentant l'identifiant de la zone où se trouve le meeple */
    int fin_chemin; /** Un entier qui permet de savoir si la tuile contient une fin de route (0 ou 1 et il y en a max 1 pour une tuile) */
    int rotation; /**< Un entier qui est la rotation de la Tuile */
} Tuile;


/**
 * \brief Fonction qui initialise le pattern de chaque tuile 
 * \param t Une tuile dont on souhaite obtenir le pattern
 */
void init_pattern_tuile(Tuile* t);


/**
 * \brief Fonction d'initialisation d'une Tuile
 * \param x Un entier qui est la position de la tuile sur l'axe x
 * \param y Un entier qui est la position de la tuile sur l'axe y
 * \param size Un entier qui est la hauteur et la largeur de la tuile
 * \param id Un entier qui est l'identifiant du motif de la tuile
 * \return Une tuile initialisée avec les valeurs données
 */
Tuile *create_tuile(int x, int y, int size, int id);

/**
 * \brief Getter de la position sur l'axe x
 * \param tuile Une tuile dont on souhaite connaître l'axe x
 * \return Un entier qui est la position de la tuile sur l'axe x
 */
int get_position_x(Tuile *tuile);

/**
 * \brief Getter de la position sur l'axe y d'une tuile
 * \param tuile Une tuile
 * \return Un entier qui est la position de la tuile sur l'axe y
 */
int get_position_y(Tuile *tuile);

/**
 * \brief Getter de la présence d'un blason 
 * \param tuile Une tuile 
 * \return Un booléen qui permet de savoir si la pièce possède un blason
 */
int get_blason(Tuile *tuile);

/**
 * \brief Getter de la taille en largeur et en hauteur
 * \param tuile Une tuile
 * \return Un entier qui est la largeur et la hauteur de la tuile
 */
int get_size(Tuile *tuile);

/**
 * \brief Getter de l'identifiant du motif d'une tuile
 * \param tuile une pièce
 * \return Un entier qui est l'identifiant du motif de la tuile
 */
int get_tuile_id(Tuile *tuile);

/**
 * \brief Getter de la présence d'une fin de chemin
 * \param tuile une pièce
 * \return Un booléen qui permet de savoir si la pièce possède un blason
 */
int get_fin_chemin(Tuile *tuile);

/**
 * \brief Getter du Meeple de la tuile
 * \param tuile Une tuile
 * \return Un booléen qui permet de savoir si la pièce possède un blason
 */
Meeple* get_meeple(Tuile *tuile);

/**
 * \brief Getter de la rotation d'une Tuile
 * \param t Une Tuile
 * \return Un entier qui est sa rotation en degré
 */
int get_rotation(Tuile* t);

/**
 * \brief Setter pour attribuer ou retirer un Meeple
 * \param tuile Une tuile dont on souhaite modifier le Meeple
 */
void set_meeple(Tuile *tuile, Meeple *meeple);

/**
 * \brief Fonction de visualisation d'une liste
 * \param t Une Tuile dont on souhaite afficher les informations 
 */
void print_tuile(Tuile* t);

/**
 * \brief Setter de la position en y d'une Tuile
 * \param tuile Une Tuile dont on souhaite modifier la position
 * \param dist Un entier qui indique la direction dans laquelle la Tuile doit être déplacée
 */
void set_position_y(Tuile* tuile, int dist);

/**
 * \brief Setter de la position en x d'une Tuile
 * \param tuile Une Tuile dont on souhaite modifier la position
 * \param dist Un entier qui indique la direction dans laquelle la Tuile doit être déplacée
 */
void set_position_x(Tuile* tuile, int dist);

/**
 * \brief Setter de la rotation d'une Tuile
 * \param t Une Tuile à tourner
 */
void set_rotation(Tuile* t);

/**
 * \brief Fonction pour récupérer l'indice de la zone suivante disponible sur la Tuile
 * \param t Une tuile dont on cherche à savoir la zone suivante
 * \return Un entier qui est l'indice de la zone
 */
int get_next_zone(Tuile* t);

/**
 * \brief Fonction pour modifier la zone du meeple
 * \param t Une tuile à mettre à jour
 * \param x Un entier qui est le nouvel indice de zone
 */
void set_zone_meeple(Tuile* t, int x);

/**
 * \brief Fonction pour récupérer la zone occupée de la tuile
 * \param t Une tuile qui est la tuile dont on cherche à savoir la zone occupée
 * \return Un entier qui est l'indice de la zone occupée par le meeple
 */
int get_zone_meeple(Tuile* t);

/**
 * \brief Fonction de libération de la mémoire d'une tuile
 * \param t Une Tuile dont on souhaite libérer la mémoire allouée
 */
void destroy_tuile(Tuile* t);

/**
 * \brief Fonction pour récupérer le bord de la tuile selon son orientation
 * \param t Une Tuile
 * \param dir Un entier qui est la direction du bord qu'on cherche à obtenir
 * \return Un ZoneType qui correspond au bord dans la direction
 */
ZoneType get_bord(Tuile* t, int dir);

/**
 * \brief Fonction pour récupérer le côté qui correspond à une direction
 * \param t Une Tuile tournée ou non
 * \param dir Un entier qui est la direction qu'on souhaite connaître
 * \return Un entier qui est le bord orienté dans la direction donnée
 */
int get_idx_side(Tuile* t, int dir);

/**
 * \brief Fonction pour savoir si la tuile contient de la ville
 * \param t Une Tuile qui contient potentiellement une zone de ville
 * \return Un booléen pour savoir si la tuile contient de la ville
 */
int contient_ville(Tuile* t);

/**
 * \brief Fonction pour savoir si la tuile contient un chemin
 * \param t Une Tuile qui contient potentiellement un chemin
 * \return un booléen pour savoir si la tuile contient un chemin
 */
int contient_chemin(Tuile* t);

/**
 * \brief Fonction pour savoir si la tuile contient une abbaye
 * \param t Une Tuile qui contient potentiellement une abbaye
 * \return un booléen pour savoir si la tuile contient une abbaye
 */
int contient_abbaye(Tuile* t);

/**
 * \brief Fonction pour récupérer le type de zone à un indice donné
 * \param t Une Tuile 
 * \param idx Un entier qui est l'indice
 * \return Un entier qui est le type de zone à l'indice donné
 */
int get_zone_tuile(Tuile* t, int idx);

#endif
