#ifndef ATOMOS_H
#define ATOMOS_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// System constants
#define MAX_PROCESSES 256
#define MAX_SYSCALLS 64
#define PAGE_SIZE 4096
#define MAX_PROCESS_NAME 64
#define MAX_SYSCALL_ARGS 8

// Process states
typedef enum {
    PROCESS_STATE_UNKNOWN = 0,
    PROCESS_STATE_RUNNING = 1,
    PROCESS_STATE_BLOCKED = 2,
    PROCESS_STATE_TERMINATED = 3,
    PROCESS_STATE_SUSPENDED = 4
} process_state_t;

// Syscall numbers
typedef enum {
    SYSCALL_EXIT = 1,
    SYSCALL_FORK = 2,
    SYSCALL_READ = 3,
    SYSCALL_WRITE = 4,
    SYSCALL_OPEN = 5,
    SYSCALL_CLOSE = 6,
    SYSCALL_MMAP = 9,
    SYSCALL_MUNMAP = 11,
    SYSCALL_BRK = 12,
    SYSCALL_SOCKET = 41,
    SYSCALL_BIND = 49,
    SYSCALL_LISTEN = 50,
    SYSCALL_ACCEPT = 43,
    SYSCALL_CONNECT = 42,
    SYSCALL_SEND = 44,
    SYSCALL_RECV = 45,
    SYSCALL_CLOSE_SOCKET = 6
} syscall_number_t;

// Process Control Block (PCB)
typedef struct {
    uint64_t pid;
    char name[MAX_PROCESS_NAME];
    process_state_t state;
    uint64_t priority;
    uint64_t program_counter;
    uint64_t stack_pointer;
    uint64_t base_pointer;
    uint64_t memory_start;
    uint64_t memory_size;
    uint64_t registers[16]; // General purpose registers
    uint64_t created_at;
    uint64_t last_run;
} process_control_block_t;

// Syscall context
typedef struct {
    uint64_t syscall_number;
    uint64_t process_id;
    uint64_t args[MAX_SYSCALL_ARGS];
    uint64_t return_value;
    bool handled;
} syscall_context_t;

// IPC message structure
typedef struct {
    uint64_t message_id;
    uint64_t sender_pid;
    uint64_t receiver_pid;
    uint64_t message_type;
    uint64_t data_size;
    uint8_t data[256]; // Fixed size for simplicity
    uint64_t timestamp;
} ipc_message_t;

// Ring buffer for IPC
typedef struct {
    ipc_message_t messages[256];
    uint64_t head;
    uint64_t tail;
    uint64_t count;
    bool full;
} ipc_ring_buffer_t;

// Memory page structure
typedef struct {
    uint64_t address;
    uint64_t size;
    bool allocated;
    uint64_t owner_pid;
    uint64_t permissions;
} memory_page_t;

// System state
typedef struct {
    process_control_block_t processes[MAX_PROCESSES];
    uint64_t process_count;
    uint64_t current_process;
    ipc_ring_buffer_t ipc_buffer;
    memory_page_t memory_pages[1024];
    uint64_t next_pid;
    bool system_initialized;
} system_state_t;

// Function declarations

// Assembly functions
extern void bootstrap_init(void);
extern void context_switch(uint64_t from_pid, uint64_t to_pid);
extern void syscall_entry(void);
extern void ipc_ring_buffer_init(ipc_ring_buffer_t* buffer);
extern bool ipc_ring_buffer_push(ipc_ring_buffer_t* buffer, const ipc_message_t* message);
extern bool ipc_ring_buffer_pop(ipc_ring_buffer_t* buffer, ipc_message_t* message);

// C functions
int system_init(void);
int syscall_dispatcher(const syscall_context_t* context);
int scheduler_run(void);
int safe_memory_alloc(uint64_t size, uint64_t* address);
int safe_memory_free(uint64_t address);
void system_shutdown(void);

// Process management
int process_create(const char* name, uint64_t priority, uint64_t* pid);
int process_kill(uint64_t pid);
int process_suspend(uint64_t pid);
int process_resume(uint64_t pid);
process_control_block_t* process_get(uint64_t pid);

// Memory management
int memory_alloc_page(uint64_t size, uint64_t* address);
int memory_free_page(uint64_t address);
int memory_get_stats(uint64_t* total, uint64_t* allocated, uint64_t* free);

// IPC functions
int ipc_send_message(uint64_t sender_pid, uint64_t receiver_pid, 
                    uint64_t message_type, const void* data, uint64_t data_size);
int ipc_receive_message(uint64_t receiver_pid, ipc_message_t* message);
int ipc_get_message_count(uint64_t receiver_pid);

// Utility functions
uint64_t get_current_time(void);
void safe_copy_memory(void* dest, const void* src, size_t size);
bool is_valid_address(uint64_t address, uint64_t size);

#endif // ATOMOS_H
