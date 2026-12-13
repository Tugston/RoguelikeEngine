#pragma once

#include "../Core/DataStructures.h"

typedef struct TileLayer TileLayer;

/// <summary>
/// 
/// </summary>
typedef struct TileMap {
	int type;
} TileMap;

/// <summary>
/// 
/// </summary>
/// <returns></returns>
TileMap* CreateTileMap();
