#ifndef GRID_H
#define GRID_H

#include "../Core/Maths/Transform.h"

/// <summary>
/// Grid contains all the utility and math to calculate the dimensions and locations for everything to be in a grid pattern.
/// </summary>
typedef struct Grid {
	Transform2f transform;
	Vector2f cellSize;
} Grid;

/// <summary>
/// Allocates a grid and assigns all the default values and calculations then returns it.
/// </summary>
/// <param name="dimensions">X and Y cell count for the size of the grid</param>
/// <param name="transform">World transform offset for the grid to adjust the position of everything</param>
/// <returns>A completed and setup grid pointer</returns>
Grid* GenerateGrid(Vector2i32 dimensions, Transform2f transform);

/// <summary>
/// Frees all the grid memory.
/// </summary>
/// <param name="grid">The grid the Scene is currently using.</param>
void DestroyGrid(Grid* grid);

/// <summary>
/// Returns the center of the cell given the index of the cell in screen space. Grabs the cell size, calculates the 2d array position, and then calculates the offset for the given cell.
/// </summary>
/// <param name="cellIndex">The index of the cell in the 1d array</param>
/// <param name="grid">The Scene grid</param>
/// <returns>The window position of the center of the cell</returns>
Vector2f GetCellCenter(Grid* grid, const int cellIndex);

/// <summary>
/// Returns the center of the cell given the position of the cell in a 2d grid space. Calculates the 2d array position and the offset for the given cell position.
/// </summary>
/// <param name="position">The 2d grid position of the cell</param>
/// <param name="grid">The Scene grid</param>
/// <returns>The window position of the center of the cell</returns>
Vector2f GetCellCenterVector(Grid* grid, Vector2i32 position);

UINT32 GetGridCenterIndex(Grid* grid);

Vector2i32 GetCellVectorFromIndex(Grid* grid, const int cellIndex);

UINT32 GetCellIndexFromWorldPosition(Grid* grid, const Vector2f position);

#endif
