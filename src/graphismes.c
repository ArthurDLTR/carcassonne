/**
 * \file graphismes.c
 * \brief Fichier de génération de l'affichage avec SDL2
 * \version 0.1
 * \date 28 Mai 2026
 */

#include <stdlib.h>
#include <string.h>
#include "graphismes.h"
#include <SDL2/SDL_ttf.h>

Graphismes* init_graphismes(SDL_Renderer* r){
    Graphismes* g = malloc(sizeof(Graphismes));
    init_font();
    g->font = load_font(FONT_PATH, DFLT_FONT_SIZE);
    g->dos_tuile = load_texture(DOS_TUILE_PATH, r);

    char tile_path[30];
    for (int i = 0; i < NB_PATTERN_TUILES; i++){
        strcpy(tile_path, TUILE_PATTERN_PATH);
        char* letter = malloc(sizeof(char)* 6);
        letter[0] = 65 + i;
        for (unsigned long i = 0; i <= strlen(IMG_EXT); i++){
            letter[i + 1] = IMG_EXT[i];
        }
        strcat(tile_path, letter);
        g->textures_tuiles[i] = load_texture(tile_path, r);
        free(letter);
    }

    return g;
}

void free_graphismes(Graphismes* g){
    free_font(g->font);
    SDL_DestroyTexture(g->dos_tuile);
    for (int i = 0; i < NB_PATTERN_TUILES; i++){
        SDL_DestroyTexture(g->textures_tuiles[i]);
    }
    free(g);
}

void init_font(void){
    if (TTF_Init() == -1){
        printf("TTF_Init %s\n", TTF_GetError());
    }
}

TTF_Font* load_font(const char* path, int font_size){
    TTF_Font* font = TTF_OpenFont(path, font_size);
    if (font == NULL){
        printf("Erreur lors du chargement de la police d'écriture : %s", SDL_GetError());
    }
    return font;
}

void free_font(TTF_Font* font){
    TTF_CloseFont(font);
}

TTF_Font* get_font(Graphismes* g){
    return g->font;
}

void display_game(Jeu* j, Graphismes* g, SDL_Renderer* r){
    display_tuiles(get_plateau(j), g, j, r); // Affichage du plateau
    display_pioche(g, get_zoom(j), r); // Affichage de la pioche
    // Affichage de la tuile en train d'être jouée
    if (!is_empty(get_pioche(j))){
        SDL_SetTextureAlphaMod(g->textures_tuiles[get_tuile_id(get_tuile(get_pioche(j)))], 180 + 75 * get_turn_state(j));
        apply_texture(g->textures_tuiles[get_tuile_id(get_tuile(get_pioche(j)))], get_position_x(get_tuile(get_pioche(j))) * TILE_SIZE, get_position_y(get_tuile(get_pioche(j))) * TILE_SIZE, get_rotation(get_tuile(get_pioche(j))), get_zoom(j), r);
        SDL_SetTextureAlphaMod(g->textures_tuiles[get_tuile_id(get_tuile(get_pioche(j)))], 255);
        // Affichage du meeple qui peut être joué si le joueur a déjà choisi l'emplacement de sa tuile
        if (get_turn_state(j)){ // L'idée est d'ajouter temporairement le meeple à la tuile pour l'afficher dans la zone actuellement sélectionnée
            set_meeple(get_tuile(get_pioche(j)), play_meeple(get_joueur_actif(j)));
            set_zone_meeple(get_tuile(get_pioche(j)), j->idx_zone_meeple);
            display_meeples(get_tuile(get_pioche(j)), get_zoom(j), get_joueur_actif(j), r);
            set_meeple(get_tuile(get_pioche(j)), NULL);
        }
    }
}

void display_tuiles(ListeTuiles* l, Graphismes* g, Jeu* j, SDL_Renderer* r){
    if (!is_empty(l)){
        apply_texture(g->textures_tuiles[get_tuile_id(get_tuile(l))], get_position_x(get_tuile(l)) * TILE_SIZE, get_position_y(get_tuile(l)) * TILE_SIZE, get_rotation(get_tuile(l)), get_zoom(j), r);
        if (get_meeple(get_tuile(l)) != NULL){
            display_meeples(get_tuile(l), get_zoom(j), get_joueur_by_idx(j, get_meeple_player_id(get_meeple(get_tuile(l)))), r);
        }
        display_tuiles(get_next(l), g, j, r);
    }
}

void display_pioche(Graphismes* g, double zoom, SDL_Renderer* r){
    apply_texture(g->dos_tuile, POS_PIOCHE_X * TILE_SIZE, POS_PIOCHE_Y * TILE_SIZE, 0, zoom, r);
}

void display_meeples(Tuile* t, double zoom, Joueur* j, SDL_Renderer* r){
    SDL_FRect rect;
    rect.y = get_position_y(t) * TILE_SIZE * zoom;
    rect.x = get_position_x(t) * TILE_SIZE * zoom; 
    rect.w = MEEPLE_SIZE * zoom;
    rect.h = MEEPLE_SIZE * zoom;
    switch (get_tuile_id(t)){
        // Tous les cas pour les patterns avec une zone uniquement
        case 1: // Abbaye
        case 2: // Ville
        case 5: // Ville qui traverse en largeur
        case 6: // Ville qui traverse en largeur
        case 7: // Villes en haut et en bas
        case 16: // Ville sur 3 bords
        case 17: // Ville sur 3 bords
        case 20: // Route de haut en bas
        case 21: // Route du bas vers la gauche
            rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
            rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
            break;
        case 0: // Abbaye avec route
            if (!get_zone_meeple(t)){
                rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
            } else {
                if (get_rotation(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 5 * 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 90){
                    rect.x += (TILE_SIZE * zoom) / 5 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 180){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 5 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 270){
                    rect.x += (TILE_SIZE * zoom) / 5 * 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            }
            break;
        case 8: // Villes a gauche et en bas
            if (!get_zone_meeple(t)){
                if (get_rotation(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 90){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 180){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 270){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                }
            } else {
                if (get_rotation(t) == 270){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 90){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 180){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                }
            }
            break;
        case 3: // Tuile avec ville en haut et route qui traverse
            if (get_zone_meeple(t) == 0){
                if (get_rotation(t) == 180){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 5 * 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 270){
                    rect.x += (TILE_SIZE * zoom) / 5 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 5 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 90){
                    rect.x += (TILE_SIZE * zoom) / 5 * 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            } else {
                rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
            }
            break;
        case 9: // Ville en haut et route en virgule vers la droite
        case 10: // Ville en haut et route en virgule vers la gauche
        case 14: // Ville en diagonale avec route
        case 15: // Ville en diagonale avec route
            if (get_zone_meeple(t) == 0){
                if (get_rotation(t) == 180){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 5 * 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 270){
                    rect.x += (TILE_SIZE * zoom) / 5 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 5 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 90){
                    rect.x += (TILE_SIZE * zoom) / 5 * 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            } else {
                if (get_rotation(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 90){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 180){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 270){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            }
            break;
        case 4: // Ville en haut
            if (get_rotation(t) == 180){
                rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                rect.y += (TILE_SIZE * zoom) / 5 * 4 - MEEPLE_SIZE * zoom / 2;
            } else if (get_rotation(t) == 270){
                rect.x += (TILE_SIZE * zoom) / 5 - MEEPLE_SIZE * zoom / 2;
                rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
            } else if (get_rotation(t) == 0){
                rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                rect.y += (TILE_SIZE * zoom) / 5 - MEEPLE_SIZE * zoom / 2;
            } else if (get_rotation(t) == 90){
                rect.x += (TILE_SIZE * zoom) / 5 * 4 - MEEPLE_SIZE * zoom / 2;
                rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
            }
            break;
        case 12: // Ville en diagonale
        case 13: // Ville en diagonale
            if (get_rotation(t) == 180){
                rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                rect.y += (TILE_SIZE * zoom) / 5 * 4 - MEEPLE_SIZE * zoom / 2;
            } else if (get_rotation(t) == 270){
                rect.x += (TILE_SIZE * zoom) / 5 - MEEPLE_SIZE * zoom / 2;
                rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
            } else if (get_rotation(t) == 0){
                rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                rect.y += (TILE_SIZE * zoom) / 5 - MEEPLE_SIZE * zoom / 2;
            } else if (get_rotation(t) == 90){
                rect.x += (TILE_SIZE * zoom) / 5 * 4 - MEEPLE_SIZE * zoom / 2;
                rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
            }
            break;
        case 18: // Ville sur 3 bords avec route
        case 19: // Ville sur 3 bords avec route
            if (!get_zone_meeple(t)){
                rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
            } else {
                if (get_rotation(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 90){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 180){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_rotation(t) == 270){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            }
            break;
        case 22: // Croisement de 3 routes
            if (get_rotation(t) == 0){
                if (get_zone_meeple(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 1){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 2){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            } else if (get_rotation(t) == 90){
                if (get_zone_meeple(t) == 2){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 1){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            } else if (get_rotation(t) == 180){
                if (get_zone_meeple(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 1){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 2){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            } else if (get_rotation(t) == 270){
                if (get_zone_meeple(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 2){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 1){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            }
            break;
        case 11: // Ville en haut avec trois routes qui se terminent
        case 23: // Croisement de 4 routes
            if (get_rotation(t) == 0){
                if (get_zone_meeple(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 1){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 2){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 3){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            } else if (get_rotation(t) == 90){
                if (get_zone_meeple(t) == 3){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 1){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 2){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            } else if (get_rotation(t) == 180){
                if (get_zone_meeple(t) == 2){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 3){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 1){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            } else if (get_rotation(t) == 270){
                if (get_zone_meeple(t) == 1){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 2){
                    rect.x += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 3){
                    rect.x += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 4 * 3 - MEEPLE_SIZE * zoom / 2;
                } else if (get_zone_meeple(t) == 0){
                    rect.x += (TILE_SIZE * zoom) / 4 - MEEPLE_SIZE * zoom / 2;
                    rect.y += (TILE_SIZE * zoom) / 2 - MEEPLE_SIZE * zoom / 2;
                }
            }
            break;
        default:
            break;
    }
    SDL_Color c = get_color(j);
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, SDL_ALPHA_OPAQUE);
    SDL_RenderFillRectF(r, &rect);
}

SDL_Texture* load_texture(const char* path, SDL_Renderer* r){
    SDL_Surface* s = SDL_LoadBMP(path);
    SDL_Texture* t;
    if (s == NULL){
        printf("Erreur lors du chargement de l'image : %s\n", SDL_GetError());
        return NULL;
    }
    SDL_SetColorKey(s, SDL_TRUE, SDL_MapRGB(s->format, 255, 0, 255));
    t = SDL_CreateTextureFromSurface(r, s);
    SDL_FreeSurface(s);

    if (t == NULL){
        printf("Erreur lors du chargement de l'image : %s\n", SDL_GetError());
        return NULL;
    }

    return t;
}

void apply_texture(SDL_Texture* t, int x, int y, int rotation, double zoom, SDL_Renderer* r){
    SDL_Rect rect = {0, 0, 0, 0};
    SDL_QueryTexture(t, NULL, NULL, &rect.w, &rect.h);
    rect.x = x * zoom;
    rect.y = y * zoom;
    rect.w *= zoom;
    rect.h *= zoom;
    SDL_RenderCopyEx(r, t, NULL, &rect, rotation, NULL, SDL_FLIP_NONE);
}

void apply_text(SDL_Renderer* r, int x, int y, int w, int h, SDL_Color color, const char* text, TTF_Font* font){
    SDL_Color c = color;
    SDL_Surface* s = TTF_RenderText_Solid(font, text, c);
    SDL_Texture* t = SDL_CreateTextureFromSurface(r, s);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderCopy(r, t, NULL, &rect);
}
