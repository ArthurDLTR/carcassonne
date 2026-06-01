/**
 * \file jeu.h
 * \brief Structure Jeu qui contient les informations pour Carcassonne
 */

#ifndef JEU_H
#define JEU_H

#define NB_TUILES 24
#define PIOCHE_POS_X 5
#define PIOCHE_POS_Y 5

#include "liste_tuiles.h"
#include "joueur.h"

/**
 * \brief Structure Jeu pour stocker les informations logiques nécessaires au fonctionnement du jeu 
 */
typedef struct jeu {
    ListeTuiles* plateau; /**< Une liste de Tuile pour représenter le plateau du jeu */
    ListeTuiles* pioche; /**< Une liste de Tuile pour représenter la pioche du jeu */
    Joueur** joueurs; /**< Un tableau de Joueur pour stocker les informations des différents joueurs de la partie */
    int idx_joueur_actif; /**< Un entier qui est l'indice du joueur en train de jouer */
    int nb_joueurs; /**< Un entier qui est le nombre de joueur de la partie, défini par la valeur donnée en paramètre au lancement du jeu */
    double zoom; /**< Un flottant qui est le zoom d'affichage pour les pièces du jeu */
    int place_meeple; /**< Un booléen pour savoir si le joueur actif est en train de placer un meeple ou non */
    int idx_zone_meeple; /**< Un entier qui est l'indice de la zone où le meeple est placé */
} Jeu; 

/**
 * \brief Fonction d'initialisation d'un jeu
 * \param nb_joueurs Un entier qui est le nombre de participant à la partie
 * \param nb_ordis Un entier qui est le nombre d'ordinateurs participant à la partie
 */
Jeu *creer_jeu(int nb_joueurs, int nb_ordis);

/**
 * \brief Fonction de libération mémoire d'une structure Jeu
 * \param g Une structure Jeu à libérer
 */
void destroy_jeu(Jeu *g);

/**
 * \brief Getter du nombre de joueurs dans la partie active
 * \param g Un Jeu
 * \return Un entier qui est le nombre de joueur de la partie
 */
int get_nb_joueurs(Jeu *g);

/**
 * \brief Getter de l'indice du joueur actif
 * \param g Une structure Jeu
 * \return un entier qui est l'indice du joueur en cours
 */
int get_idx_joueur_actif(Jeu *g);

/**
 * \brief Getter du joueur actif
 * \param g Une structure Jeu 
 * \return Un Joueur qui est le joueur qui est en train de jouer
 */
Joueur *get_joueur_actif(Jeu *g);

/**
 * \brief Fonction pour récupérer un Joueur du Jeu en fonction de son indice
 * \param idx Un entier qui est l'indice du Joueur
 * \return Un Joueur qui est celui à qui correspond l'indice
 */
Joueur* get_joueur_by_idx(Jeu* j, int idx);

/**
 * \brief Getter du plateau de jeu
 * \param j Une structure Jeu dont on souhaite récupérer le plateau
 * \return Une ListeTuiles qui est le plateau de jeu
 */
ListeTuiles* get_plateau(Jeu* j);

/**
 * \brief Getter de la pioche du jeu
 * \param j Une structure Jeu dont on souhaite récupérer la pioche
 * \return Une ListeTuiles qui est la pioche du jeu
 */
ListeTuiles* get_pioche(Jeu* j);

/**
 * \brief Fonction pour passer au joueur suivant
 * \param g Une structure Jeu
 */
void passer_au_suivant(Jeu *g);

/**
 * \brief Fonction de mise à jour de la position sur l'axe y de la pièce en train d'être jouer
 * \param j Un Jeu qui contient la pièce qui est en train d'être jouée
 * \param dist Un entier qui est la distance de déplacement d'une Tuile
 */
void update_pos_y(Jeu* j, int dist);

/**
 * \brief Fonction de mise à jour de la position sur l'axe x de la pièce en train d'être jouer
 * \param j Un Jeu qui contient la pièce qui est en train d'être jouée
 * \param dist Un entier qui est la distance de déplacement d'une Tuile
 */
void update_pos_x(Jeu* j, int dist);

/**
 * \brief Fonction pour tester si le joueur a la possibilité de placer sa tuile
 * \param j Une structure Jeu qui contient la tuile à jouer sur le plateau
 */
void jouer_tuile(Jeu* j);

/**
 * \brief Fonction pour tester si le joueur a la possibilité de placer son meeple
 * \param j Une structure Jeu qui contient le meeple à jouer sur la tuile
 */
void placer_meeple(Jeu* j);

/**
 * \brief Fonction pour passer la phase de placement d'un Meeple
 * \param j Un Jeu qui est celui auquel est en train de jouer le Joueur
 */
void placer_no_meeple(Jeu* j);

/**
 * \brief Fonction pour modifier l'indice de la zone sur laquelle le meeple peut être placé
 * \param j Une structure Jeu qui est celui ou on cherche à placer un meeple
 */
void change_meeple_place(Jeu* j);

/**
 * \brief Fonction de rotation de la tuile en train d'être jouer
 * \param j Le Jeu dont on souhaite tourner la tuile active
 */
void rotate_tuile(Jeu* j);

/**
 * \brief Fonction de mise à jour de la valeur du champ zoom
 * \param j Le Jeu à mettre à jour
 * \param x Un flottant qui est la nouvelle valeur du zoom
 */
void update_zoom(Jeu* j, double x);

/**
 * \brief Fonction pour récupérer la valeur du champ zoom
 * \param j Un Jeu dont on souhaite connaître le zoom
 */
double get_zoom(Jeu* j);

/**
 * \brief Fonction de mise à jour de l'indice de la zone du meeple sur la tuile active
 * \param j Un Jeu qui contient les tuiles et les meeples
 */
void update_zone(Jeu* j);

/**
 * \brief Fonction getter pour la zone du meeple
 * \param j Un jeu qui contient les tuiles et les meeples
 * \return Un entier qui est l'indice de la zone active du Meeple
 */
int get_zone(Jeu* j);

/**
 * \brief Fonction getter de l'état du tour du Jouer
 * \param j Un Jeu qui contient les Joueurs
 * \return Un booléen qui est à 0 si le joueur est en train de placer la tuile, à 1 si le joueur est en train de placer son meeple
 */
int get_turn_state(Jeu* j);

/**
 * \brief Fonction de création de la pioche du Jeu
 * \param j Un Jeu dont on souhaite initialiser la pioche
 * \return Une ListeTuile qui est la pioche du Jeu
 */
ListeTuiles* init_pioche();

/**
 * \brief Fonction de création du plateau de Jeu
 * \param j Un Jeu dont on souhaite initialiser le plateau
 * \return Une Liste Tuile avec les tuiles de départ du plateau
 */
ListeTuiles* init_plateau();

/**
 * \brief Fonction pour vérifier si des points sont marqués à la suite de la pose d'une tuile
 * \param j Un Jeu qui est celui où on compte les points marqués
 */
void check_scoring(Jeu* j);

/**
 * \brief Fonction pour récupérer un chemin complet en partant de la dernière tuile posée
 * \param j Un Jeu qui contient le plateau et le chemin
 * \param l Une ListeTuiles qui est le chemin que l'on va obtenir
 * \return Une ListeTuiles qui est le chemin complet
 */
ListeTuiles* chemin_complet(Jeu* j, ListeTuiles* l);

/**
 * \brief Fonction pour savoir si l'abbaye est entourée
 * \param l Une ListeTuiles qui est le contenu du plateau
 * \param x Un entier qui est la position sur l'axe x de l'abbaye
 * \param y Un entier qui est la position sur l'axe y de l'abbaye
 * \return un booléen pour savoir si l'abbaye est correctement entourée
 */
int abbaye_complete(ListeTuiles* l, int x, int y);

/**
 * \brief Fonction pour marquer les points des meeples sur un chemin complet
 * \param j Un Jeu 
 * \param l Une ListeTuiles qui est le chemin complet
 * \param score Un entier qui est le score marqué par les Joueurs qui ont un Meeple sur ce chemin
 */
void scoring_chemin(Jeu* j, ListeTuiles* l, int score);

#endif
