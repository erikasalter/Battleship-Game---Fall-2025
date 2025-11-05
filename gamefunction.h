#ifndef __GAMEFUNCTIONS_H__
#define __GAMEFUNCTIONS_H__

#include "gameobjects.h"



//initializes the game including the board and the ships
game_t* init_game();

void get_input(int* input);

_Bool validate_coordinate(shot_t *list_of_shots, int shots_left, int row, int column);

void generate_ships(game_t* game);

void display_board(const game_t * game, _Bool user_interface);

_Bool launch_torpedo(game_t * game, int row, int column);

void destroy_game(game_t * game, int* input);




#endif