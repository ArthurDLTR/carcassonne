/**
 * \file liste_tuiles.h
 * \brief Structure de liste chaînée de Tuile pour gérer la pioche et le plateau du jeu au cours de la partie 
 */

#ifndef LISTE_TUILES_H
#define LISTE_TUILES_H

#include "tuile.h"

/**
 * \brief Liste chaînée pour gérer de manière dynamique les Tuile du jeu et utilisée pour représentée la pioche et le plateau
 */
typedef struct liste {
    Tuile* t; /**< Une Tuile qui est le premier élément de la liste */
    struct liste* next; /**< Un pointeur vers l'élément suivant de la liste */
} ListeTuiles;

// Gettters pour les ListeTuiles

/**
 * \brief Fonction pour avoir une liste vide en cas d'initialisation d'une liste
 * \return Une ListeTuiles vide 
 */
ListeTuiles* liste_vide(void);

/**
 * \brief Getter de la Tuile en tête de la liste
 * \param l Une ListeTuiles
 * \return Une Tuile qui est en tête de la liste
 */
Tuile* get_tuile(ListeTuiles* l);

/**
 * \brief Getter de la suite de la liste
 * \param l Une ListeTuile 
 * \return Une ListeTuile qui est la suite de la liste en paramètre
 */
ListeTuiles* get_next(ListeTuiles* l);

/**
 * \brief Getter d'une tuile du plateau de jeu par ses coordonnées
 * \param x Un entier qui est la position de la tuile sur l'axe x
 * \param y Un entier qui est la position de la tuile sur l'axe y
 * \param l Une ListeTuiles qui est la liste qui modélise le plateau
 * \return Une Tuile qui correspond aux coordonnées x,y
 */
Tuile* get_tuile_at(int x, int y, ListeTuiles* l);

/**
 * \brief Getter de la taille de la liste
 * \param l Une ListeTuiles dont on souhaite connaître la taille
 * \return Un entier qui est la taille de la liste
 */
int size(ListeTuiles* l);

/**
 * \brief Getter pour savoir si la liste est vide ou non
 * \param l Une ListeTuiles qui est vide ou non
 * \return un booléen selon si la liste est vide ou non
 */
int is_empty(ListeTuiles* l);

// Setters pour les ListeTuiles

/**
 * \brief Fonction d'ajout d'un élément à la liste
 * \param t Une Tuile à ajouter en tête de liste
 * \param l Une ListeTuile à laquelle on souhaite ajouter un élément
 * \return Une ListeTuile qui est la liste à laquelle on a ajouté l'élément
 */
ListeTuiles* add_tuile(Tuile* t, ListeTuiles* l);

/**
 * \brief Fonction permettant de pivoter une tuile 
 * \param t Une Tuile 
 */
void pivoter_tuile(Tuile* t);

/**
 * \brief Fonction permettant de savoir si oui ou non une tuile peut être placée 
 * \param t Une tuile 
 * \param l Une liste de tuiles
 * \return Un entier (0/1) indiquant si oui ou non la tuile t de la liste l est jouable 
 */
int tuile_jouable(Tuile* t, ListeTuiles* l);

/**
 * \brief Fonction permettant de savoir si le placement d'une tuile sur le plateau est possible 
 * \param t Une tuile 
 * \param l Une liste de tuiles
 * \return Un entier (0/1) suivant si la tuile peut être jouée d'une certaine manière à un endroit précis
 */
int placement_tuile(Tuile* t, ListeTuiles* l);

/**
 * \brief Fonction de libération de la mémoire allouée pour une liste
 * \param l Une ListeTuiles que l'on souhaite libérer
 */
void destroy_liste(ListeTuiles* l);

/**
 * \brief Fonction de visualisation d'une liste
 * \param l Une ListeTuiles à afficher
 */
void print_liste(ListeTuiles* l);

/**
 * \brief Fonction pour connaitre le nombre de fins dans un chemin
 * \param l Une ListeTuiles qui est le chemin de Tuile
 * \return Un entier qui est le nombre de fins du chemin
 */
int nb_fins(ListeTuiles* l);

#endif


















