#include <hashmap.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct item_t {
    void* key_ptr;
    void* value_ptr;
    struct item_t* next;
} Item;

typedef struct {
    Item dummyHeadNodes[LNGH_BUCKETS];
} Items ;

#define TODO()  \
    fprintf(stderr, "This is TODO! %s %i", __FILE__, __LINE__);  \
    exit(1);

void lnghmapInit(LnghHashmap* map_out, LnghCompareFunc comparer, LnghHashFunc hasher) {
    map_out->compareFunc = comparer;
    map_out->hashFunc = hasher;
    map_out->items = (void*) (Items*) calloc(sizeof(Items), 1);
}

void lnghmapDeinit(LnghHashmap* map) {
    for (size_t i = 0; i < LNGH_BUCKETS; i++) {
        Items* items = (Items*) map->items;
        Item* dummy =  &items->dummyHeadNodes[i];
        if (dummy->next != NULL) {
            if (dummy->next->next != NULL) {
                TODO();
            }

            free(dummy->next);
        }   
    }

    free(map->items);
    map->compareFunc = NULL;
    map->hashFunc = NULL;
}

unsigned long long lnghHashInt (const void* const a) {
    return *(int*)a;
} 



int lnghCompareInt(const void* const a, const void* const b) {
    int a_val = *(int*) a;
    int b_val = *(int*) b;

    if (a_val < b_val) {
        return -1;
    } else if (a_val > b_val) {
        return 1;
    } 
    return 0;
}

int lnghCompareString(const void* const a, const void* const b) {
    const char* a_val = (char*)a;
    const char* b_val = (char*)b;

    return strcmp(a_val, b_val);
}

unsigned long long lnghHashString (const void* a) {
    size_t hash = 0;
    const char* a_val = (char*)a;
    for (size_t i = 0; i < strlen((char*)a); i++) {
        hash ^= a_val[i];
    }

    return hash;
}

void lnghmapInsert(LnghHashmap* map, void* const key_ptr, void* const value_ptr) {
    int key_hash = map->hashFunc(key_ptr) % LNGH_BUCKETS;
    Items* items = (Items*) map->items;
    Item* dummy =  &items->dummyHeadNodes[key_hash];
    if (dummy->next != NULL) {
        TODO();
    } else {
        dummy->next = calloc(sizeof(Item), 1);
        dummy->next->key_ptr = key_ptr;
        dummy->next->value_ptr = value_ptr;
        dummy->next->next = NULL;
    }
}
void lnghmapRemove(LnghHashmap* map, void* const key_ptr) {
    TODO();
}
void* const lnghmapGet(LnghHashmap* map, void* const key_ptr) {
    void* value_ptr = NULL;
    int key_hash = map->hashFunc(key_ptr) % LNGH_BUCKETS;
    Items* items = (Items*) map->items;
    Item dummy = items->dummyHeadNodes[key_hash];
    if (dummy.next == NULL || dummy.next->next != NULL) {
        TODO();
    } else {
        value_ptr = dummy.next->value_ptr;
    }

    return value_ptr;
}
