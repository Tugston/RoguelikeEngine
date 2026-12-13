#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include "Logger.h"
#include <stdlib.h>

//4 is defaulted for 0 based on being a multiple of 2
#define DEFAULT_ALLOCATION_SIZE(x) ((x > 0) ? x * 2 : 4)

#define DEFINE_GUARD(a, b) a##b
#define EVAL(a, b) DEFINE_GUARD(a, b)

//Data is the values being stored
//Max capacity is the end of the dynamic array
//Size is the current index of the valid element
//Values in the struct are meant to be read only for direct access, utilize functions for modifications
#define CREATE_DYN_ARR(type, name)																						\
typedef struct {																										\
	type* _data;																										\
	size_t	_maxCapacity;																								\
	size_t	_size;																										\
} name;																													\


//Create a brand new dynamic array with the maximum size of 8
#define DYN_ARR_INIT(type, name)																						\
name name##Init()																										\
{																														\
	IntDynArr arr;																										\
	arr._maxCapacity = DEFAULT_ALLOCATION_SIZE(4);																		\
	arr._data = malloc(sizeof(type) * DEFAULT_ALLOCATION_SIZE(4));														\
	arr._size = 0;																										\
	if(arr._data == NULL) {																								\
		Log(LOG_CRIT, "<DataStructures.h> (Dynamic Array) Failed to allocate memory. Shutting Down!");					\
		exit(EXIT_FAILURE);																								\
	}																													\
}											

#define DYN_ARR_INIT_FRM_ARR(name)																						\
name name##InitDynArrFromArr(name otherArr)																				\
{																														\
	IntDynArr arr;																										\
	memcpy(arr._data, otherArr._data, otherArr._maxCapacity);															\
	arr._maxCapacity = otherArr._maxCapacity;																			\
	arr._size = otherArr._size;																							\
	if(arr._data == NULL) {																								\
		Log(LOG_CRIT, "<DataStructures.h> (Dynamic Array) Failed to copy memory. Shutting Down!");						\
		exit(EXIT_FAILURE);																								\
	}																													\
}

#define DYN_ARR_ASGN_IDX(type, name)																					\
void name##AssignIndex(name* arr, size_t idx, type* data)																\
{																														\
	if(idx > arr->_size) {																								\
		Log(LOG_WARN, "<DataStructures.h> (Dynamic Array) Assigning index out of range, returning!");					\
		return;																											\
	}																													\
	const size_t dataSize = idx * sizeof(name);																			\
	char* targetAddress	= (char*)arr->_data + dataSize;																	\
	memcpy(targetAddress, data, dataSize);																				\
}

#define DYN_ARR_RSRV(type, name)																						\
void name##Reserve(name* arr, size_t space)																				\
{																														\
	const size_t defaultSize = DEFAULT_ALLOCATION_SIZE(space);															\
	size_t newSize = (defaultSize > arr->_maxCapacity * 2) ? defaultSize : arr->_maxCapacity * 2;						\
	arr->_data = realloc(arr->_data, newSize * sizeof(type));															\
	arr->_maxCapacity = newSize;																						\
	if(arr->_data == NULL)																								\
	{																													\
		Log(LOG_CRIT, "<DataStructures.h> (Dynamic Array) Failed to reserve array, shutting down!");					\
		exit(EXIT_FAILURE);																								\
	}	\
}

#define DYN_ARR_PSH_BCK(type, name)																						\
void name##PushBack(name* arr, type* data)																				\
{																														\
	arr->_size++;																										\
	if (arr->_size >= arr->_maxCapacity)																				\
		name##Reserve(arr, 0);																							\
	name##AssignIndex(arr, arr->_size, data);																			\
}

//recommended to call the shrink to fit function if shrinking a very large array down significantly
#define DYN_ARR_RSZ(name)																								\
void name##Resize(name* arr, size_t newSize)																			\
{																														\
	if(newSize < 0) {																									\
		Log(LOG_WARN, "<DataStructures.h> (Dynamic Array) Can't resize array below zero, returning!");					\
		return;																											\
	}																													\
	const size_t diff = abs(arr->_maxCapacity - newSize);																\
	if(newSize > arr->_maxCapacity) {																					\
		name##Reserve(arr, diff);																						\
		return;																											\
	}																													\
	arr->_size = newSize;																								\
}


#define DYN_ARR_CLR(name)																								\
void name##Clear(name* arr)																								\
{																														\
	if(arr->_data == NULL)																								\
	{																													\
		Log(LOG_MSG, "<DataStructures.h> (Dynamic Array) Already cleared!");											\
		return;																											\
	}																													\
	free(arr->_data);																									\
}																														\

#define DECLARE_DYN_ARR(type, name)																						\
	CREATE_DYN_ARR(type, name)																							\
	DYN_ARR_INIT(type, name)																							\
	DYN_ARR_INIT_FRM_ARR(name)																							\
	DYN_ARR_ASGN_IDX(type, name)																						\
	DYN_ARR_RSRV(type, name)																							\
	DYN_ARR_PSH_BCK(type, name)																							\
	DYN_ARR_RSZ(name)																									\
	DYN_ARR_CLR(name)																									\
	
	


DECLARE_DYN_ARR(int, IntDynArr)


#endif