#ifndef TEXTURE_ATLAS_H
#define TEXTURE_ATLAS_H

#include <raylib.h>
#include "Maths/Vector2.h"

typedef struct TextureAtlas {
	Texture2D texture;
	UINT8 tileSize;
	Vector2i8 dimensions;
} TextureAtlas;

inline TextureAtlas InitializeTextureAtlas(const char* textureFile, UINT8 pixelDimensions) {
	TextureAtlas textureTemp = {0};
	textureTemp.texture = LoadTexture(textureFile); //loading errors should be handled by raylib
	textureTemp.tileSize = pixelDimensions;
	textureTemp.dimensions.x = (UINT8)(textureTemp.texture.width / pixelDimensions);
	textureTemp.dimensions.y = (UINT8)(textureTemp.texture.height / pixelDimensions);
	return textureTemp;
};

#endif