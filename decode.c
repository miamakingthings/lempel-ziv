// decode.c - takes input from the infile and decompresses it into the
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
void print_statistics() {
    uint64_t compressed = bytes(total_bits);
    uint64_t uncompressed = total_syms;
    double space_saving = 100 * (1 - ((double) compressed / uncompressed));

    printf("Compressed file size: %lu bytes\n", compressed);
    printf("Uncompressed file size: %lu bytes\n", uncompressed);
    printf("Space saving: %f%%\n", space_saving);
}

// Performs decompression of the infile to the outfile.
void decompress(int infile, int outfile) {
    WordTable *table = wt_create();
    uint8_t curr_sym = 0;
    uint16_t curr_code = 0;
    uint16_t next_code = START_CODE;

    while (read_pair(infile, &curr_code, &curr_sym, bit_length(next_code))) {
        table[next_code] = word_append_sym(table[curr_code], curr_sym);
        write_word(outfile, table[next_code]);
        next_code = next_code + 1;

        if (next_code == MAX_CODE) {
            wt_reset(table);
            next_code = START_CODE;
        }
    }

    flush_words(outfile);
    return;
}

int main(int argc, char **argv) {
    int infile = 0;
    int outfile = 1;
    int c = 0;
    bool verbose = false;
    struct stat protectstat;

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

    FileHeader header = { 0, 0 };
    header.magic = MAGIC;
    header.protection = fstat(outfile, &protectstat);

    read_header(infile, &header);

    decompress(infile, outfile);

    if (verbose) { // print the statistics if verbose is enabled
        print_statistics();
    }

    // close the files
    close(infile);
    close(outfile);

    return 0;
}
