#include "memory_allocator.h"
#include <unistd.h>
#include <string.h>
#include <stdio.h>

/* global state */
static block_header *heap_start = NULL;
static block_header *free_list_head = NULL;

/* helper functions */
static void *get_payload(block_header *block) {
    return (void*)((char*)block + HEADER_SIZE);  // address of payload
}
static block_header *get_block_header(void *ptr) {
    return (block_header*)((char*)ptr - HEADER_SIZE);  // address of header
}
static block_header *request_memory(size_t size) {
    block_header *block = (block_header*)sbrk(size);  // request memory with sbrk() from OS.

    if (block == (void*) - 1) return NULL;

    block->size = size;
    block->is_free = 0;
    block->next = NULL;
    block->prev = NULL;
    block->next_free = NULL;
    block->prev_free = NULL;

    if (heap_start == NULL) {
        heap_start = block;
    } else {
        block_header *last = heap_start;
        while (last->next != NULL) last = last->next;
        last->next = block;
        block->prev = last;
    }

    return block;
}
static block_header *find_free_block(size_t size) {
    block_header *current = free_list_head;

    while (current != NULL) {
        if (current->size >= size) return current;
        current = current->next_free;
    }

    return NULL;
}
static void add_to_free_list(block_header *block) {
    block->next_free = free_list_head;
    block->prev_free = NULL;
    if (free_list_head != NULL) free_list_head->prev_free = block;
    free_list_head = block;
}
static void remove_from_free_list(block_header *block) {
    if (block->prev_free != NULL) {
        block->prev_free->next_free = block->next_free;
    } else {
        free_list_head = block->next_free;
    }

    if (block->next_free != NULL) {
        block->next_free->prev_free = block->prev_free;
    }

    block->next_free = NULL;
    block->prev_free = NULL;
}
static void split_block(block_header *block, size_t size) {
    size_t remaining = block->size - size;
    if (remaining < MIN_BLOCK_SIZE) return;

    block_header *new_block = (block_header*)((char*)block + size);
    new_block->size = remaining;
    new_block->is_free = 1;

    new_block->next = block->next;
    new_block->prev = block;
    if (block->next != NULL) block->next->prev = new_block;
    block->next = new_block;

    block->size = size;

    new_block->next_free = NULL;
    new_block->prev_free = NULL;
    add_to_free_list(new_block);
}

static block_header *coalesce(block_header *block) {
    if (block->next != NULL && block->next->is_free) {
        block_header *next_block = block->next;
        remove_from_free_list(next_block);
        block->size += next_block->size;

        block->next = next_block->next;
        if (next_block->next != NULL) next_block->next->prev = block;
    }

    if (block->prev != NULL && block->prev->is_free) {
        block_header *prev_block = block->prev;
        remove_from_free_list(block);
        prev_block->size += block->size;

        prev_block->next = block->next;
        if (block->next != NULL) block->next->prev = prev_block;

        return prev_block;
    }

    return block;
}

/* public API */
void *mem_alloc(size_t size) {
    if (size == 0) return NULL;
    size_t total_size = ALIGN(HEADER_SIZE + size);

    block_header *block = find_free_block(total_size);
    if (block != NULL) {
        remove_from_free_list(block);
        split_block(block, total_size);
        block->is_free = 0;
    } else {
        block = request_memory(total_size);
        if (block == NULL) return NULL;
    }

    return get_payload(block);
}
void mem_free(void *ptr) {
    if (ptr == NULL) return;
    block_header *block = get_block_header(ptr);
    block->is_free = 1;
    add_to_free_list(block);
    coalesce(block);
}
void *mem_realloc(void *ptr, size_t size) {
    if (ptr == NULL) return mem_alloc(size);
    if (size == 0) {
        mem_free(ptr);
        return NULL;
    }

    block_header *block = get_block_header(ptr);
    size_t total_size = ALIGN(HEADER_SIZE + size);

    if (block->size >= total_size) return ptr;

    // need bigger block:
    void *new_ptr = mem_alloc(size);
    if (new_ptr == NULL) return NULL;

    size_t old_payload_size = block->size - HEADER_SIZE;
    memcpy(new_ptr, ptr, old_payload_size);
    mem_free(ptr);

    return new_ptr;
}

/* debug functions */
void debug_print_heap(void) {
    printf("\n=== HEAP LAYOUT ===\n");
    block_header *current = heap_start;
    int block_num = 0;

    while (current != NULL) {
        printf("[%d] addr = %p | size = %zu | %s\n", block_num++, (void*)current, current->size, current->is_free ? "FREE" : "ALLOCATED");
        current = current->next;
    }
    printf("===================\n\n");
}

void debug_print_free_list(void) {
    printf("\n=== FREE LIST ===\n");
    block_header* current = free_list_head;
    int count = 0;

    while (current != NULL) {
        printf("[%d] addr = %p | size = %zu\n",count++, (void*)current, current->size);
        current = current->next_free;
    }
    printf("Total free blocks: %d\n", count);
    printf("=================\n\n");
}

void debug_heap_stats(void) {
    size_t total_memory = 0;
    size_t free_memory = 0;
    size_t allocated_memory = 0;
    int total_blocks = 0;
    int free_blocks = 0;

    block_header* current = heap_start;
    while (current != NULL) {
        total_blocks++;
        total_memory += current->size;
        if (current->is_free) {
            free_blocks++;
            free_memory += current->size;
        } else {
            allocated_memory += current->size;
        }
        current = current->next;
    }

    printf("\n=== HEAP STATS ===\n");
    printf("Total blocks: %d (free: %d, allocated: %d)\n", total_blocks,free_blocks, total_blocks - free_blocks);
    printf("Total memory: %zu bytes\n", total_memory);
    printf("Free memory: %zu bytes\n", free_memory);
    printf("Allocated memory: %zu bytes\n", allocated_memory);
    printf("==================\n\n");
}
