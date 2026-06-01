/**
 * \file tuile.c
 * \brief Fichier des fonctions de la structure Tuile
 * \version 0.1
 * \date 28 Mai 2026
 */

#include <stdlib.h>
#include <stdio.h>
#include "tuile.h"

/* DEBUT SETTERS */

void init_pattern_tuile(Tuile* t){
    if (t == NULL){
        return;
    }
    // Initialisation par défaut
    t->meeple_zone = -1;

    switch(t->id) {
        // Tuile A 
        case 0: 
            // Définition des zones internes de la tuile 
            t->types_zones = malloc(sizeof(ZoneType) * 2);
            t->nb_zones = 2;
            t->types_zones[0] = ABBAYE;
            t->types_zones[1] = ROUTE;
            
            // On relie les types de zones aux 12 bords de la tuile
            t->bords[NORD] = PRAIRIE; // Bords Nord -> Prairie
            t->bords[EST] = PRAIRIE; // Bords Est -> Prairie 
            t->bords[SUD] = ROUTE; // Bords Sud -> Route
            t->bords[OUEST] = PRAIRIE; // Bords Ouest -> Prairie

            t->fin_chemin = 1;
            break;

        // Tuile B
        case 1: 
            t->types_zones = malloc(sizeof(ZoneType));
            t->nb_zones = 1;
            t->types_zones[0] = ABBAYE;

            t->bords[NORD] = PRAIRIE;
            t->bords[EST] = PRAIRIE;
            t->bords[SUD] = PRAIRIE;
            t->bords[OUEST] = PRAIRIE;
            break;
        
        // Tuile C
        case 2:
            t->types_zones = malloc(sizeof(ZoneType));
            t->nb_zones = 1;
            t->types_zones[0] = VILLE;

            t->bords[NORD] = VILLE;
            t->bords[EST] = VILLE;
            t->bords[SUD] = VILLE;
            t->bords[OUEST] = VILLE;

            t->blason = 1; // La tuile possède un blason 
            break;
        
        // Tuile D
        case 3:
            t->types_zones = malloc(sizeof(ZoneType) * 2);
            t->nb_zones = 2;
            t->types_zones[0] = VILLE;
            t->types_zones[1] = ROUTE;

            t->bords[NORD] = VILLE;
            t->bords[EST] = ROUTE;
            t->bords[SUD] = PRAIRIE;
            t->bords[OUEST] = ROUTE;

            break;

        // Tuile E
        case 4:
            t->types_zones = malloc(sizeof(ZoneType));
            t->nb_zones = 1;
            t->types_zones[1] = VILLE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = PRAIRIE;
            t->bords[SUD] = PRAIRIE;
            t->bords[OUEST] = PRAIRIE;

            break;
        
        // Tuile F
        case 5:
            t->types_zones = malloc(sizeof(ZoneType));
            t->nb_zones = 1;
            t->types_zones[0] = VILLE;
            
            t->bords[NORD] = PRAIRIE;
            t->bords[EST] = VILLE;
            t->bords[SUD] = PRAIRIE;
            t->bords[OUEST] = VILLE;

            t->blason = 1;
            break;

        // Tuile G
        case 6:
            t->types_zones = malloc(sizeof(ZoneType));
            t->nb_zones = 1;
            t->types_zones[0] = VILLE;
            
            t->bords[NORD] = PRAIRIE;
            t->bords[EST] = VILLE;
            t->bords[SUD] = PRAIRIE;
            t->bords[OUEST] = VILLE;

            break;

        // Tuile H 
        case 7:
            t->types_zones = malloc(sizeof(ZoneType) * 2);
            t->nb_zones = 2;
            t->types_zones[0] = VILLE;
            t->types_zones[1] = VILLE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = PRAIRIE;
            t->bords[SUD] = VILLE;
            t->bords[OUEST] = PRAIRIE;

            break;

        // Tuile I
        case 8:
            t->types_zones = malloc(sizeof(ZoneType) * 2);
            t->nb_zones = 2;
            t->types_zones[0] = VILLE;
            t->types_zones[1] = VILLE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = PRAIRIE;
            t->bords[SUD] = PRAIRIE;
            t->bords[OUEST] = VILLE;

            break;

        // Tuile J
        case 9:
            t->types_zones = malloc(sizeof(ZoneType) * 2);
            t->nb_zones = 2;
            t->types_zones[0] = ROUTE;
            t->types_zones[1] = VILLE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = ROUTE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = PRAIRIE;

            break;

        // Tuile K
        case 10:
            t->types_zones = malloc(sizeof(ZoneType) * 2);
            t->nb_zones = 2;
            t->types_zones[0] = VILLE;
            t->types_zones[1] = ROUTE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = PRAIRIE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = ROUTE;

            break;

        // Tuile L
        case 11:
            t->types_zones = malloc(sizeof(ZoneType) * 4);
            t->nb_zones = 4;
            t->types_zones[0] = VILLE;
            t->types_zones[1] = ROUTE;
            t->types_zones[2] = ROUTE;
            t->types_zones[3] = ROUTE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = ROUTE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = ROUTE;

            t->fin_chemin = 1; // La tuile possède une fin de chemin

            break;
            
        // Tuile M
        case 12:
            t->types_zones = malloc(sizeof(ZoneType));
            t->nb_zones = 1;
            t->types_zones[0] = VILLE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = VILLE;
            t->bords[SUD] = PRAIRIE;
            t->bords[OUEST] = PRAIRIE;

            t->blason = 1; // La tuile possède un blason

            break;

        // Tuile N
        case 13:
            t->types_zones = malloc(sizeof(ZoneType) * 1);
            t->nb_zones = 1;
            t->types_zones[0] = VILLE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = VILLE;
            t->bords[SUD] = PRAIRIE;
            t->bords[OUEST] = PRAIRIE;

            break;
        
        // Tuile O
        case 14:
            t->types_zones = malloc(sizeof(ZoneType) * 2);
            t->nb_zones = 2;
            t->types_zones[0] = VILLE;
            t->types_zones[1] = ROUTE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = ROUTE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = VILLE;

            t->blason = 1; // La tuile possède un blason

            break;

        // Tuile P
        case 15:
            t->types_zones = malloc(sizeof(ZoneType) * 2);
            t->nb_zones = 2;
            t->types_zones[0] = VILLE;
            t->types_zones[1] = ROUTE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = ROUTE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = VILLE;

            break;

        // Tuile Q
        case 16:
            t->types_zones = malloc(sizeof(ZoneType));
            t->nb_zones = 1;
            t->types_zones[0] = VILLE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = VILLE;
            t->bords[SUD] = PRAIRIE;
            t->bords[OUEST] = VILLE;

            t->blason = 1;

            break;

        // Tuile R
        case 17:
            t->types_zones = malloc(sizeof(ZoneType));
            t->nb_zones = 1;
            t->types_zones[0] = VILLE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = VILLE;
            t->bords[SUD] = PRAIRIE;
            t->bords[OUEST] = VILLE;

            break;

        // Tuile S
        case 18:
            t->types_zones = malloc(sizeof(ZoneType) * 2);
            t->nb_zones = 2;
            t->types_zones[0] = VILLE;
            t->types_zones[1] = ROUTE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = VILLE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = VILLE;

            t->blason = 1;

            break;

        // Tuile T
        case 19:
            t->types_zones = malloc(sizeof(ZoneType) * 2);
            t->nb_zones = 2;
            t->types_zones[0] = VILLE;
            t->types_zones[1] = ROUTE;
            
            t->bords[NORD] = VILLE;
            t->bords[EST] = VILLE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = VILLE;

            break;

        // Tuile U
        case 20:
            t->types_zones = malloc(sizeof(ZoneType));
            t->nb_zones = 1;
            t->types_zones[0] = ROUTE;
            
            t->bords[NORD] = ROUTE;
            t->bords[EST] = PRAIRIE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = PRAIRIE;

            break;

        // Tuile V
        case 21:
            t->types_zones = malloc(sizeof(ZoneType));
            t->nb_zones = 1;
            t->types_zones[0] = ROUTE;
            
            t->bords[NORD] = PRAIRIE;
            t->bords[EST] = PRAIRIE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = ROUTE;

            break;

        // Tuile W
        case 22:
            t->types_zones = malloc(sizeof(ZoneType) * 3);
            t->nb_zones = 3;
            t->types_zones[0] = ROUTE;
            t->types_zones[1] = ROUTE;
            t->types_zones[2] = ROUTE;
            
            t->bords[NORD] = PRAIRIE;
            t->bords[EST] = ROUTE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = ROUTE;

            t->fin_chemin = 1;

            break;

        // Tuile X
        case 23:
            t->types_zones = malloc(sizeof(ZoneType) * 4);
            t->nb_zones = 4;
            t->types_zones[0] = ROUTE;
            t->types_zones[1] = ROUTE;
            t->types_zones[2] = ROUTE;
            t->types_zones[3] = ROUTE;
            
            t->bords[NORD] = ROUTE;
            t->bords[EST] = ROUTE;
            t->bords[SUD] = ROUTE;
            t->bords[OUEST] = ROUTE;

            t->fin_chemin = 1;

            break;    
    }
}

Tuile *create_tuile(int x, int y, int size, int id){
    Tuile *new_tuile = malloc(sizeof(Tuile));
    
    if(new_tuile == NULL){
        return NULL;
    }

    new_tuile->x = x;
    new_tuile->y = y;
    new_tuile->size = size;
    new_tuile->blason = 0;
    new_tuile->id = id;
    new_tuile->m = NULL; // Tuile vide au départ
    new_tuile->rotation = 0;
    new_tuile->fin_chemin = 0;
    new_tuile->meeple_zone = 0;
    new_tuile->nb_zones = 0;

    // On remplit les bords, les types de zones, le blason et la fin de chemin selon l'identifiant
    init_pattern_tuile(new_tuile);

    return new_tuile;
}

void set_meeple(Tuile *tuile, Meeple *meeple){
    tuile->m = meeple;
}


void set_position_y(Tuile* tuile, int dist){
    if(tuile != NULL){
        tuile->y += dist;
    }
}

void set_position_x(Tuile* tuile, int dist){
    if(tuile != NULL){
        tuile->x += dist;
    }
}

void set_rotation(Tuile * t){
    t->rotation = (t->rotation + 90) % 360;
}

/* FIN SETTERS*/


/*DEBUT GETTERS*/

int get_position_x(Tuile *tuile){
    if(tuile == NULL){
        return -1;
    }

    return tuile->x;

}

int get_position_y(Tuile *tuile){
    if(tuile == NULL){
        return -1;
    }

    return tuile->y;
}

int get_blason(Tuile *tuile){
    if(tuile == NULL){
        return -1;
    }

    return tuile->blason;

}

int get_size(Tuile *tuile){
    if(tuile == NULL){
        return -1;
    }

    return tuile->size;

}

int get_tuile_id(Tuile *tuile){
    if(tuile == NULL){
        return -1;
    }

    return tuile->id;

}

int get_fin_chemin(Tuile *tuile){
    if(tuile == NULL){
        return -1;
    }
    return tuile->fin_chemin;
}

// Sert à obtenir l'adresse du meeple 
Meeple* get_meeple(Tuile *tuile){
    if(tuile == NULL){
        return NULL;
    }

    return tuile->m;

}

int get_rotation(Tuile* t){
    return t->rotation;
}

void print_tuile(Tuile* t){
    printf("Id tuile : %d\nPosition : %d %d\nTaille : %d\nBlason : %d\nRotation : %d\n\n", get_tuile_id(t), get_position_x(t), get_position_y(t), get_size(t), get_blason(t), get_rotation(t));
}

int get_next_zone(Tuile* t){
    return (t->meeple_zone + 1) % t->nb_zones;
}

void set_zone_meeple(Tuile* t, int x){
    t->meeple_zone = x;
}

int get_zone_meeple(Tuile* t){
    return t->meeple_zone;
}

void destroy_tuile(Tuile* t){
    free(t->m);
    free(t->types_zones);
    free(t);
}

ZoneType get_bord(Tuile* t, int dir){
    if (t == NULL){
        return -1;
    }
    return t->bords[(dir + 4 - t->rotation / 90) % 4];
}

int get_idx_side(Tuile* t, int dir){
    if (t == NULL){
        return -1;
    }
    return (dir + 4 - t->rotation / 90) % 4;
}

int contient_ville(Tuile* t){
    for (int i = 0; i < t->nb_zones; i++){
        if (t->types_zones[i] == VILLE){
            return 1;
        }
    }
    return 0;
}

int contient_chemin(Tuile* t){
    for (int i = 0; i < t->nb_zones; i++){
        if (t->types_zones[i] == ROUTE){
            return 1;
        }
    }
    return 0;
}

int contient_abbaye(Tuile* t){
    for (int i = 0; i < t->nb_zones; i++){
        if (t->types_zones[i] == ABBAYE){
            return 1;
        }
    }
    return 0;
}

int get_zone_tuile(Tuile* t, int idx){
    return t->types_zones[idx];
}

/*FIN GETTERS*/

