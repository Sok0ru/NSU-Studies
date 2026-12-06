#include <stdio.h>
#include <stdint.h>

#define SIZE (1 << 21)

int32_t table[SIZE];
char used[SIZE];
int32_t nums[1000000];

uint32_t hash_djb2(int32_t value)
{
    uint32_t hash = 5381;
    uint32_t num = (uint32_t)value;

    for (int i = 0; i < 4; ++i)
    {
        hash = hash * 33 + (num & 0xFF);
        num >>= 8;
    }
    return hash % SIZE;
}

int add_element(int32_t value)
{
    uint32_t pos = hash_djb2(value);

    while (used[pos])
    {
        if (table[pos] == value)
            return 0;

        pos = (pos + 1) % SIZE;
    }
    table[pos] = value;
    used[pos] = 1;
    return 1;
}

int main()
{
    freopen("input.txt", "rb", stdin);
    freopen("output.txt", "wb", stdout);

    int32_t count;
    int32_t result = 0;
    fread(&count, sizeof(int32_t), 1, stdin);
    fread(nums, sizeof(int32_t), count, stdin);

    for (int i = 0; i < count; ++i)
    {
        if (add_element(nums[i]))
        {
            nums[result] = nums[i];
            ++result;
        }
    }

    fwrite(&result, sizeof(int32_t), 1, stdout);
    fwrite(nums, sizeof(int32_t), result, stdout);
    return 0;
}