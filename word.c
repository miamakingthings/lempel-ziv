// word.c - Implements the word/wordtable ADT.

#include "word.h"

#include "code.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// creates a word of the specified length with the given symbols
Word *word_create(uint8_t *syms, uint32_t len) {
    Word *w = (Word *) malloc(sizeof(Word));
    if (w) {
        w->len = len;
        w->syms = (uint8_t *) calloc(len, sizeof(uint8_t));
        if (w->syms) {
            for (uint32_t i = 0; i < len; i++) {
                w->syms[i] = syms[i];
            }
            return w;
        }
    }
    free(w);
    return NULL;
}

// appends a symbol to the given word
Word *word_append_sym(Word *w, uint8_t sym) {
    uint32_t len = w->len;
    uint8_t *new_syms = (uint8_t *) calloc(w->len + 1, sizeof(uint8_t));
    if (new_syms) {
        for (uint32_t i = 0; i < w->len; i++) {
            new_syms[i] = w->syms[i];
        }

        Word *new_w = word_create(new_syms, w->len + 1);
        if (new_w) {
            new_w->syms[len] = sym;
            return new_w;
        }
    }
    free(new_syms);
    return NULL;
}

// frees memory allocated by word_create()
void word_delete(Word *w) {
    free(w->syms);
    free(w);
    return;
}

// creates a WordTable
WordTable *wt_create(void) {
    WordTable *wt = (Word **) calloc(MAX_CODE, sizeof(Word));
    if (wt) {
        wt[EMPTY_CODE] = word_create(NULL, 0);
        return wt;
    }
    return NULL;
}

// resets the WordTable to just the empty code
void wt_reset(WordTable *wt) {
    for (int i = 1; i < MAX_CODE; i++) {
        if (wt[i]) {
            word_delete(wt[i]);
            wt[i] = NULL;
        }
    }
    return;
}

// deletes the WordTable
void wt_delete(WordTable *wt) {
    if (wt) {
        for (int i = 0; i < MAX_CODE; i++) {
            word_delete(wt[i]);
            wt[i] = NULL;
        }
    }
    return;
}
