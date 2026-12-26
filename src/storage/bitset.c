#include <storage/bitset.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

BitSet* create_bitset(size_t capacity){
    if(capacity > SIZE_MAX) return NULL;

    BitSet *data_set = malloc(sizeof *data_set);
    if(!data_set) return NULL;
    size_t chunks_needed = (capacity + (BITS_PER_CHUNK - 1)) / BITS_PER_CHUNK; // 64: (capacity + 63)/64

    data_set->capacity = capacity;
    data_set->busy_chunks = 0;
    data_set->chunks_count = chunks_needed;
    data_set->chunks = malloc(chunks_needed * sizeof(Chunk));

    if(data_set->chunks == NULL){
        fprintf(stderr, "Error: Memory allocation failed!");
        free(data_set);
        return (BitSet*){ 0 };
    }

    data_set->busy_bits = malloc(chunks_needed * sizeof(uint64_t));

    if(data_set->busy_bits == NULL){
        fprintf(stderr, "Error: Memory allocation failed!");
        free(data_set);
        return (BitSet*){ 0 };
    }

    for(size_t i = 0; i < chunks_needed; ++i){
        data_set->chunks[i].value = (uint64_t)0; // 64-bits data
        data_set->busy_bits[i] = 0;
    };

    return data_set;
}

void add_chunks(BitSet* set, size_t n){
    CHECK_SET(set);

    size_t old_index = set->chunks_count;
    Chunk *tmp_chunks = realloc(set->chunks, (old_index + n) * sizeof(Chunk));

    if(tmp_chunks == NULL){
        fprintf(stderr, "Error: Memory reallocation failed!");
        return;
    }

    set->chunks = tmp_chunks;
    set->capacity += n * BITS_PER_CHUNK; // Capacity

    for(size_t i = 0; i < n; ++i){
        set->chunks[old_index + i].value = (uint64_t)0; // 64-bits data
        set->busy_bits[old_index + i] = 0;
    };

    set->chunks_count += n;
    return;
}

void reset_bitset(BitSet* set){
    CHECK_SET(set);

    memset(set->chunks, 0, set->chunks_count * sizeof(Chunk));
    set->busy_chunks = 0;
};

void free_bitset(BitSet** set){
    CHECK_SET((*set));
    
    (*set)->capacity = 0;
    (*set)->chunks_count = 0;
    (*set)->busy_bits = 0;
    
    free((*set)->chunks);
    free((*set)->busy_bits);
    free((*set));

    (*set) = NULL;
}

void bitset_query(Col *dst, Col *a, Col *b, const queryOp _qOp){
    CHECK_SET(dst, a, b);

    const uint64_t min_bits = fmin(a->capacity, b->capacity);
    if(dst->capacity < min_bits) return;

    size_t chunks = (min_bits + (BITS_PER_CHUNK - 1)) / BITS_PER_CHUNK;
    dst->chunks_count += chunks;
    printf("Chunks: %zu", chunks);

    #define PROCESS_CHUNKS(OP)                                                   \
        for(size_t _i = 0; _i < chunks; ++_i){                                    \
            dst->chunks[_i].value = (OP);                                          \
            dst->busy_bits[_i] = fmin(a->busy_bits[_i], b->busy_bits[_i]);          \
            dst->busy_chunks += (dst->busy_bits[_i] == BITS_PER_CHUNK ? 1 : 0);      \
        }                                                                             \
    
    switch(_qOp){
        case AND_OP:
            PROCESS_CHUNKS(a->chunks[_i].value & b->chunks[_i].value);
            break;
        case NAND_OP:
            PROCESS_CHUNKS(~(a->chunks[_i].value & b->chunks[_i].value));
            break;
        case OR_OP:
            PROCESS_CHUNKS(a->chunks[_i].value | b->chunks[_i].value);
            break;
        case XOR_OP:
            PROCESS_CHUNKS((a->chunks[_i].value ^ b->chunks[_i].value));
            break;
    };
}

void pack_bits(BitSet* set, uint64_t bits_data, size_t bits_count){
    CHECK_SET(set);
    
    size_t busy_chunks_count = set->busy_chunks;
    if(busy_chunks_count == set->chunks_count){
        size_t chunks_needed = (bits_count + (BITS_PER_CHUNK - 1)) / BITS_PER_CHUNK;
        add_chunks(set, chunks_needed);
    }

    Chunk *first_free_chunk = &set->chunks[busy_chunks_count];

    size_t available_size = BITS_PER_CHUNK - set->busy_bits[busy_chunks_count];
    if(bits_count <= available_size){
        size_t shift = set->busy_bits[busy_chunks_count];
        first_free_chunk->value |= bits_data << shift;
        set->busy_bits[busy_chunks_count] += bits_count; // From LSB to MSB

        set->busy_chunks += (set->busy_bits[busy_chunks_count] == BITS_PER_CHUNK);
        return;
    };

    // (uint64_t)1 = 1ULL
    uint64_t mask = ((uint64_t)1 << available_size) - 1; // 1ULL = 0000....0001 << available_size = 0000....1000
    size_t shift = set->busy_bits[busy_chunks_count];

    first_free_chunk->value |= (bits_data & mask) << shift; // LSB-only
    set->busy_bits[busy_chunks_count] += available_size;
    set->busy_chunks += 1;

    size_t remaining_bits = bits_count - available_size;
    size_t chunks_needed = (remaining_bits + (BITS_PER_CHUNK - 1)) / BITS_PER_CHUNK;
    
    add_chunks(set, chunks_needed);
    pack_bits(set, bits_data >> available_size, remaining_bits);

    return;
};