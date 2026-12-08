#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    int32_t key;
    struct Node *left;
    struct Node *right;
} Node;

struct AvlSet {
    Node *root;
};

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

static void free_tree(Node *node) {
    if (node == NULL)
        return;
    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

void avlset_clear(AvlSet *set) {
    if (set == NULL)
        return;
    free_tree(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (set == NULL)
        return;
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    Node **link = &set->root;

    while (*link != NULL) {
        if (key == (*link)->key)
            return;
        if (key < (*link)->key)
            link = &(*link)->left;
        else
            link = &(*link)->right;
    }

    Node *node = malloc(sizeof(Node));
    if (node == NULL)
        return;
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    *link = node;
}

void avlset_delete(AvlSet *set, int32_t key) {
    Node **link = &set->root;

    while (*link != NULL && (*link)->key != key) {
        if (key < (*link)->key)
            link = &(*link)->left;
        else
            link = &(*link)->right;
    }
    if (*link == NULL)
        return;

    Node *node = *link;

    if (node->left == NULL) {
        *link = node->right;
        free(node);
    } else if (node->right == NULL) {
        *link = node->left;
        free(node);
    } else {
        Node **min_link = &node->right;
        while ((*min_link)->left != NULL)
            min_link = &(*min_link)->left;

        Node *min_node = *min_link;
        node->key = min_node->key;
        *min_link = min_node->right;
        free(min_node);
    }
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    const Node *node = set->root;

    while (node != NULL) {
        if (key == node->key)
            return true;
        if (key < node->key)
            node = node->left;
        else
            node = node->right;
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    const Node *node = set->root;
    const Node *best = NULL;

    while (node != NULL) {
        if (node->key > key) {
            best = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    if (best == NULL)
        return false;
    *result = best->key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    const Node *node = set->root;
    const Node *best = NULL;

    while (node != NULL) {
        if (node->key < key) {
            best = node;
            node = node->right;
        } else {
            node = node->left;
        }
    }
    if (best == NULL)
        return false;
    *result = best->key;
    return true;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0;
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
}
