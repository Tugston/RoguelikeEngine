#ifndef TILE_MAP_H
#define TILE_MAP_H

#include "../Core/DataStructures.h"
#include "../Core/Maths/Transform.h"

typedef struct TileLayer {
	int x;
} TileLayer;

#ifndef TILE_LAYER_DYN_ARRAY
#define TILE_LAYER_DYN_ARRAY
DECLARE_DYN_ARR(TileLayer, TileLayerDynArray);
#endif

/// <summary>
/// 
/// </summary>
typedef struct TileMap {
	TileLayerDynArray layers;
	Vector2i offset;
} TileMap;

/// <summary>
/// 
/// </summary>
/// <returns></returns>
TileMap* CreateTileMap();

#endif
