#include "atomos.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

// Test safe memory allocation
static void test_safe_memory_alloc(void) {
    printf("Testing safe memory allocation...\n");
    
    // Initialize memory system
    int result = safe_memory_init();
    assert(result == 0);
    
    // Test allocation
    uint64_t address;
    result = safe_memory_alloc(1024, &address);
    assert(result == 0);
    assert(address != 0);
    
    // Test allocation with page alignment
    uint64_t address2;
    result = safe_memory_alloc(4096, &address2);
    assert(result == 0);
    assert(address2 != 0);
    assert(address2 != address);
    
    // Test allocation with custom size
    uint64_t address3;
    result = safe_memory_alloc(8192, &address3);
    assert(result == 0);
    assert(address3 != 0);
    assert(address3 != address);
    assert(address3 != address2);
    
    printf("Safe memory allocation test passed\n");
}

// Test safe memory deallocation
static void test_safe_memory_free(void) {
    printf("Testing safe memory deallocation...\n");
    
    // Allocate memory
    uint64_t address;
    int result = safe_memory_alloc(1024, &address);
    assert(result == 0);
    
    // Free memory
    result = safe_memory_free(address);
    assert(result == 0);
    
    // Test freeing invalid address
    result = safe_memory_free(0x12345678);
    assert(result == 0); // Should not crash
    
    printf("Safe memory deallocation test passed\n");
}

// Test memory statistics
static void test_memory_stats(void) {
    printf("Testing memory statistics...\n");
    
    // Get initial stats
    uint64_t total, allocated, free;
    int result = memory_get_stats(&total, &allocated, &free);
    assert(result == 0);
    assert(total > 0);
    assert(allocated >= 0);
    assert(free >= 0);
    assert(total == allocated + free);
    
    // Allocate some memory
    uint64_t address;
    result = safe_memory_alloc(4096, &address);
    assert(result == 0);
    
    // Get stats after allocation
    uint64_t total2, allocated2, free2;
    result = memory_get_stats(&total2, &allocated2, &free2);
    assert(result == 0);
    assert(total2 == total);
    assert(allocated2 > allocated);
    assert(free2 < free);
    assert(total2 == allocated2 + free2);
    
    printf("Memory statistics test passed\n");
}

// Test safe memory copy
static void test_safe_memory_copy(void) {
    printf("Testing safe memory copy...\n");
    
    // Allocate source and destination memory
    uint64_t src_addr, dst_addr;
    int result = safe_memory_alloc(1024, &src_addr);
    assert(result == 0);
    result = safe_memory_alloc(1024, &dst_addr);
    assert(result == 0);
    
    // Fill source with test data
    char* src = (char*)src_addr;
    for (int i = 0; i < 1024; i++) {
        src[i] = i % 256;
    }
    
    // Copy memory
    safe_copy_memory((void*)dst_addr, (void*)src_addr, 1024);
    
    // Verify copy
    char* dst = (char*)dst_addr;
    for (int i = 0; i < 1024; i++) {
        assert(dst[i] == src[i]);
    }
    
    printf("Safe memory copy test passed\n");
}

// Test safe memory set
static void test_safe_memory_set(void) {
    printf("Testing safe memory set...\n");
    
    // Allocate memory
    uint64_t address;
    int result = safe_memory_alloc(1024, &address);
    assert(result == 0);
    
    // Set memory to specific value
    safe_memset((void*)address, 0x42, 1024);
    
    // Verify memory was set
    char* ptr = (char*)address;
    for (int i = 0; i < 1024; i++) {
        assert(ptr[i] == 0x42);
    }
    
    printf("Safe memory set test passed\n");
}

// Test address validation
static void test_address_validation(void) {
    printf("Testing address validation...\n");
    
    // Test valid addresses
    assert(is_valid_address(0x1000, 1024) == true);
    assert(is_valid_address(0x2000, 4096) == true);
    assert(is_valid_address(0x3000, 8192) == true);
    
    // Test invalid addresses (before memory base)
    assert(is_valid_address(0x100, 1024) == false);
    assert(is_valid_address(0x500, 4096) == false);
    
    // Test zero size
    assert(is_valid_address(0x1000, 0) == true);
    
    printf("Address validation test passed\n");
}

// Test memory page operations
static void test_memory_pages(void) {
    printf("Testing memory page operations...\n");
    
    // Test page allocation
    uint64_t address;
    int result = memory_alloc_page(4096, &address);
    assert(result == 0);
    assert(address != 0);
    
    // Test page deallocation
    result = memory_free_page(address);
    assert(result == 0);
    
    // Test page info
    uint64_t size;
    bool allocated;
    result = memory_get_page_info(address, &size, &allocated);
    assert(result == 0);
    assert(size == PAGE_SIZE);
    assert(allocated == true);
    
    printf("Memory page operations test passed\n");
}

// Test memory protection
static void test_memory_protection(void) {
    printf("Testing memory protection...\n");
    
    // Allocate memory
    uint64_t address;
    int result = safe_memory_alloc(4096, &address);
    assert(result == 0);
    
    // Test memory protection
    result = memory_protect(address, 4096, PROT_READ);
    assert(result == 0);
    
    result = memory_protect(address, 4096, PROT_READ | PROT_WRITE);
    assert(result == 0);
    
    result = memory_protect(address, 4096, PROT_READ | PROT_WRITE | PROT_EXEC);
    assert(result == 0);
    
    printf("Memory protection test passed\n");
}

// Test memory mapping
static void test_memory_mapping(void) {
    printf("Testing memory mapping...\n");
    
    // Test memory map
    uint64_t address = 0x1000;
    int result = memory_map(address, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE);
    assert(result == 0);
    
    // Test memory unmap
    result = memory_unmap(address, 4096);
    assert(result == 0);
    
    printf("Memory mapping test passed\n");
}

// Run all memory tests
int run_memory_tests(void) {
    printf("Running memory tests...\n");
    
    test_safe_memory_alloc();
    test_safe_memory_free();
    test_memory_stats();
    test_safe_memory_copy();
    test_safe_memory_set();
    test_address_validation();
    test_memory_pages();
    test_memory_protection();
    test_memory_mapping();
    
    printf("All memory tests passed!\n");
    return 0;
}
