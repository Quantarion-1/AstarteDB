#include "storage/bitset.h"
#include <stdlib.h>
#include <stdio.h>

int main(void) {
    BitSet *active_people = create_bitset(80);
    BitSet *premium_people = create_bitset(80);
    BitSet *premium_and_active_people = create_bitset(150);

    for (int i = 0; i < 7; ++i) {
        pack_bits(active_people, 0x38F, 10);
    }
    pack_bits(active_people, 0b11010011, 8);

    for(int i = 0; i < 7; ++i){
        pack_bits(premium_people, 0x38F, 10);
    }
    pack_bits(premium_people, 0b11010011, 6);

    printf("Busy Chunks (Active): %zu\n", active_people->busy_chunks);
    printf("Busy Chunks (Premium): %zu\n", premium_people->busy_chunks);

    size_t active_chunks = active_people->busy_chunks + (active_people->busy_chunks < active_people->chunks_count && active_people->busy_bits[active_people->busy_chunks] > 0 ? 1 : 0);
    size_t active_premium_chunks = premium_people->busy_chunks + (premium_people->busy_chunks < premium_people->chunks_count && premium_people->busy_bits[premium_people->busy_chunks] > 0 ? 1 : 0);

    for (size_t i = 0; i < active_premium_chunks; ++i){
        printf("Chunk (%zu) [used: %lu/64]: 0x%llX\n", 
                i,
                premium_people->busy_bits[i],
                (unsigned long long)premium_people->chunks[i].value);
    };
    
    for (size_t i = 0; i < active_chunks; ++i) {
        printf("Chunk (%zu) [used: %lu/64]: 0x%llX\n",
               i,
               active_people->busy_bits[i],
               (unsigned long long)active_people->chunks[i].value);
    };

    bitset_query(premium_and_active_people, active_people, premium_people, XOR_OP);

    size_t premium_and_active_chunks = premium_and_active_people->busy_chunks + (premium_and_active_people->busy_chunks < premium_and_active_people->chunks_count && premium_and_active_people->busy_bits[premium_and_active_people->busy_chunks] > 0 ? 1 : 0);
    printf("=== Premium and Active ===\n");
    for (size_t i = 0; i < premium_and_active_chunks; ++i) {
        printf("Chunk (%zu) [used: %lu/64]: 0x%llX\n",
               i,
               premium_and_active_people->busy_bits[i],
               (unsigned long long)premium_and_active_people->chunks[i].value);
    };
    printf("\n");

    free_bitset(&active_people);
    free_bitset(&premium_and_active_people);
    free_bitset(&premium_people);
    return 0;
}