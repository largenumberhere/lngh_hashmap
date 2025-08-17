#include <stdio.h>
#ifndef LNGH_HASHMAP_H
#define LNGH_HASHMAP_H

#define LNGH_BUCKETS 1024
typedef unsigned long long (*LnghHashFunc) (const void*); // pointer to size_t hash(const void* a)
typedef int (*LnghCompareFunc) (const void* a, const void* b); // pointer to int compare(const void*, const void* b)
typedef void (*LnghFormatItemFunc) (const void* a, FILE* streamOut);

// A simple hashmap that stores only pointer types
typedef struct {
    LnghHashFunc hashFunc;
    LnghCompareFunc compareFunc;  
    LnghFormatItemFunc keyFormatFunc;
    LnghFormatItemFunc valueFormatFunc;
    void* items;    // hidden type
} LnghHashmap;

// Create a map using the specified hashing, equality and print functions 
void lnghmapInit(LnghHashmap* map_out, LnghCompareFunc comparer, LnghHashFunc hasher);

// set a custom formatter for hashmapFormat
void lnghmapSetKeyFormatter(LnghHashmap* map, LnghFormatItemFunc keyFormatter);
void lnghmapSetValueFormatter(LnghHashmap* map, LnghFormatItemFunc valueFormatter);

void lnghmapDeinit(LnghHashmap* map);
void lnghmapInsert(LnghHashmap* map, void* const key_ptr, void* const value_ptr);
void* lnghmapRemove(LnghHashmap* map, void* const key_ptr);

// Get a copy of the value_ptr
void* lnghmapGet(LnghHashmap* map, void* const key_ptr);

void hashmapFormat(LnghHashmap* map, FILE* outputStream);
void hashmapPrint(LnghHashmap* map);

unsigned long long lnghHashInt (const void* const a);
int lnghCompareInt(const void* a, const void* const b);
void lnghFormatInt(const void* a, FILE* streamOut);

unsigned long long lnghHashString (const void* const a);
int lnghCompareString(const void* a, const void* const b);
void lnghFormatString(const void* a, FILE* streamOut);

#endif

