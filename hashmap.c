#include <hashmap.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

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
    memset(map_out, 0, sizeof(*map_out));
    map_out->compareFunc = comparer;
    map_out->hashFunc = hasher;
    map_out->items = (void*) (Items*) calloc(sizeof(Items), 1);
    map_out->keyFormatFunc = NULL;
    map_out->valueFormatFunc = NULL;
    map_out->keyFormatFunc = lnghFormatPtr;
    map_out->valueFormatFunc = lnghFormatPtr;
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

void lnghHashmapPrint(LnghHashmap* map) {
    lnghHashmapFormat(map, stdout);
}

void lnghHashmapFormat(LnghHashmap* map, FILE* outputStream) {
    fprintf(outputStream, "LnghHashmap {\n");
    for (size_t i = 0; i < LNGH_BUCKETS; i++) {
        Items* items = (Items*) map->items;
        Item* dummy = &items->dummyHeadNodes[i];
        Item* node = dummy->next;
        
        if (node != NULL) {
            // fprintf(outputStream, "(bucket %" PRIi64 ")\n", i);
            while (node!= NULL) {            
                fprintf(outputStream, "    ");
                map->keyFormatFunc(node->key_ptr, outputStream);
                fprintf(outputStream, " -> ");
                map->valueFormatFunc(node->value_ptr, outputStream);
                fprintf(outputStream, "\n");
                    
                node = node->next;
            }
            // fprintf(outputStream, "]\n");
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

void lnghFormatInt(const void* const a, const FILE* const streamOut) {
    int a_value = *(int*) a;
    fprintf((FILE*)streamOut, "%i", a_value);
}


void lnghFormatString(const void* const a, const FILE* const streamOut){
    const char* a_value = (const char*) a;
    fprintf((FILE*)streamOut, "\"%s\"", a_value);
}

int lnghCompareString(const void* const a, const void* const b) {
    const char* a_val = (char*)a;
    const char* b_val = (char*)b;

    return strcmp(a_val, b_val);
}

unsigned long long lnghHashString(const void* a) {
    size_t hash = 0;
    const char* a_val = (char*)a;
    for (size_t i = 0; i < strlen((char*)a); i++) {
        hash ^= a_val[i];
    }

    return hash;
}

void lnghmapInsert(LnghHashmap* map, const void* const key_ptr, const void* const value_ptr) {
    int key_hash = map->hashFunc(key_ptr) % LNGH_BUCKETS;
    Items* items = (Items*) map->items;
    Item* node = &items->dummyHeadNodes[key_hash];
    
    while (node->next != NULL)
    {
        if (map->compareFunc(node->next->key_ptr, key_ptr) == 0) {
            break;  // overwrite a node
        }
        node = node->next;
    }

    if (node->next == NULL) {
        node->next = calloc(sizeof(Item), 1);
        node->next->next = NULL;
    }

    node->next->key_ptr = (void* const) key_ptr;
    node->next->value_ptr = (void* const) value_ptr;

}

void* lnghmapRemove(LnghHashmap* map, void* const key_ptr) {
    int key_hash = map->hashFunc(key_ptr) % LNGH_BUCKETS;
    Items* items = (Items*) map->items;
    Item* dummy = &items->dummyHeadNodes[key_hash];
    if (dummy->next == NULL) {
        return NULL; // no node to remove
    } else if (dummy->next->next != NULL) { // at least 2 candidates
        Item* node = dummy;
        while (node->next != NULL)
        {
            if (map->compareFunc(node->next->key_ptr, key_ptr) == 0) {
                break;
            }
            node = node->next;
        }
        if (node->next == NULL) {
            // no match found
            return NULL;
        }

        Item* other = node->next;
        void* value_ptr = other->value_ptr;
        node->next = node->next->next;
        free(other);
    } else {
        if(map->compareFunc(dummy->next->key_ptr, key_ptr) == 0) { 
            Item* it = dummy->next;
            void* value_ptr = it->value_ptr;
            free(it);
            dummy->next = NULL;
            return value_ptr;
        }
    }

    return NULL;
}

void lnghmapGetPair(LnghHashmap* map, void* const key_ptr, void** key_out, void** value_out) {
    // void* value_ptr = NULL;

    int key_hash = map->hashFunc(key_ptr) % LNGH_BUCKETS;
    Items* items = (Items*) map->items;
    Item dummy = items->dummyHeadNodes[key_hash];

    Item* node = &dummy;
    while (node->next != NULL) {
        node = node->next;
        if (map->compareFunc(node->key_ptr, key_ptr) == 0) {
            (*value_out) = node->value_ptr;
            (*key_out) = node->key_ptr;
            return;
        }
    }

    (*key_out) = NULL;
    (*value_out) = NULL;    
}

void* lnghmapGet(LnghHashmap* map, void* const key_ptr) {
    void* _;
    void* value;
    lnghmapGetPair(map, key_ptr, &_, &value);

    return value;
}

bool lnghmapContains(LnghHashmap* map, void* const key_ptr) {
    void* value_ptr = lnghmapGet(map, key_ptr);
    
    return value_ptr != NULL;
}

void lnghFormatPtr(const void* const a, const FILE* const streamOut) {
    fprintf((FILE*)streamOut, "%p", a);
}

void lnghmapIter(LnghHashmap* map, LnghHashmapIter* iter_out) {
    memset(iter_out, 0, sizeof(*iter_out));
    iter_out->bucket_pos = 0;
    iter_out->map = map;
    iter_out->node = NULL;

    Items* items = (Items*) map->items;
    
    // find first candidate if any
    for (size_t i = 0; i < LNGH_BUCKETS; i++) {
        Items* items = (Items*) iter_out->map->items;
        Item* dummy = &items->dummyHeadNodes[i];

        if (dummy->next != NULL) {
            iter_out->bucket_pos = i;
            iter_out->node = dummy->next;
            break;
        }
    }
}

bool lnghmapIterHasNext(LnghHashmapIter* iter) {
    return iter->node != NULL;
}

void lnghmapIterNext(LnghHashmapIter* iter, void** key_ptr_out, void** value_ptr_out) {
    Item* current = ((Item*)iter->node);

    Item* node = (Item*)iter->node;
    if (node == NULL) {
        *key_ptr_out = NULL;
        *value_ptr_out = NULL;
        return;
    }

    iter->node = ((Item*)iter->node)->next;
    if (iter->node == NULL) {
        iter->bucket_pos ++;
        bool found = false;
        for (size_t i = iter->bucket_pos; i < LNGH_BUCKETS; i++) {
            Items* items = (Items*) iter->map->items;
            Item* dummy = &items->dummyHeadNodes[i];

            if (dummy->next != NULL) {
                iter->bucket_pos = i;
                iter->node = dummy->next;
                found = true;
                break;
            }
        }

        if (!found) {
            iter->node = NULL;
        }
    }
    

    *key_ptr_out = current->key_ptr;
    *value_ptr_out = current->value_ptr;
}