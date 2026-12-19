#include "TileMap.h"

#include <stdlib.h>
#include <stdio.h>
#include "Grid.h"
#include "../Core/TextureAtlas.h"

#define STR_TO_INT(x) (int)strtol(x, NULL, 10) 

static void GenerateLayers(TileMap* map, unsigned int amnt);
static void AddTileToLayer(TileMap* map, const int layerIndex, Tile tile);

TileMap* CreateTileMap(Vector2i32 offset, Grid* grid, Vector2i8 dimensions)
{
    TileMap* map = (TileMap*)malloc(sizeof(TileMap));

    //do not even generate the map if there is nothing provided
    if (!map || !grid || (dimensions.x == 0 && dimensions.y == 0)) {
        Log(LOG_ERR, "<TileMap.c> (CreateTileMap) Tile map failed to initialize, returning NULL!");
        return NULL;
    }

    //negate the offset to have positive be towards the right and down
    map->offset = (Vector2i32){ offset.x * -1, offset.y * -1 };
    map->dimensions = dimensions;

    //get the world center and then move the origin to where it needs to be based on the offset
    const Vector2i32 startingPosition = GetCellVectorFromIndex(grid, GetGridCenterIndex(grid));
    map->origin = (Vector2i32){ startingPosition.x - map->offset.x, startingPosition.y - map->offset.y};
    return map;
}

#define BUFFER_SIZE 32
void LoadTileMap(TileMap* map, const char* fileName)
{
    if (!map) {
        Log(LOG_ERR, "<TileMap.c> (LoadTileMap) Tile map is invalid, not loading from file, returning!");
        return;
    }

    FILE* file = fopen(fileName, "r");
    if (!file) {
        Log(LOG_ERR, "<TileMap.c> (LoadTileMap) Tile map file did not load, returning.");
        return;
    }
    
    char buffer[BUFFER_SIZE];

    //generate the amount of layers specified in the file
    unsigned int layercnt = 0;
    if (fgets(buffer, sizeof(buffer), file) != NULL)
        layercnt = STR_TO_INT(&buffer[8]);
    GenerateLayers(map, layercnt);

    
    if (fgets(buffer, sizeof(buffer), file) != NULL)
        map->groundLayerIndex = STR_TO_INT(&buffer[14]);

    memset(buffer, 0, sizeof(buffer));

    //take into account that the first loop will need to incriment by one upon encountering the fisrt layer indention
    int currentLayer = -1;
    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        if (strcmp(buffer, "\n") == 0) continue;

        size_t lineLen = strlen(buffer);

        //ignore the newline characters
        if (lineLen > 0 && buffer[lineLen - 1] == '\n' || buffer[lineLen - 1] == '\r')
            buffer[--lineLen] = '\0';

        //ignore all the dead space and incriment when meeting the next layer
        if (strcmp(buffer, "...") == 0) { currentLayer++; continue; };
        AddTileToLayer(map, currentLayer, (Tile){STR_TO_INT(buffer), 0});

        memset(buffer, 0, sizeof(buffer));
    }

    fclose(file);
    return;
}

//void AddTileMapLayer(TileMap* tilemap, TileLayer newLayer)
//{
//    newLayer.gridPositions
//}

//trying to fix this drawing in the wrong spot, too much coughing going on, cant focus.
//I am setting offsets and stuff in the init function now as well
void DrawTileMap(TileMap* tileMap, Grid* grid, const TextureAtlas* atlas)
{
    Vector2f topLeftCornerStart = GetCellCenterVector(grid, tileMap->origin);
    Rectangle src = (Rectangle){ 0, 0, 32, 32 }; //start at negative 32 to offset the first texture in the atlas
    Rectangle dest = (Rectangle){ topLeftCornerStart.x - (grid->cellSize.x / 2), topLeftCornerStart.y - (grid->cellSize.y / 2), grid->cellSize.x, grid->cellSize.y};

    for (size_t i = 0; i < tileMap->layers._size; i++)
    {
        TileDynArr* tiles = TileLayerDynArrGet(&tileMap->layers, i);
        if (!tiles) {
            Log(LOG_ERR, "<TimeMap.c> (DrawTileMap) Tiles in layer %i are invalid!", i);
            return;
        }

        if(i % tileMap->dimensions.x)

        for (size_t y = 0; y < tiles->_size; y++)
        {
            Tile* tile = TileDynArrGet(tiles, y);
            if (!tile || tile->id == 0) continue;

            src.x = (tile->id * 32) - 32;
            

            DrawTexturePro(atlas->texture, src, dest, (Vector2) { 0, 0 }, 0, WHITE);

            dest.x += grid->cellSize.x;

            if (y != 0 && tileMap->dimensions.x % y == 0)
            {
                dest.x = dest.x - (tileMap->origin.x * tileMap->dimensions.x);
                dest.y += grid->cellSize.y;
            }
        }
    }

}

void GenerateLayers(TileMap* map, unsigned int amnt)
{
    //map should already be tested and valid, but do another check to be sure
    if (!map) return;

    //initialize the tiles for the layer to be given
    TileDynArr layerTiles = TileDynArrInit();
    map->layers = TileLayerDynArrInit();

    for(int i = 0; i < amnt; i++)
        TileLayerDynArrPushBack(&map->layers, (TileLayer){layerTiles, true});
}

void AddTileToLayer(TileMap* map, const int layerIndex, Tile tile)
{
    TileLayer* layer = TileLayerDynArrGet(&map->layers, layerIndex);
    TileDynArrPushBack(&layer->tiles, tile);
}
