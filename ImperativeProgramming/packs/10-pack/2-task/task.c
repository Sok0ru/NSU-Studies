#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY 1000000

typedef struct dynamic_arr
{
    char (*values)[8];
    int size;
    int capacity;
} dynamic_arr;

void add_element(dynamic_arr *arr, char *value)
{
    if (arr->size == arr->capacity)
    {
        arr->capacity = arr->capacity == 0 ? 2 : arr->capacity * 2;
        arr->values = realloc(arr->values, arr->capacity * sizeof(arr->values[0]));
    }

    strcpy(arr->values[arr->size], value);
    ++arr->size;
}

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int count;
    scanf("%d", &count);

    dynamic_arr *arrays = calloc(MAX_KEY + 1, sizeof(dynamic_arr));

    for (int i = 0; i < count; ++i)
    {
        int key;
        char value[8];

        scanf("%d %7s", &key, value);

        add_element(&arrays[key], value);
    }

    for (int i = 0; i <= MAX_KEY; ++i)
    {
        for (int j = 0; j < arrays[i].size; ++j)
            printf("%d %s\n", i, arrays[i].values[j]);

        free(arrays[i].values);
    }

    free(arrays);

    return 0;
}