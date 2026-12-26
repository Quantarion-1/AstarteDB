<<<<<<< HEAD
#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t LowPart;
    int32_t High1Time;
    int32_t High2Time;
} KSYSTEM_TIME;

int main(void){
    volatile KSYSTEM_TIME *sys_time = (volatile KSYSTEM_TIME *)0x7FFE0014;

    uint32_t low;
    int32_t high1, high2;

    do {
        high1 = sys_time->High1Time;
        high2 = sys_time->High2Time;
        low = sys_time->LowPart;
    } while (high1 != high2);

    uint64_t filetime = ((uint64_t)high1 << 32) | low;
    uint64_t unix_seconds = (filetime - 116444736000000000ULL) / 10000000ULL;

    printf("Raw FILETIME: %llu\n", filetime);
    printf("Unix Timestamp: %llu\n", unix_seconds);

    return 0;
=======
#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t LowPart;
    int32_t High1Time;
    int32_t High2Time;
} KSYSTEM_TIME;

int main(void){
    volatile KSYSTEM_TIME *sys_time = (volatile KSYSTEM_TIME *)0x7FFE0014;

    uint32_t low;
    int32_t high1, high2;

    do {
        high1 = sys_time->High1Time;
        high2 = sys_time->High2Time;
        low = sys_time->LowPart;
    } while (high1 != high2);

    uint64_t filetime = ((uint64_t)high1 << 32) | low;
    uint64_t unix_seconds = (filetime - 116444736000000000ULL) / 10000000ULL;

    printf("Raw FILETIME: %llu\n", filetime);
    printf("Unix Timestamp: %llu\n", unix_seconds);

    return 0;
>>>>>>> a33ae3c3d8c297818dc8689a5c635f50222edec1
}