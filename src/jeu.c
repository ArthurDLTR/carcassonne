/**
 * \file jeu.c
 * \brief Fichier des fonctions de la structure Jeu
 * \version 0.1
 * \date 28 Mai 2026
 */

#include <stdio.h>
#include <stdlib.h>

#include "jeu.h"
#include "joueur.h"

Jeu *creer_jeu(int nb_joueurs, int nb_ordis) {
    Jeu *g= malloc(sizeof(Jeu));
    if(!g)
    {
        return NULL;
    }

    g->nb_joueurs= nb_joueurs + nb_ordis;
    g->idx_joueur_actif= 0;
    g->zoom = 1.;
    g->plateau = init_plateau();
    g->pioche = init_pioche();
    g->idx_zone_meeple = -1;
    g->place_meeple = 0;
    g->joueurs = (Joueur**) malloc(sizeof(Joueur*) * nb_joueurs);
    
    if (g->joueurs == NULL)
    {
        free(g);
        return NULL;
    }

    for (int i = 0; i < nb_joueurs; i++) {
        g->joueurs[i] = create_joueur(i, 0, 0);
    }
    
    for (int i = nb_joueurs; i < nb_joueurs + nb_ordis; i++){
        g->joueurs[i] = create_joueur(i, 1, 0);
    }

    return g; 
}

void destroy_jeu(Jeu *g) {
    if (!g)
    {
        return ;
    }
    for (int i =0; i < g->nb_joueurs; i++) {
        destroy_joueur(g->joueurs[i]);
    }
    destroy_liste(get_pioche(g));
    destroy_liste(get_plateau(g));
    free(g->joueurs);
    free(g);
}

int get_nb_joueurs(Jeu *g) {
    return g->nb_joueurs;
}

int get_idx_joueur_actif(Jeu *g) {
    return g->idx_joueur_actif ;
}

Joueur *get_joueur_actif(Jeu *g) {
    return g->joueurs[g->idx_joueur_actif];
}

Joueur* get_joueur_by_idx(Jeu* j, int idx){
    return j->joueurs[idx];
}

ListeTuiles* get_plateau(Jeu* j){
    return j->plateau;
}

ListeTuiles* get_pioche(Jeu* j){
    return j->pioche;
}

void passer_au_suivant(Jeu *g) {
    g->idx_joueur_actif = (g->idx_joueur_actif + 1) % g->nb_joueurs; 
}

void update_pos_x(Jeu* j, int dist){
    set_position_x(get_tuile(get_pioche(j)), dist);
}

void update_pos_y(Jeu* j, int dist){
    set_position_y(get_tuile(get_pioche(j)), dist);
}

void jouer_tuile(Jeu* j){
    if(placement_tuile(get_tuile(get_pioche(j)), get_plateau(j))){
        j->place_meeple = 1;
        j->idx_zone_meeple = 0;
    } // Besoin d'ajouter le cas où le joueur ne peut pas jouer de Meeple sur la tuile (plus de meeple ou pas de zone libre) et passer automatiquement au suivant
}

void placer_meeple(Jeu* j){
    placement_meeple(get_joueur_actif(j), get_tuile(get_pioche(j)), get_zone(j));
    j->place_meeple = 0;
    j->idx_zone_meeple = -1;
    j->plateau = add_tuile(get_tuile(get_pioche(j)), get_plateau(j));
    j->pioche = get_next(get_pioche(j));
    check_scoring(j); // On vérifie si des meeples peuvent marquer des points
    passer_au_suivant(j);
}

void placer_no_meeple(Jeu* j){
    j->place_meeple = 0;
    j->idx_zone_meeple = -1;
    j->plateau = add_tuile(get_tuile(get_pioche(j)), get_plateau(j));
    j->pioche = get_next(get_pioche(j));
    check_scoring(j);
    passer_au_suivant(j);
}

void change_meeple_place(Jeu* j){
    j->idx_zone_meeple = get_next_zone(get_tuile(get_pioche(j)));
}

void rotate_tuile(Jeu* j){
    set_rotation(get_tuile(get_pioche(j)));
}

void update_zoom(Jeu* j, double x){
    j->zoom = x;
}

double get_zoom(Jeu* j){
    return j->zoom;
}

int get_zone(Jeu* j){
    return j->idx_zone_meeple;
}

int get_turn_state(Jeu* j){
    return j->place_meeple;
}

ListeTuiles* init_pioche(){
    ListeTuiles* pioche = liste_vide();

    int composition[] = { 2, 4, 1, 3, 5, 2, 1, 3, 2, 3, 3, 3, 2, 3, 2, 3, 1, 3, 2, 1, 8, 9, 4, 1 };

    int completed = 0;

    int idx = 0;
    while (!completed){
        idx = rand() % NB_TUILES;
        if (composition[idx] > 0){
            pioche = add_tuile(create_tuile(PIOCHE_POS_X, PIOCHE_POS_Y, TILE_SIZE, idx), pioche);
            composition[idx]--;
        }
        completed = 1;
        for (int i = 0; i < NB_TUILES; i++){
            if (composition[i] > 0){
                completed = 0;
                break;
            }
        }
    }
            printf("\n");

    return pioche;
}

ListeTuiles* init_plateau(){
    return add_tuile(create_tuile(5, 5, TILE_SIZE, 3), liste_vide());
}

void check_scoring(Jeu* j){
    if (contient_chemin(get_tuile(get_plateau(j)))){
        // On vérifie si la tuile finit un chemin et on parcourt le chemin pour vérifier si le chemin est complet
        ListeTuiles* chemin = add_tuile(get_tuile(get_plateau(j)), liste_vide());
        chemin = chemin_complet(j, chemin);
        if (nb_fins(chemin) == 2){
            scoring_chemin(j, chemin, size(chemin));
        }
    }
    // On vérifie si une ville est complétée uniquement si la pièce posée et une ville
    if (contient_ville(get_tuile(get_plateau(j)))){
        // On crée une liste qui contient toutes les tuiles qui constitue la ville pour vérifier qu'on ne compte pas deux fois la même tuile et pour savoir sa taille et les tuiles qui y appartiennent 
        
    }

    // Pareil pour les abbayes
    int x = get_position_x(get_tuile(get_plateau(j)));
    int y = get_position_y(get_tuile(get_plateau(j)));
    // Ligne au dessus de la tuile posée
    if (get_tuile_at(x - 1, y - 1, get_plateau(j))){
        if (contient_abbaye(get_tuile_at(x - 1, y - 1, get_plateau(j))) && get_meeple(get_tuile(get_plateau(j))) != NULL){
            if (abbaye_complete(get_plateau(j), x - 1, y - 1)){
                set_score(get_joueur_by_idx(j, get_meeple_player_id(get_meeple(get_tuile(get_plateau(j))))), 9);
            }
        }
    }
    if (get_tuile_at(x, y - 1, get_plateau(j))){
        if (contient_abbaye(get_tuile_at(x, y - 1, get_plateau(j))) && get_meeple(get_tuile(get_plateau(j))) != NULL){
            if (abbaye_complete(get_plateau(j), x, y - 1)){
                set_score(get_joueur_by_idx(j, get_meeple_player_id(get_meeple(get_tuile(get_plateau(j))))), 9);
            }
        }
    }
    
    if (get_tuile_at(x + 1, y - 1, get_plateau(j))){
        if (contient_abbaye(get_tuile_at(x + 1, y - 1, get_plateau(j))) && get_meeple(get_tuile(get_plateau(j))) != NULL){
            if (abbaye_complete(get_plateau(j), x + 1, y - 1)){
                set_score(get_joueur_by_idx(j, get_meeple_player_id(get_meeple(get_tuile(get_plateau(j))))), 9);
            }
        }
    }

    // Ligne de la tuile posée
    if (get_tuile_at(x - 1, y, get_plateau(j))){
        if (contient_abbaye(get_tuile_at(x - 1, y, get_plateau(j))) && get_meeple(get_tuile(get_plateau(j))) != NULL){
            if (abbaye_complete(get_plateau(j), x - 1, y)){
                set_score(get_joueur_by_idx(j, get_meeple_player_id(get_meeple(get_tuile(get_plateau(j))))), 9);
            }
        }
    }
    if (get_tuile_at(x, y, get_plateau(j))){
        if (contient_abbaye(get_tuile_at(x, y, get_plateau(j))) && get_meeple(get_tuile(get_plateau(j))) != NULL){
            if (abbaye_complete(get_plateau(j), x, y)){
                set_score(get_joueur_by_idx(j, get_meeple_player_id(get_meeple(get_tuile(get_plateau(j))))), 9);
            }
        }
    }
    if (get_tuile_at(x + 1, y, get_plateau(j))){
        if (contient_abbaye(get_tuile_at(x + 1, y, get_plateau(j))) && get_meeple(get_tuile(get_plateau(j))) != NULL){
            if (abbaye_complete(get_plateau(j), x + 1, y)){
                set_score(get_joueur_by_idx(j, get_meeple_player_id(get_meeple(get_tuile(get_plateau(j))))), 9);
            }
        }
    }

    // Ligne en dessous de la tuile posée
    if (get_tuile_at(x - 1, y + 1, get_plateau(j))){
        if (contient_abbaye(get_tuile_at(x - 1, y + 1, get_plateau(j))) && get_meeple(get_tuile(get_plateau(j))) != NULL){
            if (abbaye_complete(get_plateau(j), x - 1, y + 1)){
                set_score(get_joueur_by_idx(j, get_meeple_player_id(get_meeple(get_tuile(get_plateau(j))))), 9);
            }
        }
    }
    if (get_tuile_at(x, y + 1, get_plateau(j))){
        if (contient_abbaye(get_tuile_at(x, y + 1, get_plateau(j))) && get_meeple(get_tuile(get_plateau(j))) != NULL){
            if (abbaye_complete(get_plateau(j), x, y + 1)){
                set_score(get_joueur_by_idx(j, get_meeple_player_id(get_meeple(get_tuile(get_plateau(j))))), 9);
            }
        }
    }
    if (get_tuile_at(x + 1, y + 1, get_plateau(j))){
        if (contient_abbaye(get_tuile_at(x + 1, y + 1, get_plateau(j))) && get_meeple(get_tuile(get_plateau(j))) != NULL){
            if (abbaye_complete(get_plateau(j), x + 1, y + 1)){
                set_score(get_joueur_by_idx(j, get_meeple_player_id(get_meeple(get_tuile(get_plateau(j))))), 9);
            }
        }
    }
}

int abbaye_complete(ListeTuiles* l, int x, int y){
    return get_tuile_at(x - 1, y - 1, l)
            && get_tuile_at(x, y - 1, l)
            && get_tuile_at(x + 1, y - 1, l)
            && get_tuile_at(x - 1, y, l)
            && get_tuile_at(x + 1, y, l)
            && get_tuile_at(x - 1, y + 1, l)
            && get_tuile_at(x, y + 1, l)
            && get_tuile_at(x + 1, y + 1, l);
}

ListeTuiles* chemin_complet(Jeu* j, ListeTuiles* l){
    int dir;
    Tuile* t = get_tuile(l);
    switch (get_tuile_id(get_tuile(l))){
        // Cas avec une seule route vers le bas
        case 0:
        case 18:
        case 19:
            dir = get_idx_side(t, SUD);
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }
            break;
        // Cas avec route de gauche à droite
        case 3:
            dir = get_idx_side(t, EST); // On s'occupe d'abord de la tuile de droite
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }

            dir = get_idx_side(t, OUEST); // Puis de la tuile de gauche
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }
            break;
        // Cas avec route qui part de la gauche et qui va en bas
        case 9:
        case 14:
        case 15:
            dir = get_idx_side(t, OUEST); // On s'occupe d'abord de la tuile de gauche
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }

            dir = get_idx_side(t, SUD); // Puis de la tuile du bas
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }
            break;
        // Cas avec route qui part de la droite et qui va en bas
        case 10:
        case 21:
            dir = get_idx_side(t, EST); // On s'occupe d'abord de la tuile de droite
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }

            dir = get_idx_side(t, SUD); // Puis de la tuile du bas
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }
            break;
        // Cas avec trois routes gauche droite et bas
        case 11:
        case 22:
            dir = get_idx_side(t, OUEST); // On s'occupe d'abord de la tuile de gauche
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }

            dir = get_idx_side(t, SUD); // Puis de la tuile du bas
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }

            dir = get_idx_side(t, EST); // Puis de la tuile de droite
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }
            break;
        // Cas avec 4 routes
        case 23:
            dir = get_idx_side(t, NORD); // On s'occupe d'abord de la tuile du haut
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }
            
            dir = get_idx_side(t, EST); // Puis de la tuile de droite
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }
            
            dir = get_idx_side(t, SUD); // Puis de la tuile du bas
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }

            dir = get_idx_side(t, OUEST); // Et enfin de la tuile de gauche
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }
            
            break;
        // Cas avec route de haut en bas
        case 20:
            dir = get_idx_side(t, NORD); // On s'occupe d'abord de la tuile du haut
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }
            
            dir = get_idx_side(t, SUD); // Puis de la tuile du bas
            if (dir == NORD && get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(t), get_position_y(t) - 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) - 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == EST && get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) + 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) + 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == SUD && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, get_plateau(j)) != NULL && get_tuile_at(get_position_x(get_tuile(l)), get_position_y(get_tuile(l)) + 1, l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t), get_position_y(t) + 1, get_plateau(j)), l);
                l = chemin_complet(j, l);
            } else if (dir == OUEST && get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)) != NULL && get_tuile_at(get_position_x(t) - 1, get_position_y(t), l) == NULL){
                l = add_tuile(get_tuile_at(get_position_x(t) - 1, get_position_y(t), get_plateau(j)), l);
                l = chemin_complet(j, l);
            }
            break;
        default:
            break;
    }
    return l;
}


void scoring_chemin(Jeu* j, ListeTuiles* l, int score){
    if (l != NULL){
        Meeple* m = get_meeple(get_tuile(l));
        if (m != NULL){
            if (get_zone_tuile(get_tuile(l), get_meeple_zone(m)) == ROUTE){
                set_score(get_joueur_by_idx(j, get_meeple_player_id(m)), score);
                set_meeple(get_tuile(l), NULL);
                recup_meeple(get_joueur_by_idx(j, get_meeple_player_id(m)));
                collect_meeple(m);
            }
        }
        scoring_chemin(j, get_next(l), score);
    }
}
