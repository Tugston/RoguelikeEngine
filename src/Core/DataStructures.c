#include "DataStructures.h"

#include<stdio.h>
#include<memory.h>

#include "Logger.h"

/*
//macro to give any heap allocated data structures a breathing room buffer
#define DEFAULT_CAPACITY(x) ((x > 0) ? x * 2 : 4)


#define ALLOCATE_DYN_ARRAY_MEM malloc(size * sizeof(void*))


static inline void CheckAbortProgram(const void* structureItem, const char* msg);

DynamicArray CreateDynamicArray(size_t size)
{
	DynamicArray dynArray;
	dynArray._arrayItems = ALLOCATE_DYN_ARRAY_MEM;

	CheckAbortProgram(dynArray._arrayItems, "<DataStructures.h> (CreateDynamicArray) Dynamic array memory failed to allocate! Memory allocation will be undefined throughout entire program!");

	dynArray._capacity = DEFAULT_CAPACITY(size);
	dynArray._size = 0;

	return dynArray;
}

DynamicArray CreateDynamicArrayFromArray(dynamic_store initItems, size_t size)
{
	DynamicArray dynArray;
	dynArray._capacity = DEFAULT_CAPACITY(size);
	dynArray._size = size;
	dynArray._arrayItems = ALLOCATE_DYN_ARRAY_MEM;

	//testing here for now, move to below the allocat_dyn_array_mem
	CheckAbortProgram(dynArray._arrayItems, "<DataStructures.h> (CreateDynamicArray) Dynamic array memory failed to allocate! Memory allocation will be undefined throughout entire program!");


	if (initItems != NULL && size > 0)
		memcpy(dynArray._arrayItems, initItems, sizeof(void*) * size);

	return dynArray;
}

void* GetDynamicArrayElement(const DynamicArray* arr, size_t index)
{
	//use the current fully initialized memory size rather than the full capacity of the array
	if (index >= arr->_size)
	{
		Log(LOG_WARN, "<DataStructures.c> (GetDynamicArrayElement) Index out of bounds!");
		return NULL;
	}

	return arr->_arrayItems[index];
}

inline void CheckAbortProgram(const void* structureItem, const char* msg)
{
	if (structureItem == NULL)
	{
		Log(LOG_CRIT, msg);
		exit(EXIT_FAILURE); //no need to assert, because this needs to be in production
	}
}*/
