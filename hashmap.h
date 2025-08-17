#ifndef LNGH_HASHMAP_H
#define LNGH_HASHMAP_H

#define LNGH_BUCKETS 1024
typedef unsigned long long (*LnghHashFunc) (const void*); // pointer to size_t hash(const void* a)
typedef int (*LnghCompareFunc) (const void* a, const void* b); // pointer to int compare(const void*, const void* b)
typedef struct {
    LnghHashFunc hashFunc;
    LnghCompareFunc compareFunc;  
    void* items;    // hidden type
} LnghHashmap;

void lnghmapInit(LnghHashmap* map_out, LnghCompareFunc comparer, LnghHashFunc hasher);
void lnghmapDeinit(LnghHashmap* map);
void lnghmapInsert(LnghHashmap* map, void* const key_ptr, void* const value_ptr);
void lnghmapRemove(LnghHashmap* map, void* const key_ptr);
void* const lnghmapGet(LnghHashmap* map, void* const key_ptr);

unsigned long long lnghHashInt (const void* const a);
int lnghCompareInt(const void* a, const void* const b);
unsigned long long lnghHashString (const void* const a);
int lnghCompareString(const void* a, const void* const b);

#endif

