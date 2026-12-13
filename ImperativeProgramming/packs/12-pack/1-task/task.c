#include <stdio.h>
#include <stdint.h>

typedef struct Node
{
    int32_t key;
    int count;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

Node nodes[500000];
int nodesCount = 0;
int32_t arr[500000];

int height(Node *node)
{
    if (node == NULL)
        return 0;

    return node->height;
}

void update_height(Node *node)
{
    int left = height(node->left);
    int right = height(node->right);

    node->height = (left > right ? left : right) + 1;
}

int balance_factor(Node *node)
{
    return height(node->right) - height(node->left);
}

Node *create_node(int32_t key)
{
    Node *node = &nodes[nodesCount++];

    node->key = key;
    node->count = 1;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;

    return node;
}

Node *rotate_left(Node *node)
{
    Node *right = node->right;

    node->right = right->left;
    right->left = node;

    update_height(node);
    update_height(right);

    return right;
}

Node *rotate_right(Node *node)
{
    Node *left = node->left;

    node->left = left->right;
    left->right = node;

    update_height(node);
    update_height(left);

    return left;
}

Node *balance(Node *node)
{
    update_height(node);

    if (balance_factor(node) == 2)
    {
        if (balance_factor(node->right) < 0)
            node->right = rotate_right(node->right);

        return rotate_left(node);
    }

    if (balance_factor(node) == -2)
    {
        if (balance_factor(node->left) > 0)
            node->left = rotate_left(node->left);

        return rotate_right(node);
    }

    return node;
}

Node *insert(Node *node, int32_t key)
{
    if (node == NULL)
        return create_node(key);

    if (key < node->key)
    {
        node->left = insert(node->left, key);
    }
    else if (key > node->key)
    {
        node->right = insert(node->right, key);
    }
    else
    {
        ++node->count;
        return node;
    }

    return balance(node);
}

void symmetric_bypass(Node *node, int32_t *arr, int *pos)
{
    if (node == NULL)
        return;

    symmetric_bypass(node->left, arr, pos);

    for (int i = 0; i < node->count; ++i)
    {
        arr[*pos] = node->key;
        ++(*pos);
    }

    symmetric_bypass(node->right, arr, pos);
}

int main()
{
    freopen("input.txt", "rb", stdin);
    freopen("output.txt", "wb", stdout);

    int32_t elements;

    if (fread(&elements, sizeof(int32_t), 1, stdin) != 1)
        return 0;

    fread(arr, sizeof(int32_t), elements, stdin);

    Node *root = NULL;

    for (int i = 0; i < elements; ++i)
        root = insert(root, arr[i]);

    int pos = 0;

    symmetric_bypass(root, arr, &pos);

    fwrite(arr, sizeof(int32_t), elements, stdout);

    return 0;
}