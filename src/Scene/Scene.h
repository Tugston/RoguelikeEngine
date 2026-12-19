#ifndef SCENE_H
#define SCENE_H

#include "../Core/Maths/Transform.h"
#include "../Core/Core.h"

typedef struct Grid Grid;

/// <summary>
/// Holds all data and provides utility functions to setup, organize, and run the scene.
/// </summary>
typedef struct Scene {
	Grid* grid;
	Transform2f origin;
} Scene;

/// <summary>
/// Allocates memory for a new scene, calculates the transform, and then generates the grid.
/// </summary>
/// <param name="sceneOrigin">Sets the transform of every sprite in the game by utilizing the grid</param>
/// <param name="centerGrid">Flag for putting the very center tile in the middle of the screen or have the origin location be the top left of the grid</param>
/// <returns>A reference to the newly created scene</returns>
Scene* CreateScene(Transform2f sceneOrigin, bool centerGrid);

/// <summary>
/// Called in order to delete and setup changing the scene.
/// </summary>
/// <param name="scene">The currently active scene</param>
void UnloadScene(Scene* scene);

#endif