/**
 * \file joueur.c
 * \brief Fichier des fonctions de la structure Meeple
 * \version 0.1
 * \date 28 Mai 2026
 */

#include <stdlib.h>
#include <stdio.h>
#include "meeple.h"
#include "tuile.h"

Meeple* create_meeple(int id_j){
    Meeple* new_meeple = malloc(sizeof(Meeple));
    if(new_meeple == NULL){
        return NULL ;
    }
    new_meeple->id_joueur = id_j;
    new_meeple->id_tuile = -1; // Pas encore sur le plateau 
    new_meeple->zone_index = -1; // Pas de zone 

    return new_meeple;
}

void place_meeple(Meeple* m, int id_tuile, int index_zone){
    if (m == NULL){
        return;
    }
    
    m->id_tuile = id_tuile;
    m->zone_index = index_zone;

    // set_meeple(t,m);

}

void collect_meeple(Meeple* m){
    if (m == NULL){
        return;
    } 

    // if (m->id_tuile >= 0) {
    //     set_meeple(m->id_tuile, m);
    // }

    m->id_tuile = -1;
    m->zone_index = -1;
}

// Getters 

int get_meeple_player_id(Meeple* m) {
    return m->id_joueur;
}

int get_meeple_tuile(Meeple* m) {
    if(m == NULL){
        return -1;
    }
    return m->id_tuile;
}

int get_meeple_zone(Meeple* m) {
    if(m == NULL){
        return -1;
    }
    return m->zone_index;
}

void print_meeple(Meeple* m){
    printf("Meeple : id joueur %d, id_tuile %d, zone index %d\n", m->id_joueur, m->id_tuile, m->zone_index);
}
