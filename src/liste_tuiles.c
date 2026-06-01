/**
 * \file liste_tuiles.c
 * \brief Fichier des fonctions de la structure Meeple
 * \version 0.1
 * \date 28 Mai 2026
 */

#include <stdlib.h>
#include <stdio.h>
#include "liste_tuiles.h"


// Getters
ListeTuiles* liste_vide(void){
    return NULL;
}

Tuile* get_tuile(ListeTuiles* l){
    return l->t;
}

ListeTuiles* get_next(ListeTuiles* l){
    return l->next;
}

Tuile* get_tuile_at(int x, int y, ListeTuiles* l){
    if(l == NULL){
        return NULL;
    }
    if(get_position_x(get_tuile(l)) == x && get_position_y(get_tuile(l)) == y){
        return get_tuile(l);
    }
    return get_tuile_at(x, y, get_next(l));
}

int size(ListeTuiles* l){
    if (is_empty(l)){
        return 0;
    }
    return 1 + size(get_next(l));
}

int is_empty(ListeTuiles* l){
    return (l == NULL);
}


// Setters
ListeTuiles* add_tuile(Tuile* t, ListeTuiles* l){
    ListeTuiles* new_l = malloc(sizeof(ListeTuiles));
    if(new_l == NULL){
        return l;
    }
    new_l->t = t;
    new_l->next = l;

    return new_l;
}

void pivoter_tuile(Tuile* t){
    if(t == NULL){
        return;
    }
    // On sauvegarde l'état initial du Nord
    int temp_N = t->bords[NORD];

    // Ouest passe en Nord
    t->bords[NORD] = t->bords[OUEST];

    // Sud passe en Ouest
    t->bords[OUEST] = t->bords[SUD];

    // Est passe en Sud
    t->bords[SUD] = t->bords[EST];

    // Nord passe en Est
    t->bords[EST] = temp_N;
}

int tuile_jouable(Tuile* t, ListeTuiles* l){
    if(t == NULL || l == NULL){
        return -1;
    }
    if(is_empty(l)){
        return 0; // Le plateau est vide donc la tuile est forcément jouable
    }
    ListeTuiles* courant = l;
    int dx[] = {0,0,1,-1}; // N,S,E,O
    int dy[] = {1,-1,0,0};
    
    while(courant != NULL){
        Tuile* t_plateau = courant->t;

        for(int i = 0; i<4; i++){
            int test_x = t_plateau->x + dx[i];
            int test_y = t_plateau->y + dy[i];

            // Cas si la case est libre 
            if(get_tuile_at(test_x, test_y, l) == NULL){
                t->x = test_x;
                t->y = test_y;

                // On essaye de placer la tuile dans toutes les rotations
                for(int r = 0; r < 4; r++){
                    if(placement_tuile(t,l) == 1){
                        return 1; // On a trouvé une solution
                    }
                    pivoter_tuile(t); // Ca n'a pas fonctionné donc on tourne 
                }
            }
        }
        courant = get_next(courant);
    }
    return 0; // Aucun emplacement valide 
}

int placement_tuile(Tuile* t, ListeTuiles* l){
    if(t == NULL || l == NULL){
        return 0;
    }
    if (get_tuile_at(get_position_x(t), get_position_y(t), l) != NULL){ // On vérifie si une Tuile ne se trouve pas déjà à cette position
        return 0;
    }
    
    Tuile* voisin_nord = get_tuile_at(t->x, t->y - 1, l);
    Tuile* voisin_est = get_tuile_at(t->x + 1, t->y, l);
    Tuile* voisin_sud = get_tuile_at(t->x, t->y + 1, l);
    Tuile* voisin_ouest = get_tuile_at(t->x - 1, t->y, l);

    if (voisin_nord == NULL && voisin_est == NULL && voisin_sud == NULL && voisin_ouest == NULL){ // Vérifie si la tuile touche au moins un voisin
        return 0;
    }

    // Vérification du voisin Nord
    if(voisin_nord != NULL){
        if(get_bord(t, NORD) != get_bord(voisin_nord, SUD)){
            return 0; // Le placement est invalide
        }
    }

    // Vérification du voisin Est
    if(voisin_est != NULL){
        if(get_bord(t, EST) != get_bord(voisin_est, OUEST)){
            return 0; // Le placement est invalide
        }
    }

    // Vérification du voisin Sud
    if(voisin_sud != NULL){
        if(get_bord(t, SUD) != get_bord(voisin_sud, NORD)){
            return 0; // Le placement est invalide
        }
    }

    // Vérification du voisin Ouest
    if(voisin_ouest != NULL){
        if(get_bord(t, OUEST) != get_bord(voisin_ouest, EST)){
            return 0; // Le placement est invalide
        }
    }

    return 1; // Cas si le placement est valide 
}

void destroy_liste(ListeTuiles* l){
    if (!is_empty(l)){
        destroy_liste(get_next(l));
        destroy_tuile(l->t);
        free(l);
    }
}

void print_liste(ListeTuiles* l){
    if(!is_empty(l)){
        print_tuile(get_tuile(l));
        print_liste(get_next(l));
    } else {
        printf("\n");
    }
}

int nb_fins(ListeTuiles* l){
    if (l == NULL){
        return 0;
    }
    return get_fin_chemin(get_tuile(l)) + nb_fins(get_next(l));
}
