#include "Scene.h"

#include <malloc.h>
#include <math.h>
#include <raylib.h>

#include "Grid.h"
#include "SceneSettings.h"

Scene* CreateScene(Transform2f sceneOrigin, bool centerGrid)
{
	Scene* scene = malloc(sizeof(Scene));
	if (!scene)
	{
		Log(LOG_ERR, "<Scene.c> (CreateScene) Failed to create scene.");
		return;
	}

	scene->origin = sceneOrigin;

	//need to go in the opposite direction of the screen coords so multiplying by -1
	if (centerGrid)
		scene->origin.location = (Vector2f){(sceneOrigin.scale.x / 2) * -1, (sceneOrigin.scale.y / 2) * -1};

	scene->grid = GenerateGrid((Vector2i8){GlobalSceneSettings.dimensions.x, GlobalSceneSettings.dimensions.y}, scene->origin);

	Log(LOG_MSG, "Scene Successfully Created");
	return scene;
}

void UnloadScene(Scene* scene)
{
	DestroyGrid(scene->grid);
}
