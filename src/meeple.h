/**
 * \file meeple.h
 * \brief Structure Meeple pour gérer les pions des différents joueurs et leur placement au cours de la partie
 */

#ifndef MEEPLE_H
#define MEEPLE_H

#define MEEPLE_SIZE 30

/**
 * \brief Structure Meeple pour représenter les pions de chaque joueur
 */
typedef struct meeple {
    int id_joueur; /**< Un Joueur qui est celui à qui appartient le Meeple */
    int id_tuile; /**< Un entier qui est l'indice d'une Tuile */
    int zone_index; /**< Un entier qui est l'indice de la zone sur laquelle se trouve le Meeple */
} Meeple;

/**
 * \brief Fonction d'initialisation d'un Meeple
 * \param id_j Un entier qui est l'indice du propriétaire du Meeple 
 * \return Un Meeple
 */
Meeple* create_meeple(int id_j);

/**
 * \brief Fonction pour attribuer une tuile et une zone à un Meeple
 * \param m Un Meeple à placer
 * \param id_tuile Un entier qui est l'indice de la Tuile où on souhaite placer le Meeple
 * \param index_zone Un entier qui est l'indice de la zone de la Tuile
 */
void place_meeple(Meeple* m, int id_tuile, int index_zone);

/**
 * \brief Fonction pour récupérer un Meeple
 * \param m Un Meeple à récupérer
 */
void collect_meeple(Meeple* m);

// Getters 

/**
 * \brief Getter du Joueur qui possède le Meeple
 * \param m Un Meeple
 * \return Un Joueur qui est celui à qui appartient le Meeple en paramètre
 */
int get_meeple_player_id(Meeple* m);

/**
 * \brief Getter de la Tuile si le Meeple est placé sur la plateau
 * \param m Un Meeple
 * \return Une Tuile sur laquelle est placée le Meeple
 */
int get_meeple_tuile(Meeple* m);

/**
 * \brief Getter de la zone sur laquelle est placé le Meeple
 * \param m Un Meeple
 * \return Un entier qui est l'indice de la zone de la Tuile sur laquelle se trouve le Meeple
 */
int get_meeple_zone(Meeple* m);

/**
 * \brief Fonction d'affichage des informations d'un Meeple
 * \param m Un Meeple à afficher
 */
void print_meeple(Meeple* m);

#endif
