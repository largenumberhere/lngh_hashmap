#include <hashmap.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
unsigned long long stupidHash(const void* const a) {
    return 1;
}


int* intdup(int value) {
    int* out = calloc(sizeof(int), 1);
    memcpy(out, &value, sizeof(int));
    return out;
}

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int* outArr = calloc(100, sizeof(int));
    int outArrPos = 0;

    LnghHashmap map;
    lnghmapInit(&map, lnghCompareInt, lnghHashInt);
    lnghmapSetKeyFormatter(&map, lnghFormatInt);
    lnghmapSetValueFormatter(&map, lnghFormatInt);
    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];
        int* key = intdup(num);
        int* value = intdup(i);

        if (lnghmapContains(&map, key)) {
            void* old_key;
            void* old_ptr;
            lnghmapGetPair(&map, key, &old_key, &old_ptr);
            lnghmapRemove(&map, old_key);
            free(old_key);
            free(old_ptr);
        }

        lnghmapInsert(&map, key, value);
    }

    int* ret = calloc(sizeof(int), 2);
    bool found = false;
    for (int i = 0; i < numsSize; i++) {
        int compliment = target - nums[i];
        int* item = lnghmapGet(&map, &compliment);
        if (item != NULL && *item != i) {
            ret[1] = *item;
            ret[0] = i;
            found = true;
            break;
        }

    }

    LnghHashmapIter iter;
    lnghmapIter(&map, &iter);
    while (lnghmapIterHasNext(&iter)) {
        int *key;
        int* value;
        lnghmapIterNext(&iter, &key, &value);
        free(key);
        free(value);
    }

    lnghmapDeinit(&map);

    if (found) {
        *returnSize = 2;
    } else {
        *returnSize = 0;
    }


    return ret;
}

void twosum_test(void) {
    // https://leetcode.com/problems/two-sum/description/

    {
        /**
         *  Input: nums = [2,7,11,15], target = 9
            Output: [0,1]
            Explanation: Because nums[0] + nums[1] == 9, we return [0, 1].
        */
        int nums[4] = {2, 7, 11, 15};
        int size;
        int* ret = twoSum(nums, sizeof(nums) / sizeof(nums[0]), 9, &size);

        int expected[2] = {0, 1};
        printf("int[%i] vs int[%i]\n", sizeof(expected)/ sizeof(expected[0]), size);
        printf("expected | output\n");
        for (int i = 0; i < sizeof(expected) / sizeof(expected[0]); i++) {
            printf("% 5i | %i\n", expected[i], ret[i]);
        }

        
        free(ret);
    }   

    {
        /*
            Example 2:
            Input: nums = [3,2,4], target = 6
            Output: [1,2]
        */
        int nums[3] = {3, 2, 4};
        int target = 6;
        int size;
        int* ret = twoSum(nums, sizeof(nums) / sizeof(nums[0]), target, &size);
        
        int expected[2] = {1, 2};
        printf("int[%i] vs int[%i]\n", sizeof(expected)/ sizeof(expected[0]), size);
        printf("expected | output\n");
        for (int i = 0; i < sizeof(expected) / sizeof(expected[0]); i++) {
            printf("% 5i | %i\n", expected[i], ret[i]);
        }
        
        free(ret);

    }


    {
        /*
            Example 3:

            Input: nums = [3,3], target = 6
            Output: [0,1]
        */

        int nums[2] = {3, 3};
        int target = 6;
        int size;
        int* ret = twoSum(nums, sizeof(nums)/ sizeof(nums[0]), target, &size);


        int expected[2] = {0, 1};
        printf("int[%i] vs int[%i]\n", sizeof(expected)/ sizeof(expected[0]), size);
        printf("expected | output\n");
        for (int i = 0; i < sizeof(expected) / sizeof(expected[0]); i++) {
            printf("% 5i | %i\n", expected[i], ret[i]);
        }
        
        free(ret);
    }

    // vector<int> twoSum(vector<int>& nums, int target) {
    //     std::vector<int> out;
    //     out.reserve(2);

    //     // map each value to its index
    //     std::unordered_map<int, int> map;
    //     for (int i = 0; i < nums.size(); i++) {
    //         int num = nums[i];
    //         map[num] = i;
    //     }

    //     for (int i = 0 ; i < nums.size(); i++) {
    //         int compliment = target - nums[i];
    //         auto item = map.find(compliment);
    //         if (item != map.end() && item->second != i) {
    //             out.push_back(item->second);
    //             out.push_back(i);
    //             return out;
    //         }
    //     }


    //     return out;
    // }
}

int main() {

    twosum_test();

    LnghHashmap map;
    lnghmapInit(&map, lnghCompareString, lnghHashString);
    lnghmapSetKeyFormatter(&map, lnghFormatPtr);
    lnghmapSetValueFormatter(&map, lnghFormatPtr);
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
    lnghHashmapPrint(&map);
    LnghHashmapIter iter;
    lnghmapIter(&map, &iter);
    while (lnghmapIterHasNext(&iter)) {
        void* key;
        void* value;
        lnghmapIterNext(&iter, &key, &value);

        printf("%p -> %p\n", key, value);
    }


    // const char* a_value = (const char*) lnghmapGet(&map, a);
    // printf("%s -> %s\n", a, a_value);

    // const char* b_value = (const char*) lnghmapGet(&map, b);
    // printf("%s -> %s\n", b, b_value);

    lnghmapRemove(&map, (void* const) a);
    lnghmapRemove(&map, (void* const) b);

    lnghHashmapFormat(&map, stdout);

    lnghmapDeinit(&map);
    return 0;
}