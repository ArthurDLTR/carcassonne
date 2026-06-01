/**
 * \file joueur.h
 * \brief Structure Joueur pour gérer le fonctionnement des joueurs dans Carcassonne
 */

#ifndef JOUEUR_H
#define JOUEUR_H

#define NB_MEEPLE 8

#include "meeple.h"
#include "tuile.h"
#include <SDL2/SDL.h>

/**
 * \brief Structure pour les informations relatives à un joueur
 */
typedef struct joueur {
    int nb_meeples; /*!< Le nombre de meeples restants au joueur */
    int ordi; /*!< Booléen pour savoir si le joueur est contrôlé par l'ordinateur */
    int score; /*!< Le score du joueur pendant la partie */
    SDL_Color color; /*!< La couleur du Joueur */
    Meeple* meeples[NB_MEEPLE]; /*!< Les meeples du joueur */
} Joueur;

/**
 * \brief Création d'un joueur
 * \param nb_meeples Le nombre de meeples initial du joueur
 * \param ordi Le booléen pour savoir si le joueur est contrôlé par un ordinateur
 * \param score Le score initial du joueur
 * \return Un pointeur vers le joueur créé
 */
Joueur *create_joueur(int nb_meeples, int ordi, int score);

/**
 * \brief Getter du nombre restant du joueur
 * \param joueur Une structure Joueur
 * \return Le nombre de meeple restant au joueur
 */
int get_nb_meeples(Joueur *joueur);

/**
 * \brief Getter pour connaître si le joueur est contrôlé par ordinateur
 * \param joueur Une structure Joueur
 * \return Un booléen pour savoir si le joueur est contrôlé par l'ordinateur
 */
int get_ordi(Joueur *joueur);

/**
 * \brief Getter du score du joueur
 * \param joueur Une structure joueur
 * \return Un entier qui est le score du joueur
 */
int get_score(Joueur *joueur);

/**
 * \brief Setter pour le score du joueur
 * \param j Le Joueur qui marque des points
 * \param score Un entier qui est la quantité de points marqués
 */
void set_score(Joueur* j, int score);

/**
 * \brief Fonction de libération de la mémoire pour une structure Joueur
 * \param joueur Un structure Joueur
 */
void destroy_joueur(Joueur *joueur);

/**
 * \brief Fonction pour jouer un Meeple sur une Tuile
 * \param joueur Un Joueur qui place son meeple
 * \return un Meeple du Joueur s'il lui en reste
 */
Meeple* play_meeple(Joueur* joueur);

/**
 * \brief Fonction pour récupérer un Meeple
 * \param joueur Le Joueur qui récupère un de ses Meeples
 */
void recup_meeple(Joueur* joueur);

/**
 * \brief Fonction pour avoir un meeple en fonction de son indice dans les Meeples du Joueur
 * \param joueur Un Joueur dont on souhaite récupérer un Meeple
 * \param idx Un entier qui est l'indice du Meeple souhaité
 * \return Un Meeple qui appartient au Joueur
 */
Meeple* get_meeple_by_id(Joueur* joueur, int idx);

/**
 * \brief Fonction pour placer le meeple dans une zone donnée
 * \param joueur Un Joueur qui place son Meeple
 * \param t Une Tuile où le Joueur place son Meeple
 * \param idx_zone Un entier qui est l'indice de la zone de la Tuile où le Meeple va être placé
 */
void placement_meeple(Joueur* joueur, Tuile* t, int idx_zone);

/**
 * \brief Fonction pour récupérer la couleur d'un Joueur
 * \param j Un Joueur
 * \return Un SDL_Color qui est la couleur d'un Joueur
 */
SDL_Color get_color(Joueur* j);

#endif
