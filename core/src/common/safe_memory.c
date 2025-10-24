#include "atomos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

// Memory management state
static uint64_t g_memory_base = 0;
static uint64_t g_memory_size = 0;
static uint64_t g_memory_used = 0;
static bool g_memory_initialized = false;

// Initialize safe memory system
int safe_memory_init(void) {
    printf("AtomOS: Initializing safe memory system...\n");
    
    // Allocate a large chunk of memory for simulation
    g_memory_size = 1024 * 1024 * 1024; // 1GB
    g_memory_base = (uint64_t)mmap(NULL, g_memory_size, 
                                   PROT_READ | PROT_WRITE,
                                   MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    
    if (g_memory_base == (uint64_t)MAP_FAILED) {
        printf("AtomOS: Failed to allocate memory\n");
        return -1;
    }
    
    g_memory_used = 0;
    g_memory_initialized = true;
    
    printf("AtomOS: Safe memory system initialized (base=0x%lx, size=%lu)\n", 
           g_memory_base, g_memory_size);
    
    return 0;
}

// Shutdown safe memory system
void safe_memory_shutdown(void) {
    if (g_memory_initialized && g_memory_base != 0) {
        munmap((void*)g_memory_base, g_memory_size);
        g_memory_base = 0;
        g_memory_size = 0;
        g_memory_used = 0;
        g_memory_initialized = false;
        printf("AtomOS: Safe memory system shutdown\n");
    }
}

// Allocate memory safely
int safe_memory_alloc(uint64_t size, uint64_t* address) {
    if (!g_memory_initialized || !address) {
        return -1;
    }
    
    // Align size to page boundary
    uint64_t aligned_size = (size + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
    
    // Check if we have enough memory
    if (g_memory_used + aligned_size > g_memory_size) {
        printf("AtomOS: Not enough memory (requested %lu, available %lu)\n", 
               aligned_size, g_memory_size - g_memory_used);
        return -1;
    }
    
    // Allocate memory
    *address = g_memory_base + g_memory_used;
    g_memory_used += aligned_size;
    
    printf("AtomOS: Allocated %lu bytes at address 0x%lx\n", aligned_size, *address);
    
    return 0;
}

// Free memory safely
int safe_memory_free(uint64_t address) {
    if (!g_memory_initialized) {
        return -1;
    }
    
    // Validate address
    if (address < g_memory_base || address >= g_memory_base + g_memory_size) {
        printf("AtomOS: Invalid memory address 0x%lx\n", address);
        return -1;
    }
    
    // In a real kernel, this would free the memory
    // For simulation, we just log it
    printf("AtomOS: Freed memory at address 0x%lx\n", address);
    
    return 0;
}

// Get memory statistics
int memory_get_stats(uint64_t* total, uint64_t* allocated, uint64_t* free) {
    if (!g_memory_initialized) {
        return -1;
    }
    
    if (total) {
        *total = g_memory_size;
    }
    if (allocated) {
        *allocated = g_memory_used;
    }
    if (free) {
        *free = g_memory_size - g_memory_used;
    }
    
    return 0;
}

// Safe memory copy
void safe_copy_memory(void* dest, const void* src, size_t size) {
    if (!dest || !src || size == 0) {
        return;
    }
    
    // Validate addresses are within our memory space
    if (!is_valid_address((uint64_t)dest, size) || 
        !is_valid_address((uint64_t)src, size)) {
        printf("AtomOS: Invalid memory addresses for copy\n");
        return;
    }
    
    // Perform the copy
    memcpy(dest, src, size);
}

// Safe memory set
void safe_memset(void* dest, int value, size_t size) {
    if (!dest || size == 0) {
        return;
    }
    
    // Validate address is within our memory space
    if (!is_valid_address((uint64_t)dest, size)) {
        printf("AtomOS: Invalid memory address for set\n");
        return;
    }
    
    // Perform the set
    memset(dest, value, size);
}

// Validate memory address
bool is_valid_address(uint64_t address, uint64_t size) {
    if (!g_memory_initialized) {
        return false;
    }
    
    // Check if address is within our allocated memory space
    if (address < g_memory_base || 
        address + size > g_memory_base + g_memory_size) {
        return false;
    }
    
    return true;
}

// Memory page allocation
int memory_alloc_page(uint64_t size, uint64_t* address) {
    return safe_memory_alloc(size, address);
}

// Memory page deallocation
int memory_free_page(uint64_t address) {
    return safe_memory_free(address);
}

// Get memory page information
int memory_get_page_info(uint64_t address, uint64_t* size, bool* allocated) {
    if (!g_memory_initialized) {
        return -1;
    }
    
    // Validate address
    if (!is_valid_address(address, 1)) {
        return -1;
    }
    
    // In a real kernel, this would look up page information
    // For simulation, we'll return basic info
    if (size) {
        *size = PAGE_SIZE;
    }
    if (allocated) {
        *allocated = true; // Assume allocated if address is valid
    }
    
    return 0;
}

// Memory protection
int memory_protect(uint64_t address, uint64_t size, int prot) {
    if (!g_memory_initialized) {
        return -1;
    }
    
    // Validate address
    if (!is_valid_address(address, size)) {
        return -1;
    }
    
    // In a real kernel, this would change memory protection
    // For simulation, we just log it
    printf("AtomOS: Memory protection changed for address 0x%lx (size %lu, prot %d)\n", 
           address, size, prot);
    
    return 0;
}

// Memory mapping
int memory_map(uint64_t address, uint64_t size, int prot, int flags) {
    if (!g_memory_initialized) {
        return -1;
    }
    
    // In a real kernel, this would create a memory mapping
    // For simulation, we just allocate memory
    return safe_memory_alloc(size, &address);
}

// Memory unmapping
int memory_unmap(uint64_t address, uint64_t size) {
    if (!g_memory_initialized) {
        return -1;
    }
    
    // In a real kernel, this would remove a memory mapping
    // For simulation, we just free memory
    return safe_memory_free(address);
}
