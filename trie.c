// trie.c - implements the TrieNode ADT.

#include "trie.h"

#include "code.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// allocates memory for a TrieNode
TrieNode *trie_node_create(uint16_t code) {
    TrieNode *n = (TrieNode *) malloc(sizeof(TrieNode));
    if (n) {
        n->code = code;
        for (int i = 0; i < ALPHABET; i++) {
            n->children[i] = NULL;
        }
        return n;
    }
    free(n);
    return (void *) 0;
}

// frees memory allocated by trie_node_create()
void trie_node_delete(TrieNode *n) {
    free(n);
    return;
}

// creates the root of a trie
TrieNode *trie_create(void) {
    TrieNode *root = trie_node_create(EMPTY_CODE);
    if (root) {
        return root;
    }
    return NULL;
}

// resets the trie to the root
void trie_reset(TrieNode *root) {
    for (int i = 0; i < ALPHABET; i++) {
        if (root->children[i]) {
            trie_delete(root->children[i]);
            root->children[i] = NULL;
        }
    }
    return;
}

// deletes the sub-trie starting from n, if it exists
void trie_delete(TrieNode *n) {
    if (n) {
        for (int i = 0; i < ALPHABET; i++) {
            if (n->children[i]) {
                trie_delete(n->children[i]);
                n->children[i] = NULL;
            }
        }
    }
    trie_node_delete(n);
    n = NULL;
    return;
}

// returns a pointer to the child representing sym, if it exists
TrieNode *trie_step(TrieNode *n, uint8_t sym) {
    if (n->children[sym]) {
        return n->children[sym];
    }
    return NULL;
}
