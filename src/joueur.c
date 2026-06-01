/**
 * \file joueur.c
 * \brief Fichier des fonctions de la structure Joueur
 * \version 0.1
 * \date 28 Mai 2026
 */

#include "joueur.h"
#include <stdio.h>
#include <stdlib.h>

/* typedef struct joueur {
    int nb_meeples;
    int ordi; // Savoir si le joueur doit jouer ou s'il est contrôlé par un ordi
    int score;
} Joueur;*/

/* DEBUT SETTERS */

Joueur *create_joueur(int id, int ordi, int score) {
    Joueur *new_joueur=malloc(sizeof(Joueur));
    if(!new_joueur)
    {
        return NULL;
    }

    new_joueur->nb_meeples = NB_MEEPLE;
    new_joueur->ordi=ordi;
    new_joueur->score=score;
    new_joueur->color.r = rand() % 235 + 20;
    new_joueur->color.g = rand() % 235 + 20;
    new_joueur->color.b = rand() % 235 + 20;
    new_joueur->color.a = 0;

    for (int i = 0; i < NB_MEEPLE; i++){
        new_joueur->meeples[i] = create_meeple(id);
    }

    return new_joueur;
}

void destroy_joueur(Joueur *joueur) {
    if (joueur) {
        free(joueur);
    }
}

/* FIN SETTERS*/

/*DEBUT GETTERS*/

int get_nb_meeples(Joueur *joueur) {
    if (!joueur)
    {
        return -1;
    }

    return joueur->nb_meeples;
}

int get_ordi(Joueur *joueur) {
    if(!joueur)
    {
        return -1;
    }

    return joueur->ordi;
}

int get_score(Joueur *joueur) {
    if(!joueur)
    {
        return 0;
    }

    return joueur->score;
}

void set_score(Joueur* j, int score){
    j->score += score;
}

Meeple* play_meeple(Joueur* joueur){
    if (joueur->nb_meeples > 0){
        return joueur->meeples[NB_MEEPLE - joueur->nb_meeples];
    }
    return NULL;
}

void recup_meeple(Joueur* joueur){
    joueur->nb_meeples++;
}

Meeple* get_meeple_by_id(Joueur* joueur, int idx){
    return joueur->meeples[idx];
}

void placement_meeple(Joueur* joueur, Tuile* t, int idx_zone){
    Meeple* m = play_meeple(joueur);
    set_meeple(t, m);
    place_meeple(m, get_tuile_id(t), idx_zone);
    joueur->nb_meeples--;
}

SDL_Color get_color(Joueur* j){
    return j->color;
}

/*FIN GETTERS*/
