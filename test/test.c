#include <stdlib.h>
#include <stdio.h>
#include "snow/snow.h"
#include "../src/joueur.h"
#include "../src/liste_tuiles.h"
#include "../src/meeple.h"
#include "../src/tuile.h"
#include "../src/jeu.h"
#include "../src/graphismes.h"
#include <SDL2/SDL.h>


// Commande pour compiler le fichier : clang -Isnow -DSNOW_ENABLED -g -o test test.c ../src/joueur.c

describe(files) {
    // On crée le joueur 
    subdesc(Joueur){
        it("Initialisation Joueur"){
            Joueur* j = create_joueur(8, 0, 0);
            assertneq(j, NULL);
        }
        it("Getters Joueur"){
            Joueur* j = create_joueur(8, 0, 0);
            
            asserteq(get_nb_meeples(j), 8);
            asserteq(get_ordi(j), 0);
            asserteq(get_score(j), 0);

            free(j);
        }

    }
    // On crée la tuile 
    subdesc(Tuile){
        it("Initialisation Tuile"){
            Tuile *t = create_tuile(10, 20, 50, 2);
            assertneq(t, NULL);
            free(t);
        }
        it("Getters Tuile"){
            Tuile* t = create_tuile(10, 20, 50, 2);
            Joueur* j = create_joueur(8, 0, 0);
            Meeple* m = create_meeple(0);

            asserteq(get_position_x(t), 10);
            asserteq(get_position_y(t), 20);
            asserteq(get_size(t), 50);
            asserteq(get_blason(t), 1);
            asserteq(get_tuile_id(t), 2);
            asserteq(get_fin_chemin(t), 0);
            set_meeple(t, m);
            assertneq(get_meeple(t), NULL);

            destroy_joueur(j);
            free(m);
            free(t);
        }
        it("Vérification de l'usine (init_pattern_tuile)"){
            // On vérifie une tuile avec une fin de chemin 
            Tuile* t_chemin = create_tuile(0, 0, 110, 11);
            asserteq(get_fin_chemin(t_chemin), 1);
            free(t_chemin);

            // On vérifie une tuile sans blason
            Tuile* t_simple = create_tuile(0, 0, 110, 3);
            asserteq(get_blason(t_simple), 0);
            free(t_simple);
        }
        it("Gestion du changement de zone de la tuile pour le Meeple"){
            // Cas avec une seule zone
            Tuile* t = create_tuile(0, 0, TILE_SIZE, 1);
            asserteq(get_next_zone(t), 0);
            free(t);
            // Cas avec quatre zones
            Tuile* t2 = create_tuile(0, 0, TILE_SIZE, 23);
            asserteq(t2->nb_zones, 4);
            set_zone_meeple(t, 0); // Bizarre mais sans, ça passe pas
            asserteq(get_next_zone(t2), 1);
            set_zone_meeple(t, 1);
            asserteq(get_next_zone(t2), 2);
            set_zone_meeple(t, get_next_zone(t2));
            asserteq(get_next_zone(t2), 3);
            set_zone_meeple(t, get_next_zone(t2));
            asserteq(get_next_zone(t2), 0);
            set_zone_meeple(t, get_next_zone(t2));
            asserteq(get_next_zone(t2), 1);
            free(t2);
        }
        it("Getter du bord d'une tuile selon son orientation"){
            Tuile* t = create_tuile(0, 0, TILE_SIZE, 10); // Tuile avec Ville au Nord, Prairie à l'est et Route pour le Sud et l'Ouest

            // Pas de rotation
            asserteq(get_bord(t, NORD), VILLE);
            asserteq(get_bord(t, EST), PRAIRIE);
            asserteq(get_bord(t, SUD), ROUTE);
            asserteq(get_bord(t, OUEST), ROUTE);

            // Rotation à 90
            set_rotation(t);
            asserteq(get_bord(t, NORD), ROUTE);
            asserteq(get_bord(t, EST), VILLE);
            asserteq(get_bord(t, SUD), PRAIRIE);
            asserteq(get_bord(t, OUEST), ROUTE);

            // Rotation à 180
            set_rotation(t);
            asserteq(get_bord(t, NORD), ROUTE);
            asserteq(get_bord(t, EST), ROUTE);
            asserteq(get_bord(t, SUD), VILLE);
            asserteq(get_bord(t, OUEST), PRAIRIE);

            // Rotation à 270
            set_rotation(t);
            asserteq(get_bord(t, NORD), PRAIRIE);
            asserteq(get_bord(t, EST), ROUTE);
            asserteq(get_bord(t, SUD), ROUTE);
            asserteq(get_bord(t, OUEST), VILLE);

            destroy_tuile(t);
        }
    }
    // On crée le meeple 
    subdesc(Meeple){
        it("Initialisation Meeple"){
            Joueur* j = create_joueur(8, 0, 0);
            
            Meeple* m = create_meeple(0);
            assertneq(m, NULL);

            asserteq(get_meeple_player_id(m), 0);
            // asserteq(get_meeple_tuile(m), NULL);
            asserteq(get_meeple_zone(m), -1);

            free(m);
            free(j);
        }
        it("Placement du Meeple sur une Tuile"){
            Joueur* j = create_joueur(8, 0, 0);
            
            Tuile* t = create_tuile(0, 0, TILE_SIZE, 0);

            set_meeple(t, play_meeple(j));

            asserteq(get_meeple(t), j->meeples[0]);
            asserteq(get_meeple_player_id(get_meeple(t)), 8);

            // place_meeple(m, t, 3);

            // // Le Meeple connaît sa tuile
            // asserteq(get_meeple_tuile(m), t);
            // asserteq(get_meeple_zone(m), 3);

            // // La tuile connaît son Meeple 
            // asserteq(get_meeple(t), m);

            free(t);
            destroy_joueur(j);
        }
        it("Collecte du Meeple"){
            Joueur* j = create_joueur(8, 0, 0);
            assertneq(j, NULL);

            Meeple* m = create_meeple(0);
            assertneq(m, NULL);

            Tuile* t = create_tuile(0,0,50,2); 
            assertneq(t, NULL);

            // place_meeple(m, t, 2);
            collect_meeple(m);

            // Vérification
            asserteq(get_meeple_tuile(m), -1);
            asserteq(get_meeple_zone(m), -1);

            // La tuile doit être libérée
            asserteq(get_meeple(t), NULL);

            // Le meeple doit retourner au joueur
            asserteq(get_meeple_player_id(m), 0);

            free(m);
            free(t);
            destroy_joueur(j);
        }
    }
    subdesc(Jeu) {
        it("Initialise correctement le jeu et ses getters") {
            Jeu *g = creer_jeu(4, 1);

            assertneq(g, NULL);
            asserteq(get_nb_joueurs(g), 5);
            asserteq(get_idx_joueur_actif(g), 0);
            assertneq(get_joueur_actif(g), NULL);

            asserteq(is_empty(get_plateau(g)), 0);
            asserteq(is_empty(get_pioche(g)), 0);

            destroy_jeu(g);

        }
        it("Passe au joueur suivant correctement (avec le cycle)") {
            Jeu *g = creer_jeu(3,0);

            asserteq(get_idx_joueur_actif(g), 0);

            passer_au_suivant(g);
            asserteq(get_idx_joueur_actif(g),1);

            passer_au_suivant(g);
            asserteq(get_idx_joueur_actif(g),2);

            passer_au_suivant(g);
            asserteq(get_idx_joueur_actif(g),0);

            destroy_jeu(g);

        }
        it("Met a jour les coordonees X et Y si la pioche n'est pas vide ") {
            Jeu *g = creer_jeu(2, 0);

            Tuile *t= create_tuile(1, 1, 110, 0);
            g->pioche= add_tuile(t, g->pioche);

            asserteq(get_position_x(t), 1);
            update_pos_x(g,1);
            asserteq(get_position_x(t), 2);

            asserteq(get_position_y(t), 1);
            update_pos_y(g, -1);
            asserteq(get_position_y(t), 0);

            destroy_jeu(g);

        }

        it("Tente de jouer la tuile sans crasher") {
            Jeu *g= creer_jeu(2, 0);
            Tuile *t= create_tuile(0, 0, 1, 0);
            g->pioche = add_tuile(t, g->pioche);

            jouer_tuile(g);
            destroy_jeu(g);
        }


    }
    subdesc(ListeTuiles){
        it("Initialisation d'une ListeTuiles"){
            ListeTuiles* l = liste_vide();
            asserteq(is_empty(l), 1);
            asserteq(size(l), 0);
        }
        it("Ajout d'un élément à la liste"){
            ListeTuiles* l = liste_vide();
            Tuile* t1 = create_tuile(10, 10, 110, 2);
            Tuile* t2 = create_tuile(20, 20, 110, 1);

            l = add_tuile(t1, l);
            asserteq(get_tuile(l), t1);

            l = add_tuile(t2, l);
            asserteq(get_tuile(l), t2);
            asserteq(get_tuile(get_next(l)), t1);
            asserteq(size(l), 2);

            destroy_liste(l);
        }
        it("Recherche d'une tuile par ses coordonnées"){
            ListeTuiles* l = liste_vide();
            Tuile* t = create_tuile(5, 8, 110, 1);
            l = add_tuile(t, l);

            asserteq(get_tuile_at(5, 8, l), t);
            assert(get_tuile_at(0, 0, l) == NULL);
        }
        it("Validation du placement d'une tuile"){
            ListeTuiles* l = liste_vide();
            
            // Tuile du bas (0, 0)
            Tuile* t_plateau = create_tuile(0, 0, 110, 1);
            l = add_tuile(t_plateau, l);

            // Tuile du haut (0, 1)
            Tuile* t_test = create_tuile(1, 0, 110, 0);

            asserteq(placement_tuile(t_test, l), 1);

            asserteq(placement_tuile(create_tuile(0, 0, 110, 1), l), 0);

            destroy_liste(l);
        }
        it("Pivotement d'une tuile vers la droite"){
            Tuile* t = create_tuile(0, 0, 110, 1);
            
            // On attribue des index de zones internes uniques à chaque bord
            t->bords[0] = 0; // Nord pointe vers la zone 0
            t->bords[1] = 1; // Est pointe vers la zone 1
            t->bords[2] = 2; // Sud pointe vers la zone 2
            t->bords[3] = 0; // Ouest pointe aussi vers la zone 0 

            pivoter_tuile(t);

            // Après une rotation à droite
            asserteq(t->bords[0], 0); 
            asserteq(t->bords[1], 0); 
            asserteq(t->bords[2], 1); 
            asserteq(t->bords[3], 2); 

            free(t);
        }
        it("Vérification de tuile_jouable"){
            ListeTuiles* l = liste_vide();
            
            // Plateau : Une tuile avec une abbaye posée en (0,0) -> 4 côtés en PRAIRIE (Zone 0)
            Tuile* t_centre = create_tuile(0, 0, 110, 1);
            l = add_tuile(t_centre, l);

            // On teste une tuile compatible
            Tuile* t_compatible = create_tuile(99, 99, 110, 1); // Coordonnés hors plateau
            asserteq(tuile_jouable(t_compatible, l), 1);

            // On teste une tuile non compatible
            Tuile* t_impossible = create_tuile(99, 99, 110, 2);
            asserteq(tuile_jouable(t_impossible, l), 0);

            free(t_compatible);
            free(t_impossible);
            destroy_liste(l);
        }
        it("Destruction d'une liste vide (Sécurité)"){
            ListeTuiles* l = liste_vide();
            destroy_liste(l); 
            assert(l == NULL);
        }
        it("Calcul des points pour un chemin"){
            ListeTuiles* l = add_tuile(create_tuile(0, 2, TILE_SIZE, 20), add_tuile(create_tuile(0, 1, TILE_SIZE, 20), liste_vide()));
            Jeu* j = creer_jeu(2, 0);
            j->plateau = l;
            ListeTuiles* c = chemin_complet(j, add_tuile(get_tuile(l), liste_vide()));
            
            asserteq(size(c), 2);
            asserteq(nb_fins(c), 0);

            l = add_tuile(create_tuile(0, 0, TILE_SIZE, 23), add_tuile(create_tuile(0, 3, TILE_SIZE, 23), l));
            j->plateau = l;
            c = chemin_complet(j, add_tuile(get_tuile(l), liste_vide()));
            
            asserteq(size(c), 4);
            asserteq(nb_fins(c), 2);
        }
    }
    subdesc(Graphismes){
        it("Initialisation des graphismes du jeu"){
            SDL_Window* w = SDL_CreateWindow("titre", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 500, 500, SDL_WINDOW_RESIZABLE);
            SDL_Renderer* r = SDL_CreateRenderer(w, 0, SDL_RENDERER_ACCELERATED);    
            Graphismes* g = init_graphismes(r);
            assertneq(g, NULL);
            free_graphismes(g);
        }
    }

}

snow_main();