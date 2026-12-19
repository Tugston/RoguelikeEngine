#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include "../Logger.h"
#include "../Core.h"
#include <stdlib.h>
#include <string.h>

//4 is defaulted for 0 based on being a multiple of 2
#define DEFAULT_ALLOCATION_SIZE(x) ((x > 0) ? x * 2 : 4)

#define DEFINE_GUARD(a, b) a##b
#define EVAL(a, b) DEFINE_GUARD(a, b)

//Data is the values being stored
//Max capacity is the end of the dynamic array
//Size is the current index of the valid element
//Values in the struct are meant to be read only for direct access, utilize functions for modifications
#define CREATE_DYN_ARR(type, name)																						\
typedef struct name {																									\
	type* _data;																										\
	size_t	_maxCapacity;																								\
	size_t	_size;																										\
} name;																													\


//Create a brand new dynamic array with the maximum size of 8
//If memory allocation screws up, crash the application completely
#define DYN_ARR_INIT(type, name)																						\
static inline name name##Init()																							\
{																														\
	name arr;																											\
	arr._maxCapacity = DEFAULT_ALLOCATION_SIZE(4);																		\
	arr._data = (type*)calloc(DEFAULT_ALLOCATION_SIZE(4), sizeof(type));												\
	arr._size = 0;																										\
	if(!arr._data) {																									\
		Log(LOG_CRIT, "<DataStructures.h> (Dynamic Array) Failed to allocate memory. Shutting Down!");					\
		exit(EXIT_FAILURE);																								\
	}																													\
	return arr;																											\
}											

//Create a new standalone dynamic array from an already existing one
//Calloc is called in order to set all bits to 0 and be NULL
//Crash the application if memory fails to allocate properly
#define DYN_ARR_INIT_FRM_ARR(type, name)																				\
static inline name name##InitDynArrFromArr(name* otherArr)																\
{																														\
	name arr;																											\
	arr._data = (type*)calloc(DEFAULT_ALLOCATION_SIZE((otherArr->_maxCapacity)), sizeof(type));							\
	memcpy(arr._data, otherArr->_data, otherArr->_maxCapacity * sizeof(type));											\
	arr._maxCapacity = otherArr->_maxCapacity;																			\
	arr._size = otherArr->_size;																						\
	if(!arr._data) {																									\
		Log(LOG_CRIT, "<DataStructures.h> (Dynamic Array) Failed to copy memory. Shutting Down!");						\
		exit(EXIT_FAILURE);																								\
	}																													\
	return arr;																											\
}

//Ensure the index being assigned to is valid
//Grab the address of the ptr index and copy the incoming data into it
#define DYN_ARR_ASGN_IDX(type, name)																					\
static inline void name##AssignIndex(name* arr, size_t idx, type data)													\
{																														\
	if(idx > arr->_size) {																								\
		Log(LOG_WARN, "<DataStructures.h> (Dynamic Array) Assigning index out of range, returning!");					\
		return;																											\
	}																													\
	type* targetAddress	= (type*)arr->_data + idx;																		\
	memcpy(targetAddress, &data, sizeof(type));																			\
}

//Ensure new size is not 0 and is a multiple of 2 and determine if the incoming space value is utilized or the current space is just doubled.
//Reallocate more memory and crash the program if this fails.
//Set all the new data to NULL by counting the bytes into the start of the new reservation and ending at the end by using the difference in size before and after.
#define DYN_ARR_RSRV(type, name)																						\
static inline void name##Reserve(name* arr, size_t space)																\
{																														\
	const size_t defaultSize = DEFAULT_ALLOCATION_SIZE(space);															\
	size_t newSize = (defaultSize > arr->_maxCapacity * 2) ? defaultSize : arr->_maxCapacity * 2;						\
	size_t oldCapacity = arr->_maxCapacity;																				\
	arr->_data = realloc(arr->_data, newSize * sizeof(type));															\
	arr->_maxCapacity = newSize;																						\
	if(arr->_data == NULL)																								\
	{																													\
		Log(LOG_CRIT, "<DataStructures.h> (Dynamic Array) Failed to reserve array, shutting down!");					\
		exit(EXIT_FAILURE);																								\
	}																													\
	memset((char*)arr->_data + (oldCapacity * sizeof(type)), 0, (newSize - oldCapacity) * sizeof(type));				\
}

//Incriment the size up one and double the array size if more space is needed.
//Then, call the AssignIndex function to assign the data.
#define DYN_ARR_PSH_BCK(type, name)																						\
static inline void name##PushBack(name* arr, type data)																	\
{																														\
	arr->_size++;																										\
	if (arr->_size >= arr->_maxCapacity)																				\
		name##Reserve(arr, 0);																							\
	name##AssignIndex(arr, arr->_size - 1, data);																		\
}

//Ensure resize does not go below zero and crash the application.
//If the new size is greater than the capacity, reserve more memory. If not, just adjust the size.
//Recommended to call the shrink to fit function if shrinking a very large array down significantly.
#define DYN_ARR_RSZ(name)																								\
static inline void name##Resize(name* arr, size_t newSize)																\
{																														\
	if(newSize < 0) {																									\
		Log(LOG_WARN, "<DataStructures.h> (Dynamic Array) Can't resize array below zero, returning!");					\
		return;																											\
	}																													\
	if(newSize > arr->_maxCapacity)																						\
		name##Reserve(arr, newSize);																					\
	arr->_size = newSize;																								\
}

//Completely free the entire dynamic array
#define DYN_ARR_CLR(name)																								\
static inline void name##Clear(name* arr)																				\
{																														\
	if(!arr->_data)																										\
	{																													\
		Log(LOG_MSG, "<DataStructures.h> (Dynamic Array) Already cleared!");											\
		return;																											\
	}																													\
	free(arr->_data);																									\
}																														\

//return a reference to the object at an index if it is within the size.
//Accessing data outside of the size is not guaranteed to be safe, even if there is valid data.
#define DYN_ARR_GET(type, name)																							\
static inline type* name##Get(name* arr, size_t index)																	\
{																														\
	if(index < arr->_size)																								\
		return &arr->_data[index];																						\
	Log(LOG_WARN, "<DataStructures.h> (Dynamic Array) Trying to access out of range index, returning NULL!");			\
	return NULL;																										\
}

#define DECLARE_DYN_ARR(type, name)																						\
	CREATE_DYN_ARR(type, name)																							\
	DYN_ARR_INIT(type, name)																							\
	DYN_ARR_INIT_FRM_ARR(type, name)																					\
	DYN_ARR_ASGN_IDX(type, name)																						\
	DYN_ARR_RSRV(type, name)																							\
	DYN_ARR_PSH_BCK(type, name)																							\
	DYN_ARR_RSZ(name)																									\
	DYN_ARR_CLR(name)																									\
	DYN_ARR_GET(type, name)
	
	


DECLARE_DYN_ARR(int, IntDynArr)
DECLARE_DYN_ARR(UINT8, UINT8DynArr)


#endif