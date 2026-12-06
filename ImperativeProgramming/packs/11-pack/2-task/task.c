#include <stdio.h>
#include <stdlib.h>

typedef void (*callback)(void *ctx, int *value);

typedef struct Node
{
    int value;
    struct Node *next;
} Node;

void arrayForeach(void *ctx, callback func, int *arr, int n)
{
    for (int i = 0; i < n; ++i)
        func(ctx, &arr[i]);
}

void listForeach(void *ctx, callback func, Node *first)
{
    Node *curr = first;

    while (curr != NULL)
    {
        func(ctx, &curr->value);
        curr = curr->next;
    }
}

void sum_callback(void *ctx, int *value)
{
    int *sum = (int *)ctx;

    if (*value % 2 == 0)
        *sum += *value;
}

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int count;
    int arr[100];

    Node *first = NULL;
    Node *last = NULL;

    scanf("%d", &count);

    for (int i = 0; i < count; ++i)
    {
        scanf("%d", &arr[i]);

        Node *node = malloc(sizeof(Node));
        node->value = arr[i];
        node->next = NULL;

        if (first == NULL)
            first = node;
        else
            last->next = node;
        last = node;
    }

    int array_sum = 0;
    int list_sum = 0;

    arrayForeach(&array_sum, sum_callback, arr, count);
    listForeach(&list_sum, sum_callback, first);

    printf("%d %d\n", array_sum, list_sum);

    while (first != NULL)
    {
        Node *next = first->next;
        free(first);
        first = next;
    }

    return 0;
}