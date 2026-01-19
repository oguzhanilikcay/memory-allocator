#ifndef MEMORY_ALLOCATOR_H
#define MEMORY_ALLOCATOR_H

#include <stddef.h>

/* structures */
// memory layout: [ HEADER (48 bytes)  |  PAYLOAD (user data) ]
typedef struct block_header {
    size_t size;                    // total block size (header + payload)
    int is_free;                    // 0 = allocated, 1 = free
    struct block_header *next;      // next block in memory (for coalescing)
    struct block_header *prev;      // previous block in memory (for coalescing)
    struct block_header *next_free; // next block in free list
    struct block_header *prev_free; // previous block in free list
} block_header;

/* constants */
#define HEADER_SIZE sizeof(block_header)  // metadata size. needed to find where payload starts.
#define ALIGNMENT 8 // CPUs prefer addresses that are multiples of 8. misaligned access is slow or crashes.
#define ALIGN(size) (((size) + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1))  // rounds size up to multiple of 8.
#define MIN_BLOCK_SIZE (HEADER_SIZE + ALIGNMENT) // smallest splittable block. anything smaller is wasted space.

/* public API */
void *mem_alloc(size_t size);
void mem_free(void *ptr);
void *mem_realloc(void *ptr, size_t size);

/* debug functions */
void debug_print_heap(void);
void debug_print_free_list(void);
void debug_heap_stats(void);

#endif
