#pragma once

#include "Vector2.h"

#ifndef ZERO_TRNSFRM2_F
#define ZERO_TRNSFRM2_F (Transform2f){ZERO_VEC2_F, ZERO_VEC2_F, ZERO_VEC2_F}
#endif

typedef struct {
	Vector2f location;
	Vector2f rotation;
	Vector2f scale;
} Transform2f;
