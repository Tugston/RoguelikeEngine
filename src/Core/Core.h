#pragma once

#include "Logger.h"

#include <assert.h>
#include <stdint.h>

#ifdef EG_DEBUG
	#ifndef EG_ASSERT
		#define EG_ASSERT(...) assert(__VA_ARGS__)
	#endif
#else
	#ifndef EG_ASSERT
		#define EG_ASSERT(x)
	#endif
#endif

#ifndef bool
#define bool int
#define True 1
#define False 0
#endif

typedef uint32_t UINT32;
typedef uint8_t UINT8;
