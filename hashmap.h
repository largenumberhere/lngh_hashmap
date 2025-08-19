#include <stdio.h>
#include <stdbool.h>
#ifndef LNGH_HASHMAP_H
#define LNGH_HASHMAP_H
#define LNGH_BUCKETS 1024

typedef unsigned long long (*LnghHashFunc) (const void*  const); // pointer to size_t hash(const void* a)
typedef int (*LnghCompareFunc) (const void* const a, const void* const b); // pointer to int compare(const void*, const void* b)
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

// Create a map using the specified hashing and equality. Everything else is set to defaults
void lnghmapInit(LnghHashmap* map_out, LnghCompareFunc comparer, LnghHashFunc hasher);

// set a custom formatting options for lnghHashmapFormat
void lnghmapSetKeyFormatter(LnghHashmap* map, LnghFormatItemFunc keyFormatter);
void lnghmapSetValueFormatter(LnghHashmap* map, LnghFormatItemFunc valueFormatter);

// cleanup any resources
void lnghmapDeinit(LnghHashmap* map);

// Insert or replace a value. NB: You are responsible for ensuring key_ptr and value_ptr are valid pointers while this hashmap exists
void lnghmapInsert(LnghHashmap* map, const void* const key_ptr, const void* const value_ptr);

// returns null if not found
void* lnghmapRemove(LnghHashmap* map, void* const key_ptr); 
bool lnghmapContains(LnghHashmap* map, void* const key_ptr);

// Get a copy of the value_ptr
void* lnghmapGet(LnghHashmap* map, void* const key_ptr);
void lnghmapGetPair(LnghHashmap* map, void* const key_ptr, void** key_out, void** value_out);

// See the hashmap's data
void lnghHashmapFormat(LnghHashmap* map, FILE* outputStream);
void lnghHashmapPrint(LnghHashmap* map);

// Some prebuilt functions for callbacks
unsigned long long lnghHashInt (const void* const a);
int lnghCompareInt(const void* const a, const void* const b);
void lnghFormatInt(const void* const a, const FILE* const streamOut) ;

unsigned long long lnghHashString (const void* const a);
int lnghCompareString(const void* const a, const void* const b);
void lnghFormatString(const void* const a, const FILE* const streamOut);

void lnghFormatPtr(const void* const a, const FILE* const streamOut);


typedef struct {
    /* internal implementation details */
    LnghHashmap* map;
    size_t bucket_pos;
    void* node;
} LnghHashmapIter;
void lnghmapIter(LnghHashmap* map, LnghHashmapIter* iter_out);
bool lnghmapIterHasNext(LnghHashmapIter* iter);
void lnghmapIterNext(LnghHashmapIter* iter, void** key_ptr_out, void** value_ptr_out); 

#endif

