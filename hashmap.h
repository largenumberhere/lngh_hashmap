/*
    # A simple hashmap in C.
    Written for C in C.

    The memory model of this hashmap is straightforward, you pass in pointers to keys and 
    values that you manage. *You* are responsible for allocating freeing, and removing any type as needed.

    This decision was not chosen lightly, it allows for a simple and predictable API that is also very flexible. 
    You may pass in a pointer to any type along with your own hashing, comparison and formatting functions. 
    For your convienience, prebuilt callbacks are provided for string, integer and pointer handling.

    However, there are plenty of implications of this design choice, the typical memory class of bugs are very relevant here.
    One example is that any malloc'd key/value must be fetched, removed, and freed before replacing the value.
    Another example, is that any stack-allocated items that are passed in without care may become stale pointers.
    It is something to be aware of.

    Basic usage:
    ```
    LnghHashmap map;
    lnghmapInit(&map, lnghCompareString, lnghHashString);
    
    const char* a = "aaa";
    const char* b = "ccc";
    const char* c = "ddd";
    lnghmapInsert(&map, a, b);
    lnghmapInsert(&map, b, c);
    lnghmapInsert(&map, b, a);
    lnghHashmapPrint(&map);

    lnghmapDeinit(&map);
    ```
*/
#ifndef LNGH_HASHMAP_H
#define LNGH_HASHMAP_H

#include <stdio.h>
#include <stdbool.h>
#ifndef LNGH_BUCKETS
#define LNGH_BUCKETS 1024
#endif


// function-pointer to size_t hash(const void* const a)
typedef unsigned long long (*LnghHashFunc) (const void*  const);

// function-pointer to int compare(const void*, const void* b)
typedef int (*LnghCompareFunc) (const void* const a, const void* const b);

// function-pointer to void format(const void* const a, const FILE* const streamOut)
typedef void (*LnghFormatItemFunc) (const void* const a, const FILE* const streamOut);

// A simple hashmap that stores only pointer types. use the lnghmapInit function to make it
typedef struct {
    /* internal implementation details */
    LnghHashFunc hashFunc;
    LnghCompareFunc compareFunc;  
    LnghFormatItemFunc keyFormatFunc;
    LnghFormatItemFunc valueFormatFunc;
    void* items;    // hidden type
} LnghHashmap;

// Create a map using the specified hashing and equality
void lnghmapInit(LnghHashmap* map_out, LnghCompareFunc comparer, LnghHashFunc hasher);

// set a callback for handling displaying the map's keys
void lnghmapSetKeyFormatter(LnghHashmap* map, LnghFormatItemFunc keyFormatter);

// set a callback for handling displaying the map's values
void lnghmapSetValueFormatter(LnghHashmap* map, LnghFormatItemFunc valueFormatter);

// Delete the map and free any internal resources
void lnghmapDeinit(LnghHashmap* map);

// Insert or replace a value. NB: You are responsible for ensuring key_ptr and value_ptr are valid pointers while this hashmap exists
void lnghmapInsert(LnghHashmap* map, const void* const key_ptr, const void* const value_ptr);

// returns null if not found
void* lnghmapRemove(LnghHashmap* map, void* const key_ptr); 

bool lnghmapContains(LnghHashmap* map, void* const key_ptr);

// Get a copy of the value_ptr. returns NULL if not found
void* lnghmapGet(LnghHashmap* map, void* const key_ptr);

// Get a copy of the key_ptr and value_ptr. returns NULL if not found
void lnghmapGetPair(LnghHashmap* map, void* const key_ptr, void** key_out, void** value_out);

// See the hashmap's data
void lnghHashmapFormat(LnghHashmap* map, FILE* outputStream);

// Print the hashmap's data
void lnghHashmapPrint(LnghHashmap* map);

// Some prebuilt functions for callbacks
unsigned long long lnghHashInt (const void* const a);
int lnghCompareInt(const void* const a, const void* const b);
void lnghFormatInt(const void* const a, const FILE* const streamOut) ;

unsigned long long lnghHashString (const void* const a);
int lnghCompareString(const void* const a, const void* const b);
void lnghFormatString(const void* const a, const FILE* const streamOut);

void lnghFormatPtr(const void* const a, const FILE* const streamOut);

// Iterate the hashmap's keys and values
typedef struct {
    /* internal implementation details */
    LnghHashmap* map;
    size_t bucket_pos;
    void* node;
} LnghHashmapIter;

// create an interator
void lnghmapIter(LnghHashmap* map, LnghHashmapIter* iter_out);

// check if iterator is not done yet
bool lnghmapIterHasNext(LnghHashmapIter* iter);

// advance the iterator
void lnghmapIterNext(LnghHashmapIter* iter, void** key_ptr_out, void** value_ptr_out); 

#endif

