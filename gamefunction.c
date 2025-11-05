#include "gamefunction.h"
#include "gameobjects.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

#define NUM_ROWS 6
#define NUM_COLUMNS 6
#define NUM_SHIPS 12

void get_input(int* input) {
	scanf("%d", input);
}

void display_board(const game_t *game, _Bool user_interface) {
	printf("\n   0  1  2  3  4  5\n");
	for(int i=0; i<NUM_ROWS; i++) {
		printf("%d  ", i);
		for(int j=0; j<NUM_COLUMNS; j++) {
			if(!user_interface) {
				printf(game->gameboard[i][j].occupied == 0 ? "~  " : "X  ");
			} else {
				if(game->gameboard[i][j].occupied == 1) {
					printf((game->gameboard[i][j].ship)->destroyed == 0 ? "~  " : "X  ");
				} else {
					printf( game->gameboard[i][j].shot_at == 1 ? "*  " : "~  ");
				}
			}
		}
		printf("\n");
	}
	printf("\n");
}

_Bool validate_coordinate(shot_t *list_of_shots, int shots_left, int row, int column) {
	int num_coordinates = 20 - shots_left;

	for(int i=0; i<num_coordinates; i++) {
		if(list_of_shots[i].row == row && list_of_shots[i].column == column) {
			return 0;
		}
	}
	list_of_shots[num_coordinates].row = row;
	list_of_shots[num_coordinates].column = column;
	return 1;
}

_Bool launch_torpedo(game_t * game, int row, int column) {
	if(game->gameboard[row][column].occupied == 1) { 
		(game->gameboard[row][column].ship)->destroyed = 1;
		return 1; 
	} 
	game->gameboard[row][column].shot_at = 1;
	return 0;
}

void generate_ships(game_t* game) {
	int row;
	int column;

	while(1) {
		if(game->fleet_size == NUM_SHIPS) { break; }

		row = rand() % NUM_ROWS;
		column = rand() % NUM_COLUMNS;

		if(game->gameboard[row][column].occupied == 1) { continue; }

		else {
			game->gameboard[row][column].ship = &(game->ships[game->fleet_size]);
			game->ships[game->fleet_size].destroyed = 0;
			game->gameboard[row][column].occupied = 1;
			game->fleet_size++;
		}
	}
}

game_t* init_game() {
	//create game
	game_t *game = malloc(sizeof(game_t));
	assert(game != NULL);

	//create gameboard
	tile_t **gameboard = malloc(sizeof(tile_t*) * NUM_ROWS);
	assert(gameboard != NULL);

	for(int i=0; i<NUM_ROWS; i++) {
		gameboard[i] = malloc(sizeof(tile_t) * NUM_COLUMNS);
		assert(gameboard[i] != NULL);

		for(int j=0; j<NUM_COLUMNS; j++) {
			gameboard[i][j].occupied = 0;
			gameboard[i][j].row = i;
			gameboard[i][j].column = j;
			gameboard[i][j].shot_at = 0;
		}
	}
	game->gameboard = gameboard;

	game->fleet_size = 0;

	//create ships
	ship_t *ships = malloc(sizeof(ship_t) * NUM_SHIPS);
	assert(ships != NULL);
	game->ships = ships;
	generate_ships(game);

	return game;
}

void destroy_game(game_t *game, int* input) {

	//destroy gameboard first
	for(int i=0; i<NUM_ROWS; i++) {
		free(game->gameboard[i]);
		game->gameboard[i] = NULL;
	}
	free(game->gameboard);
	game->gameboard = NULL;

	//destroy ships
	free(game->ships);
	game->ships = NULL;


	//destroy game last
	free(game);
	game = NULL;

	free(input);

	printf("Free() successful.");
}