#ifndef TILE_MAP_H
#define TILE_MAP_H

#include <raylib.h>
#include "../Core/DSA/DataStructures.h"
#include "../Core/Maths/Transform.h"

typedef struct Grid Grid;
typedef struct TextureAtlas TextureAtlas;

/// <summary>
/// Each square that is drawn on the layer. Id is used to calculate the mathematical offset of each tile.
/// 0 - empty, 1 - 3 grass, 4 - 6 trees, 6 - 8 stone, 9 - 11 copper, 12 - 14 iron
/// </summary>
typedef struct Tile {
	UINT8 id;
	UINT8 flags;
} Tile;

#ifndef TILE_DYN_ARRAY
#define TILE_DYN_ARRAY
DECLARE_DYN_ARR(Tile, TileDynArr)
#endif

typedef struct TileLayer {
	TileDynArr tiles;
	bool visible;
} TileLayer;

#ifndef TILE_LAYER_DYN_ARRAY
#define TILE_LAYER_DYN_ARRAY
DECLARE_DYN_ARR(TileLayer, TileLayerDynArr);
#endif

/// <summary>
/// Tilemap that holds all the layers and tiles. The ground index is saved in order to easily access the player layer.
/// The offset is utilized to shift the tilemap's position based on it's top left corner. This is used for infinite maps mainly, but also offsetting finite tilemaps.
/// </summary>
typedef struct TileMap {
	TileLayerDynArr layers;
	UINT8 groundLayerIndex;
	Vector2i32 offset;
	Vector2i32 origin;
	Vector2i8 dimensions;
} TileMap;


TileMap* CreateTileMap(Vector2i32 offset, Vector2i8 dimensions);

void LoadTileMap(TileMap* map, const char* file);

//void AddTileMapLayer(TileMap* tilemap, TileLayer newLayer);
void DrawTileMap(TileMap* tileMap, Grid* grid, const TextureAtlas* atlas);
#endif
