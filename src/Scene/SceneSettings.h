#ifndef SCENE_DEFINES_H
#define SCENE_DEFINES_H

#include "../Core/Maths/Vector2.h"

//All the simple customizable options to adjust the scene

typedef struct SceneSettings {
	Vector2i32 dimensions;
	Vector2i8 tilemapChunkSize;
	int area;
} SceneSettings;

extern SceneSettings GlobalSceneSettings;

#endif
