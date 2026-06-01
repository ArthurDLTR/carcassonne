/**
 * \file carcassonne.c
 * \brief Fichier principal d'exécution du jeu
 * \version 0.1
 * \date 28 Mai 2026
 */

#include <SDL2/SDL.h>
#include <time.h>

#include "jeu.h"
#include "graphismes.h"
#include "controleur.h"

#define WINDOW_WIDTH 500
#define WINDOW_HEIGHT 500
#define POS_ID_J_X 20
#define POS_ID_J_Y 110
#define POS_MEEPLE_J_X 20
#define POS_MEEPLE_J_Y POS_ID_J_Y + 50
#define POS_SCORE_J_X 20
#define POS_SCORE_J_Y POS_MEEPLE_J_Y + 50

int main(int argc, char* argv[]){
    srand(time(NULL));
    /*
        ==================================================
        === Gestion des paramètres de lancement du jeu ===
        ==================================================
    */
    // Valeurs par défaut des différentes options, données à sauvegarder dans la structure Jeu
    int nb_players = 2; // Doit être compris entre 2 et 5
    int nb_ai = 0; // Doit être compris entre 0 et le nombre de joueurs (nb_players)
    int max_turns = -1; // Optionnel, illimité par défaut, symbolisé par -1
    int seed = rand() % 100; // Aléatoire
    // Gestion des paramètres lors du lancement de l'exécutable
    for (int i = 1; i < argc; i+=2){
        if (!strcmp(argv[i], "--players") || !strcmp(argv[i], "-p")){
            nb_players = atoi(argv[i + 1]);
        } else if (!strcmp(argv[i], "--ai") || !strcmp(argv[i], "-a")){
            nb_ai = atoi(argv[i + 1]);
        } else if (!strcmp(argv[i], "--max-turns") || !strcmp(argv[i], "-t")){
            max_turns = atoi(argv[i + 1]);
        } else if (!strcmp(argv[i], "--seed") || !strcmp(argv[i], "-s")){
            seed = atoi(argv[i + 1]);
        }
    }

    // printf("Nombre de joueurs : %d\nNombre d'ordi : %d\nNombre de tours : %d\nGraine : %d\n", nb_players, nb_ai, max_turns, seed);

    if (nb_players < 2 || nb_players > 5 || nb_ai < 0 || nb_ai > nb_players || max_turns < -1 || seed > 100){
        printf("Erreur dans la saisie des paramètres de jeu\n");
        return EXIT_FAILURE;
    }

    // printf("Nombre de joueurs : %d\nNombre d'ordi : %d\nNombre de tours : %d\nGraine : %d\n", nb_players, nb_ai, max_turns, seed);

    /*
        ============================================
        === Initialisation des objets SDL du jeu ===
        ============================================
    */
    SDL_Window* w;
    SDL_Renderer* r;

    if (SDL_Init(SDL_INIT_VIDEO) < 0){
        printf("Erreur lors de l'initialisation de SDL %s", SDL_GetError());
        SDL_Quit();
        return 0;
    }

    // Création de la fenêtre de jeu
    w = SDL_CreateWindow("Carcassonne", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_MAXIMIZED);
    if (w == NULL){
        printf("Erreur lors de la création de la fenêtre de jeu");
        SDL_Quit();
        return 0;
    }

    // Création du rendu du jeu
    r = SDL_CreateRenderer(w, 0, SDL_RENDERER_ACCELERATED);
    if (r == NULL){
        printf("Erreur lors de la création du rendu");
        SDL_Quit();
        return 0;
    }

    // Gestion des évènements du jeu
    SDL_Event event;

    // Booléen pour savoir si la partie est finie
    int finished = 0;

    // Initialisation de l'aléatoire du jeu à partir de la graine de la partie
    srand(seed);

    // Initialisation des structures du jeu
    Jeu* jeu = creer_jeu(nb_players, nb_ai);
    Graphismes* g = init_graphismes(r);

    // Chaîne de caractère pour afficher le joueur qui est en train de jouer
    char buffer[10];
    char buff_meeple[22];
    char buff_score[12];

    // Boucle principal du jeu
    while (!finished){
        // On définit la couleur du fond
        SDL_SetRenderDrawColor(r, 0, 0, 0, 1);
        // On vide le rendu avant de réafficher le contenu du jeu
        SDL_RenderClear(r);

        // Affichage du jeu (Plateau + Meeples + tuile active)
        display_game(jeu, g, r);

        // Gestion de l'affichage du Joueur qui est en train de jouer
        sprintf(buffer, "Joueur %d", get_idx_joueur_actif(jeu));
        apply_text(r, POS_ID_J_X, POS_ID_J_Y, 100, 40, get_color(get_joueur_actif(jeu)), buffer, get_font(g));
        // Gestion de l'affichage du nombre de meeple du Joueur
        sprintf(buff_meeple, "Nombre de meeples : %d", get_nb_meeples(get_joueur_actif(jeu)));
        apply_text(r, POS_MEEPLE_J_X, POS_MEEPLE_J_Y, 200, 40, get_color(get_joueur_actif(jeu)), buff_meeple, get_font(g));
        // Gestion de l'affichage du score du Joueur actif
        sprintf(buff_score, "Score : %d", get_score(get_joueur_actif(jeu)));
        apply_text(r, POS_SCORE_J_X, POS_SCORE_J_Y, 100, 40, get_color(get_joueur_actif(jeu)), buff_score, get_font(g));
        
        // Gestion des saisies par les Joueurs
        finished = handle_events(&event, jeu);

        // Affichage du rendu
        SDL_RenderPresent(r);
    }

    // Libération de la mémoire des différentes structures utilisées par le jeu
    free_graphismes(g);
    destroy_jeu(jeu);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(w);
    SDL_Quit();

    return EXIT_SUCCESS;
}
