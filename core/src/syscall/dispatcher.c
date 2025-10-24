#include "atomos.h"
#include <stdio.h>
#include <string.h>

// Syscall handler function type
typedef int (*syscall_handler_t)(const syscall_context_t* context);

// Syscall handler table
static syscall_handler_t syscall_handlers[MAX_SYSCALLS] = {0};

// Initialize syscall handlers
static void init_syscall_handlers(void) {
    // Clear all handlers
    memset(syscall_handlers, 0, sizeof(syscall_handlers));
    
    // Register syscall handlers
    syscall_handlers[SYSCALL_EXIT] = syscall_exit_handler;
    syscall_handlers[SYSCALL_FORK] = syscall_fork_handler;
    syscall_handlers[SYSCALL_READ] = syscall_read_handler;
    syscall_handlers[SYSCALL_WRITE] = syscall_write_handler;
    syscall_handlers[SYSCALL_OPEN] = syscall_open_handler;
    syscall_handlers[SYSCALL_CLOSE] = syscall_close_handler;
    syscall_handlers[SYSCALL_MMAP] = syscall_mmap_handler;
    syscall_handlers[SYSCALL_MUNMAP] = syscall_munmap_handler;
    syscall_handlers[SYSCALL_BRK] = syscall_brk_handler;
    syscall_handlers[SYSCALL_SOCKET] = syscall_socket_handler;
    syscall_handlers[SYSCALL_BIND] = syscall_bind_handler;
    syscall_handlers[SYSCALL_LISTEN] = syscall_listen_handler;
    syscall_handlers[SYSCALL_ACCEPT] = syscall_accept_handler;
    syscall_handlers[SYSCALL_CONNECT] = syscall_connect_handler;
    syscall_handlers[SYSCALL_SEND] = syscall_send_handler;
    syscall_handlers[SYSCALL_RECV] = syscall_recv_handler;
    syscall_handlers[SYSCALL_CLOSE_SOCKET] = syscall_close_socket_handler;
}

// Syscall dispatcher
int syscall_dispatcher(const syscall_context_t* context) {
    if (!context) {
        printf("AtomOS: Null syscall context\n");
        return -1;
    }
    
    // Validate syscall number
    if (context->syscall_number >= MAX_SYSCALLS) {
        printf("AtomOS: Invalid syscall number %lu\n", context->syscall_number);
        return -1;
    }
    
    // Get handler for this syscall
    syscall_handler_t handler = syscall_handlers[context->syscall_number];
    if (!handler) {
        printf("AtomOS: No handler for syscall %lu\n", context->syscall_number);
        return -1;
    }
    
    // Call the handler
    int result = handler(context);
    if (result < 0) {
        printf("AtomOS: Syscall %lu failed with error %d\n", context->syscall_number, result);
    }
    
    return result;
}

// Syscall handlers

// Exit syscall handler
static int syscall_exit_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling exit with code %lu\n", 
           context->process_id, context->args[0]);
    
    // Terminate the process
    process_kill(context->process_id);
    
    return 0;
}

// Fork syscall handler
static int syscall_fork_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling fork\n", context->process_id);
    
    // Create new process
    uint64_t child_pid;
    int result = process_create("child", 5, &child_pid);
    if (result != 0) {
        return -1;
    }
    
    // Return child PID to parent, 0 to child
    return (int)child_pid;
}

// Read syscall handler
static int syscall_read_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling read (fd=%lu, buf=%p, count=%lu)\n",
           context->process_id, context->args[0], (void*)context->args[1], context->args[2]);
    
    // Simulate read operation
    // In a real kernel, this would read from the file descriptor
    return (int)context->args[2]; // Return bytes read
}

// Write syscall handler
static int syscall_write_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling write (fd=%lu, buf=%p, count=%lu)\n",
           context->process_id, context->args[0], (void*)context->args[1], context->args[2]);
    
    // Simulate write operation
    // In a real kernel, this would write to the file descriptor
    return (int)context->args[2]; // Return bytes written
}

// Open syscall handler
static int syscall_open_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling open (path=%s, flags=%lu)\n",
           context->process_id, (char*)context->args[0], context->args[1]);
    
    // Simulate open operation
    // In a real kernel, this would open the file
    return 3; // Return file descriptor
}

// Close syscall handler
static int syscall_close_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling close (fd=%lu)\n",
           context->process_id, context->args[0]);
    
    // Simulate close operation
    // In a real kernel, this would close the file descriptor
    return 0;
}

// Memory map syscall handler
static int syscall_mmap_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling mmap (addr=%p, len=%lu, prot=%lu, flags=%lu)\n",
           context->process_id, (void*)context->args[0], context->args[1], 
           context->args[2], context->args[3]);
    
    // Allocate memory
    uint64_t address;
    int result = safe_memory_alloc(context->args[1], &address);
    if (result != 0) {
        return -1;
    }
    
    return (int)address;
}

// Memory unmap syscall handler
static int syscall_munmap_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling munmap (addr=%p, len=%lu)\n",
           context->process_id, (void*)context->args[0], context->args[1]);
    
    // Free memory
    int result = safe_memory_free(context->args[0]);
    if (result != 0) {
        return -1;
    }
    
    return 0;
}

// Break syscall handler
static int syscall_brk_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling brk (addr=%p)\n",
           context->process_id, (void*)context->args[0]);
    
    // Simulate brk operation
    // In a real kernel, this would adjust the program break
    return 0;
}

// Socket syscall handler
static int syscall_socket_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling socket (domain=%lu, type=%lu, protocol=%lu)\n",
           context->process_id, context->args[0], context->args[1], context->args[2]);
    
    // Simulate socket creation
    // In a real kernel, this would create a socket
    return 4; // Return socket descriptor
}

// Bind syscall handler
static int syscall_bind_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling bind (sockfd=%lu, addr=%p, addrlen=%lu)\n",
           context->process_id, context->args[0], (void*)context->args[1], context->args[2]);
    
    // Simulate bind operation
    // In a real kernel, this would bind the socket
    return 0;
}

// Listen syscall handler
static int syscall_listen_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling listen (sockfd=%lu, backlog=%lu)\n",
           context->process_id, context->args[0], context->args[1]);
    
    // Simulate listen operation
    // In a real kernel, this would start listening
    return 0;
}

// Accept syscall handler
static int syscall_accept_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling accept (sockfd=%lu, addr=%p, addrlen=%p)\n",
           context->process_id, context->args[0], (void*)context->args[1], (void*)context->args[2]);
    
    // Simulate accept operation
    // In a real kernel, this would accept a connection
    return 5; // Return new socket descriptor
}

// Connect syscall handler
static int syscall_connect_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling connect (sockfd=%lu, addr=%p, addrlen=%lu)\n",
           context->process_id, context->args[0], (void*)context->args[1], context->args[2]);
    
    // Simulate connect operation
    // In a real kernel, this would connect to the address
    return 0;
}

// Send syscall handler
static int syscall_send_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling send (sockfd=%lu, buf=%p, len=%lu, flags=%lu)\n",
           context->process_id, context->args[0], (void*)context->args[1], 
           context->args[2], context->args[3]);
    
    // Simulate send operation
    // In a real kernel, this would send data
    return (int)context->args[2]; // Return bytes sent
}

// Receive syscall handler
static int syscall_recv_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling recv (sockfd=%lu, buf=%p, len=%lu, flags=%lu)\n",
           context->process_id, context->args[0], (void*)context->args[1], 
           context->args[2], context->args[3]);
    
    // Simulate receive operation
    // In a real kernel, this would receive data
    return (int)context->args[2]; // Return bytes received
}

// Close socket syscall handler
static int syscall_close_socket_handler(const syscall_context_t* context) {
    printf("AtomOS: Process %lu calling close socket (sockfd=%lu)\n",
           context->process_id, context->args[0]);
    
    // Simulate close socket operation
    // In a real kernel, this would close the socket
    return 0;
}
