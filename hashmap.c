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
    map_out->keyFormatFunc = NULL;
    map_out->valueFormatFunc = NULL;
}

void lnghmapSetKeyFormatter(LnghHashmap* map, LnghFormatItemFunc keyFormatter) {
    map->keyFormatFunc = keyFormatter;
}

void lnghmapSetValueFormatter(LnghHashmap* map, LnghFormatItemFunc valueFormatter) {
    map->valueFormatFunc = valueFormatter;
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

    memset(map, 0, sizeof(LnghHashmap));
}

void hashmapPrint(LnghHashmap* map) {
    hashmapFormat(map, stdout);
}

void hashmapFormat(LnghHashmap* map, FILE* outputStream) {
    fprintf(outputStream, "LnghHashmap {\n");
    for (size_t i = 0; i < LNGH_BUCKETS; i++) {
        Items* items = (Items*) map->items;
        Item* dummy = &items->dummyHeadNodes[i];
        Item* node = dummy->next;
        
        while (node!= NULL) {
            // if (map->keyFormatFunc != NULL) {
            
            fprintf(outputStream, "    ");
            if (map->keyFormatFunc != NULL) {
                map->keyFormatFunc(node->key_ptr, outputStream);
            } else {
                fprintf(outputStream, "%p", node->key_ptr);
            } 

            fprintf(outputStream, " -> ");
            if (map->valueFormatFunc != NULL) {
                map->valueFormatFunc(node->value_ptr, outputStream);
            }  else {
                fprintf(outputStream, "%p", node->value_ptr);
            } 
            fprintf(outputStream, "\n");
                
            node = node->next;
        }
    }
    fprintf(outputStream, "}\n");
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

void lnghFormatInt(const void* a, FILE* streamOut) {
    int a_value = *(int*) a;
    fprintf(streamOut, "%i", a_value);
}


void lnghFormatString(const void* a, FILE* streamOut) {
    const char* a_value = (const char*) a;
    fprintf(streamOut, "\"%s\"", a_value);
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

void* lnghmapRemove(LnghHashmap* map, void* const key_ptr) {
    int key_hash = map->hashFunc(key_ptr) % LNGH_BUCKETS;
    Items* items = (Items*) map->items;
    Item* dummy = &items->dummyHeadNodes[key_hash];
    if (dummy->next == NULL) {
        TODO(); // no node to remove
    } else if (dummy->next->next != NULL) {
        TODO(); // there is more than one possible candidate
    } else {
        Item* it = dummy->next;
        void* value_ptr = it->value_ptr;
        free(it);
        dummy->next = NULL;
        return value_ptr;
    }

    return NULL;
}

void* lnghmapGet(LnghHashmap* map, void* const key_ptr) {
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
