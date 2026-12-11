#include "Grid.h"

#include "SceneSettings.h"

#include <raylib.h>
#include <malloc.h>

static Vector2i32 GetCellPosition(int index);
static Vector2f GetCellSize(Grid* grid);

//should be fine, there should not be global macros with these generic names... should
#define DIMENSIONS	GlobalSceneSettings.dimensions
#define AREA		GlobalSceneSettings.area

Grid* GenerateGrid(Vector2i8 dimensions, Transform2f transform) {
	Grid* grid = (Grid*)malloc(sizeof(Grid));
	if (grid == NULL) return;

	//set the offset and global area size
	grid->transform = transform;
	AREA = dimensions.x * dimensions.y;

	grid->cellSize = GetCellSize(grid);

	return grid;
}

void DestroyGrid(Grid* grid)
{
	free(grid);
}

Vector2f GetCellCenter(const int cellIndex, Grid* grid)
{
	if (!grid) {
		Log(LOG_ERR, "<Grid.c> (GetCellCenter) grid is invalid! Returning 0, 0.");
		return ZERO_VEC2_F;
	}


	const Vector2f cellSize = grid->cellSize;

	//where in the 1d array the 2d position is from being set during grid generation
	const Vector2i32 specificCellPos = GetCellPosition(cellIndex);

	//multiply to get the position and then add the offset
	const Transform2f gridTrans = grid->transform;
	const float xCenter = (cellSize.x * specificCellPos.x) + (cellSize.x / 2) + gridTrans.location.x;
	const float yCenter = (cellSize.y * specificCellPos.y) + (cellSize.y / 2) + gridTrans.location.y;
	Vector2f center = (Vector2f){ xCenter, yCenter};

	return center;
}

Vector2f GetCellCenterVector(Vector2i8 position, Grid* grid)
{
	if (!grid) {
		Log(LOG_ERR, "<Grid.c> (GetCellCenterVector) grid is invalid! Returning 0, 0.");
		return ZERO_VEC2_F;
	}

	const Vector2f cellSize = grid->cellSize;

	const Transform2f gridTrans = grid->transform;
	const float xCenter = cellSize.x * position.x + (cellSize.x / 2) + gridTrans.location.x;
	const float yCenter = cellSize.y * position.y + (cellSize.y / 2) + gridTrans.location.y;
	Vector2f center = (Vector2f){ xCenter, yCenter};

	return center;
}

Vector2f GetCellSize(Grid* grid)
{
	if (!grid) {
		Log(LOG_WARN, "<Grid.h> (GetCellSize) Grid is invalid, returning 0 size!");
		return ZERO_VEC2_F;
	}

	const int scaleX = grid->transform.scale.x;
	const int scaleY = grid->transform.scale.y;
	const int gridX = DIMENSIONS.x;
	const int gridY = DIMENSIONS.y;

	//undefined and zero should just return
	if (scaleX == 0 || scaleY == 0 || gridX == 0 || gridY == 0)
	{
		Log(LOG_ERR, "<Grid.c> (GetCellSize) Dimensions and transform size are zero, returning!");
		return;
	}

	const float cellWidth = (float)scaleX / gridX; //convert to float to get the rounding during the operation
	const float cellHeight = (float)scaleY / gridY;
	return (Vector2f) {cellWidth, cellHeight};
}

static Vector2i32 GetCellPosition(int index)
{
	UINT32 width = DIMENSIONS.x;

	//O(1) to set the X and Y based on the width
	Vector2i32 pos = { index % width, index / width};
	return pos;
}
