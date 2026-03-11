// encode.c - takes input from the infile and compresses it into the
// outfile.

#include "bits.h"
#include "code.h"
#include "io.h"
#include "trie.h"
#include "word.h"

#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define OPTIONS "vi:o:"
#define MAGIC   0xBAADBAAC

// Prints the compressed file size, uncompressed file size, and space saving.
void print_statistics(void) {
    uint64_t compressed = bytes(total_bits);
    uint64_t uncompressed = total_syms;
    double space_saving = 100 * (1 - ((double) compressed / uncompressed));

    printf("Compressed file size: %lu bytes\n", compressed);
    printf("Uncompressed file size: %lu bytes\n", uncompressed);
    printf("Space saving: %f%%\n", space_saving);
}

// Performs compression of the infile to the outfile.
void compress(int infile, int outfile) {
    TrieNode *root = trie_create();
    TrieNode *curr_node = root;
    TrieNode *prev_node = NULL;
    uint8_t curr_sym = 0;
    uint8_t prev_sym = 0;
    uint16_t next_code = START_CODE;

    while (read_sym(infile, &curr_sym) == true) {
        TrieNode *next_node = trie_step(curr_node, curr_sym);

        if (next_node != NULL) {
            prev_node = curr_node;
            curr_node = next_node;
        } else {
            write_pair(outfile, curr_node->code, curr_sym, bit_length(next_code));
            curr_node->children[curr_sym] = trie_node_create(next_code);
            curr_node = root;
            next_code = next_code + 1;
        }

        if (next_code == MAX_CODE) {
            trie_reset(root);
            curr_node = root;
            next_code = START_CODE;
        }

        prev_sym = curr_sym;
    }

    if (curr_node != root) {
        write_pair(outfile, prev_node->code, prev_sym, bit_length(next_code));
        next_code = (next_code + 1) % MAX_CODE;
    }

    write_pair(outfile, STOP_CODE, 0, bit_length(next_code));
    flush_pairs(outfile);
    return;
}

int main(int argc, char **argv) {
    int infile = 0; // stdin
    int outfile = 1; // stdout
    int c = 0;
    bool verbose = false;

    // Parse command-line options
    while ((c = getopt(argc, argv, OPTIONS)) != -1) {
        switch (c) {
        case 'v': verbose = true; break;
        case 'i':
            infile = open(optarg, O_RDONLY, 0600);
            if (infile == -1) {
                fprintf(stderr, "Failed to open infile.\n");
                return 1;
            }
            break;
        case 'o':
            outfile = open(optarg, O_WRONLY | O_CREAT | O_TRUNC, 0600);
            if (outfile == -1) {
                fprintf(stderr, "Failed to open outfile.\n");
                return 1;
            }
            break;
        }
    }

    struct stat protectstat;
    FileHeader header = { 0, 0 };
    header.magic = MAGIC;
    header.protection = fstat(outfile, &protectstat);

    write_header(outfile, &header);

    compress(infile, outfile);

    if (verbose) { // print the statistics if verbose is enabled
        print_statistics();
    }

    // close the files
    close(infile);
    close(outfile);

    return 0;
}
