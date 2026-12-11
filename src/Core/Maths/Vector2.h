#pragma once

#include "../Core.h"

#ifndef ZERO_VEC2_F
#define ZERO_VEC2_F		(Vector2f){0.f, 0.f}
#endif

typedef struct {
	float x;
	float y;
} Vector2f;

#ifndef ZERO_VEC2_I
#define ZERO_VEC2_I		(Vector2i){0, 0}
#endif

typedef struct {
	int x;
	int y;
} Vector2i;

#ifndef ZERO_VEC2_I32
#define ZERO_VEC2_I32	(Vector2i32){0, 0}
#endif

typedef struct {
	UINT32 x;
	UINT32 y;
} Vector2i32;

#ifndef ZERO_VEC2_I8
#define ZERO_VEC2_I8	(Vector2i8){0, 0}
#endif

typedef struct {
	UINT8 x;
	UINT8 y;
} Vector2i8;