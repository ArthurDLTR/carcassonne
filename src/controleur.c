/**
 * \file controleur.c
 * \brief Fichier des fonctions de gestion des inputs du joueur
 * \version 0.1
 * \date 28 Mai 2026
 */

#include "controleur.h"

int handle_events(SDL_Event* e, Jeu* j){
    while (SDL_PollEvent(e)){
        if (e->type == SDL_QUIT){
            return 1;
        } else if (e->type == SDL_KEYDOWN){
            if (e->key.keysym.sym == SDLK_ESCAPE){
                return 1;
            }
            if (e->key.keysym.sym == SDLK_UP){
                if (!get_turn_state(j)){
                    update_pos_y(j, -1);
                }
            }
            if (e->key.keysym.sym == SDLK_DOWN){
                if (!get_turn_state(j)){
                    update_pos_y(j, 1);
                }
            }
            if (e->key.keysym.sym == SDLK_LEFT){
                if (!get_turn_state(j)){
                    update_pos_x(j, -1);
                }
            }
            if (e->key.keysym.sym == SDLK_RIGHT){
                if (!get_turn_state(j)){
                    update_pos_x(j, 1);
                }
            }
            if (e->key.keysym.sym == SDLK_RETURN){
                if(!get_turn_state(j)){
                    jouer_tuile(j);
                } else {
                    placer_meeple(j);
                }
            }
            if (e->key.keysym.sym == SDLK_SPACE){
                if (!get_turn_state(j)){
                    rotate_tuile(j);
                } else {
                    change_meeple_place(j);
                }
            }
            if (e->key.keysym.sym == SDLK_BACKSPACE){
                if (get_turn_state(j)){
                    placer_no_meeple(j);
                }
            }
        } else if (e->type == SDL_MOUSEWHEEL){
            if(e->wheel.y < 0){
                update_zoom(j, get_zoom(j) - .1);
            } else {
                update_zoom(j, get_zoom(j) + .1);
            }
        }
    }
    return 0;
}
