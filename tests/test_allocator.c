#include "../src/memory_allocator.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

/* test cases */
void test_basic_malloc_free(void) {
    printf("Test : Basic malloc/free... ");

    void *ptr = mem_alloc(100);
    assert(ptr != NULL);
    mem_free(ptr);
    printf("PASSED\n");
}
void test_multiple_allocations(void) {
    printf("Test : Multiple allocations... ");

    void *p1 = mem_alloc(50);
    void *p2 = mem_alloc(100);
    void *p3 = mem_alloc(200);

    assert(p1 != NULL);
    assert(p2 != NULL);
    assert(p3 != NULL);

    assert(p1 != p2);
    assert(p1 != p3);
    assert(p2 != p3);

    printf("PASSED\n");
}
void test_write_read(void) {
    printf("Test : Write and read data... ");

    char* str = (char*)mem_alloc(50);
    assert(str != NULL);

    strcpy(str, "Hello, Custom Allocator!");
    assert(strcmp(str, "Hello, Custom Allocator!") == 0);

    mem_free(str);

    printf("PASSED\n");
}
void test_reuse_freed_block(void) {
    printf("Test : Reuse freed block... ");

    void* p1 = mem_alloc(100);
    assert(p1 != NULL);
    mem_free(p1);

    void* p2 = mem_alloc(100);
    assert(p2 != NULL);

    mem_free(p2);

    printf("PASSED\n");
}
void test_split_block(void) {
    printf("Test : Block splitting... ");

    void* big = mem_alloc(1000);
    mem_free(big);

    void* small = mem_alloc(100);
    assert(small != NULL);

    void* small2 = mem_alloc(100);
    assert(small2 != NULL);
    assert(small2 != small);

    mem_free(small);
    mem_free(small2);

    printf("PASSED\n");
}
void test_coalesce(void) {
    printf("Test : Coalescing... ");

    void* p1 = mem_alloc(100);
    void* p2 = mem_alloc(100);
    void* p3 = mem_alloc(100);

    assert(p1 != NULL);
    assert(p2 != NULL);
    assert(p3 != NULL);

    mem_free(p1);
    mem_free(p2);
    mem_free(p3);

    void* big = mem_alloc(250);
    assert(big != NULL);

    mem_free(big);

    printf("PASSED\n");
}
void test_zero_size(void) {
    printf("Test : Zero size malloc... ");

    void *ptr = mem_alloc(0);
    assert(ptr == NULL);

    printf("PASSED\n");
}
void test_null_free(void) {
    printf("Test : Free NULL... ");

    mem_free(NULL);

    printf("PASSED\n");
}

/* interactive debug */
void interactive_test(void) {
    printf("\n=== INTERACTIVE TEST ===\n");

    printf("Allocating 3 blocks...\n");
    void* p1 = mem_alloc(64);
    void* p2 = mem_alloc(128);
    void* p3 = mem_alloc(256);

    debug_print_heap();
    debug_print_free_list();
    debug_heap_stats();

    printf("Freeing middle block (p2)...\n");
    mem_free(p2);

    debug_print_heap();
    debug_print_free_list();

    printf("Freeing first block (p1)...\n");
    mem_free(p1);

    debug_print_heap();
    debug_print_free_list();

    printf("Freeing last block (p3)...\n");
    mem_free(p3);

    debug_print_heap();
    debug_print_free_list();
    debug_heap_stats();
}



int main(void) {
    printf("\n========================================\n");
    printf("   Memory Allocator Tests\n");
    printf("========================================\n\n");

    test_basic_malloc_free();
    test_multiple_allocations();
    test_write_read();
    test_reuse_freed_block();
    test_split_block();
    test_coalesce();
    test_zero_size();
    test_null_free();

    printf("\n----------------------------------------\n");
    printf("All tests passed!\n");
    printf("----------------------------------------\n");

    interactive_test();


    return 0;
}
