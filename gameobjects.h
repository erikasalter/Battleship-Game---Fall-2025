#ifndef __GAMEOBJECTS_H__
#define __GAMEOBJECTS_H__

typedef struct {
	int row;
	int column;
} shot_t;

typedef struct {
	_Bool destroyed;
} ship_t;

typedef struct{
	int row;
	int column;
	_Bool occupied;
	_Bool shot_at;
	ship_t *ship;
} tile_t;

typedef struct {
	tile_t **gameboard;
	ship_t *ships;
	int fleet_size;
} game_t;


#endif