#pragma once

typedef struct TileLayer TileLayer;

typedef struct TileMap {
	TileLayer* layers;
} TileMap;

//Creates a tilemap and adds the base layer
TileMap* CreateTileMap();
