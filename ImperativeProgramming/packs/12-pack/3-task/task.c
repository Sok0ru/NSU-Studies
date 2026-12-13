#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int key;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

int max(int a, int b)
{
    return a > b ? a : b;
}

int height(Node *node)
{
    if (node == NULL)
        return 0;

    return node->height;
}

void update_height(Node *node)
{
    node->height = max(height(node->left), height(node->right)) + 1;
}

int balance_factor(Node *node)
{
    return height(node->right) - height(node->left);
}

Node *create_node(int key)
{
    Node *node = malloc(sizeof(Node));

    node->key = key;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;

    return node;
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

Node *rotate_left(Node *node)
{
    Node *right = node->right;

    node->right = right->left;
    right->left = node;

    update_height(node);
    update_height(right);

    return right;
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

Node *search(Node *node, int key)
{
    while (node != NULL)
    {
        if (key == node->key)
            return node;

        if (key < node->key)
            node = node->left;
        else
            node = node->right;
    }

    return NULL;
}

Node *insert(Node *node, int key)
{
    if (node == NULL)
        return create_node(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;

    return balance(node);
}

Node *find_min(Node *node)
{
    while (node->left != NULL)
        node = node->left;

    return node;
}

Node *erase(Node *node, int key)
{
    if (node == NULL)
        return NULL;

    if (key < node->key)
        node->left = erase(node->left, key);

    else if (key > node->key)
        node->right = erase(node->right, key);

    else
    {
        if (node->left == NULL)
        {
            Node *right = node->right;
            free(node);
            return right;
        }

        if (node->right == NULL)
        {
            Node *left = node->left;
            free(node);
            return left;
        }

        Node *min = find_min(node->right);

        node->key = min->key;
        node->right = erase(node->right, min->key);
    }

    return balance(node);
}

Node *lower_bound(Node *node, int key)
{
    Node *result = NULL;

    while (node != NULL)
    {
        if (node->key >= key)
        {
            result = node;
            node = node->left;
        }
        else
            node = node->right;
    }

    return result;
}

void free_tree(Node *node)
{
    if (node == NULL)
        return;

    free_tree(node->left);
    free_tree(node->right);

    free(node);
}

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    Node *root = NULL;

    int count, value;
    char command[10];

    scanf("%d", &count);

    for (int i = 0; i < count; ++i)
    {
        scanf("%9s %d", command, &value);

        if (command[0] == 'a')
        {
            if (search(root, value) != NULL)
                printf("dupe\n");

            else
            {
                root = insert(root, value);
                printf("added\n");
            }
        }
        else if (command[0] == 'r')
        {
            if (search(root, value) == NULL)
                printf("miss\n");

            else
            {
                root = erase(root, value);
                printf("removed\n");
            }
        }
        else if (command[0] == 'l')
        {
            Node *result = lower_bound(root, value);

            if (result == NULL)
                printf("###\n");
            else
                printf("%d\n", result->key);
        }
    }

    free_tree(root);

    return 0;
}