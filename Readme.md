# LNGH Hashmap
Written for C in C.

The memory model of this hashmap is straightforward, you pass in pointers to keys and 
values that you manage. *You* are responsible for allocating freeing, and removing any type as needed.

This decision was not chosen lightly, it allows for a simple and predictable API that is also very flexible. 
You may pass in a pointer to any type along with your own hashing, comparison and formatting functions. 
For your convienience, prebuilt callbacks are provided for string, integer and pointer handling.

However, there are plenty of implications of this design choice, the typical memory class of bugs are very relevant here.
One example is that any malloc'd key/value must be fetched, removed, and freed before replacing the value.
Another example, is that any stack-allocated items that are passed in without care may become stale pointers.
These are things to be aware of.

## Basic usage
```c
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

Check [the test file](main.c) for further demonstation and [the header file](hashmap.h) for documentation. 

## Use it
This is a two file project, just add hashmap.c and hashmap.h to your source files and build process.