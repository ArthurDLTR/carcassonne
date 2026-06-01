/**
 * \file controleur.h
 * \brief Controleur pour gérer les évènements du jeu
 */

#ifndef CONTROLEUR_H
#define CONTROLEUR_H

#include <SDL2/SDL.h>
#include "jeu.h"

/**
 * \brief Gestion des évènements SDL
 * \param e Un SDL_Event qui est l'évènement enregistré par le jeu
 * \param j Un Jeu qui contient la partie en cours
 * \return Un booléen qui permet de savoir si le joueur a mis fin au jeu
 */
int handle_events(SDL_Event* e, Jeu* j);

#endif
