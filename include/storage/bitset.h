#pragma once

#include <stdint.h>
#include <stddef.h>

#define BITS_PER_CHUNK 64

#ifndef CHECK_CHUNK
#define CHECK_CHUNK(...) \
    do { \
        Chunk *arr[] = { __VA_ARGS__ }; \
        size_t len = sizeof(arr) / sizeof(arr[0]); \
        for(size_t i = 0; i < len; ++i){ \
            if(arr[i] == NULL || arr[i]->value == NULL) { \
                return; \
            }; \
        } \
    } while (0)
#endif

#ifndef CHECK_SET
#define CHECK_SET(...) \
    do { \
        BitSet *_arr[] = { __VA_ARGS__ }; \
        size_t _len = sizeof(_arr) / sizeof(_arr[0]); \
        for(size_t _i = 0; _i < _len; ++_i){ \
            if(_arr[_i] == NULL || _arr[_i]->chunks == NULL) { \
                return; \
            }; \
        } \
    } while (0)
#endif

typedef struct {
    uint64_t value;
} Chunk;

typedef struct {
    Chunk *chunks;
    uint64_t* busy_bits;

    size_t chunks_count;
    size_t busy_chunks;
    size_t capacity;
} BitSet;

typedef struct {
    const BitSet *set;
    size_t chunk_index;
    unsigned bit_offset;
} BitReader;

typedef enum {
    AND_OP = 0,
    NAND_OP,
    OR_OP,
    XOR_OP,
} queryOp;

typedef BitSet Col;

void add_chunks(BitSet *set, size_t n);
void pack_bits(BitSet *set, uint64_t bits_data, size_t bits_count);

void bitset_query(BitSet *dst, BitSet *a, BitSet *b, const queryOp _qOp);

BitSet* create_bitset(size_t capacity);
void destroy_bitset(BitSet *set);
void reset_bitset(BitSet *set);
void free_bitset(BitSet **set);
