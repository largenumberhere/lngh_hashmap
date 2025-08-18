#include <hashmap.h>
#include <stdio.h>
int stupidHash(const void* a) {
    return 1;
}

int main() {
    LnghHashmap map;
    lnghmapInit(&map, lnghCompareString, stupidHash);
    lnghmapSetKeyFormatter(&map, lnghFormatString);
    lnghmapSetValueFormatter(&map, lnghFormatString);
    // int one = 1;
    // int two = 2;
    // int three = 3;
    // int four = 4;
    // lnghmap_insert(&map, &one, &two);
    // lnghmap_insert(&map, &two, &three);
    
    // int oneValue = *(int*) lnghmap_get(&map, &one);
    // printf("%i -> %i\n", one, oneValue);

    // int twoValue = *(int*) lnghmap_get(&map, &two);
    // printf("%i -> %i\n", two, twoValue);

    const char* a = "aaa";
    const char* b = "ccc";
    const char* c = "ddd";
    lnghmapInsert(&map, a, b);
    lnghmapInsert(&map, b, c);
    lnghmapInsert(&map, b, a);

        // hashmapFormat(&map, stdout);
    hashmapPrint(&map);
    LnghHashmapIter iter = lnghmapIter(&map);
    while (lnghmapIterHasNext(&iter)) {
        void* key;
        void* value;
        lnghmapIterNext(&iter, &key, &value);

        printf("%p -> %p\n");
    }


    // const char* a_value = (const char*) lnghmapGet(&map, a);
    // printf("%s -> %s\n", a, a_value);

    // const char* b_value = (const char*) lnghmapGet(&map, b);
    // printf("%s -> %s\n", b, b_value);

    lnghmapRemove(&map, a);
    lnghmapRemove(&map, b);

    hashmapFormat(&map, stdout);

    lnghmapDeinit(&map);
    return 0;
}