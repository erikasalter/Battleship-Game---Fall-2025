#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "gameobjects.h"
#include "gamefunction.h"
#include <assert.h>
#include <time.h>
#include <string.h>

const char * intro_script[] = {
	"The country of Wakanda has ordered its naval fleet to attack your homeland.\n",
	"Unfortunately for you, their entire fleet consists of submarines, and your sonar system seems to be down right now...\n",
	"You must take down their fleet by shooting torpedos at random spots in a 6x6 grid.\n",
	"Intelligence suggests if you hit 8 ships, you might scare the rest off...\n",
	"You have 20 shots to save your people.\n",
	"Good luck.\n"
};

void loop(game_t* game, int* input) {
	//displays the user interface of the gameboard
	// display_board(game, 1);

	printf("\nTo make a shot, you will be asked to select a row, then a column.");
	printf("\nAny ship you hit will be displayed on the gameboard.\n");
	sleep(2);

	int shots_left = 20;
	int num_hits = 0;
	shot_t *list_of_shots =  malloc(sizeof(shot_t)*20);
	int row;
	int column;

	while(1) {
		if(shots_left == 0){
			break;
		}

		if(num_hits == 8) {
			break;
		}

		sleep(1.5);
		display_board(game, 1);
		
		printf("\nShots left: %d   Ships sunk: %d\n", shots_left, num_hits);
		printf("\nShots taken so far:\n");
		for(int i=0; i<(20-shots_left); i++) {
			printf("{%d,%d}", list_of_shots[i].row, list_of_shots[i].column);
		}

		while(1) {
			printf("\n\nPlease select a row number: ");

			while(1) {
				get_input(input);
				if(*input >= 0 && *input <= 5) {
					row = *input;
					break;
				}
				printf("Invalid input, please try again: ");
			}

			printf("Please select a column number: ");

			while(1) {
				get_input(input);
				if(*input >= 0 && *input <= 5) {
					column = *input ;
					break;
				}
				printf("Invalid input, please try again: ");
			}

			if(validate_coordinate(list_of_shots, shots_left, row, column) == 1) {
				shots_left--;
				if(launch_torpedo(game, row, column) == 1) { 
					num_hits++;
					printf("\nIt's a hit!\n");
				} else {
					printf("\nIt's a miss.\n");
				}
				break;
			}

			printf("\nYou have already made a shot here. Please try again.\n");
		}
	}

	free(list_of_shots);

	printf("\nGame over.");
	if(num_hits == 8) {
		printf("\nCongratulations! You have taken down the enemy with %d shots.", (20 - shots_left));
		printf("Type \"1\" to play again: ");
		get_input(input);
		if(*input == 1) { loop(game, input); }
	} else {
		printf("You have let your people down...");
		printf("Type \"1\" to play again: ");
		get_input(input);
		if(*input == 1) { loop(game, input); }
	}
}

void game_introduction(game_t *game,  int* input) {
	printf("Welcome to Battleship!\n");
	printf("Type \"1\" to play: ");
	
	get_input(input);

	if(*input == 1) {
		printf("Game, start!\n\n");
		sleep(1.5);
		system("clear");
		//printing the intro script
		for(int i=0; i<6; i++) {
			
			printf("%s", intro_script[i]);
			sleep(2.5);
		}
		printf("\n");

		printf("Type \"1\" to continue {\"9\" to quit}: ");
		get_input(input);

		while(1) {
			if(*input == 1) {
				break;
			}
			else if(*input == 9) {
				exit(0);
			}
			else {
				printf("\nInvalid command, please try again: ");
				get_input(input);
			}
		}

		sleep(0.5);
		system("clear");
		loop(game, input);
	} else {
	printf("Exiting game... \n");
	exit(0);
	}
}


int main() {

	system("clear");

	srand(time(NULL));

	game_t *game = init_game();

	int* input = malloc(sizeof(int));
	game_introduction(game, input);

	destroy_game(game, input);

	return 0;
}