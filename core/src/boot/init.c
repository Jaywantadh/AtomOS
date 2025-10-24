#include "atomos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <zmq.h>

// Global system state
static system_state_t g_system_state = {0};
static void* g_zmq_context = NULL;
static void* g_zmq_rep_socket = NULL;
static void* g_zmq_pub_socket = NULL;

// Signal handlers for interrupt simulation
static void signal_handler(int sig) {
    printf("AtomOS: Received signal %d (simulated interrupt)\n", sig);
    // In a real kernel, this would handle the interrupt
    // For simulation, we just log it
}

// Initialize system
int system_init(void) {
    printf("AtomOS: Initializing microkernel...\n");
    
    // Initialize system state
    memset(&g_system_state, 0, sizeof(system_state_t));
    g_system_state.next_pid = 1;
    g_system_state.system_initialized = false;
    
    // Initialize IPC ring buffer
    ipc_ring_buffer_init(&g_system_state.ipc_buffer);
    
    // Initialize memory pages
    for (int i = 0; i < 1024; i++) {
        g_system_state.memory_pages[i].address = 0;
        g_system_state.memory_pages[i].size = 0;
        g_system_state.memory_pages[i].allocated = false;
        g_system_state.memory_pages[i].owner_pid = 0;
        g_system_state.memory_pages[i].permissions = 0;
    }
    
    // Set up signal handlers for interrupt simulation
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    signal(SIGUSR1, signal_handler);
    signal(SIGUSR2, signal_handler);
    
    // Initialize ZeroMQ context
    g_zmq_context = zmq_ctx_new();
    if (!g_zmq_context) {
        printf("AtomOS: Failed to create ZeroMQ context\n");
        return -1;
    }
    
    // Create REP socket for synchronous communication
    g_zmq_rep_socket = zmq_socket(g_zmq_context, ZMQ_REP);
    if (!g_zmq_rep_socket) {
        printf("AtomOS: Failed to create REP socket\n");
        return -1;
    }
    
    // Create PUB socket for asynchronous events
    g_zmq_pub_socket = zmq_socket(g_zmq_context, ZMQ_PUB);
    if (!g_zmq_pub_socket) {
        printf("AtomOS: Failed to create PUB socket\n");
        return -1;
    }
    
    // Bind sockets
    if (zmq_bind(g_zmq_rep_socket, "tcp://*:5555") != 0) {
        printf("AtomOS: Failed to bind REP socket\n");
        return -1;
    }
    
    if (zmq_bind(g_zmq_pub_socket, "tcp://*:5556") != 0) {
        printf("AtomOS: Failed to bind PUB socket\n");
        return -1;
    }
    
    // Create init process
    uint64_t init_pid;
    if (process_create("init", 10, &init_pid) != 0) {
        printf("AtomOS: Failed to create init process\n");
        return -1;
    }
    
    g_system_state.current_process = init_pid;
    g_system_state.system_initialized = true;
    
    printf("AtomOS: System initialized successfully\n");
    printf("AtomOS: Init process created with PID %lu\n", init_pid);
    printf("AtomOS: ZeroMQ sockets bound on ports 5555 (REP) and 5556 (PUB)\n");
    
    return 0;
}

// System shutdown
void system_shutdown(void) {
    printf("AtomOS: Shutting down system...\n");
    
    // Close ZeroMQ sockets
    if (g_zmq_rep_socket) {
        zmq_close(g_zmq_rep_socket);
    }
    if (g_zmq_pub_socket) {
        zmq_close(g_zmq_pub_socket);
    }
    if (g_zmq_context) {
        zmq_ctx_destroy(g_zmq_context);
    }
    
    // Terminate all processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (g_system_state.processes[i].pid != 0) {
            process_kill(g_system_state.processes[i].pid);
        }
    }
    
    g_system_state.system_initialized = false;
    printf("AtomOS: System shutdown complete\n");
}

// Get system state
system_state_t* get_system_state(void) {
    return &g_system_state;
}

// Get ZeroMQ context
void* get_zmq_context(void) {
    return g_zmq_context;
}

// Get ZeroMQ REP socket
void* get_zmq_rep_socket(void) {
    return g_zmq_rep_socket;
}

// Get ZeroMQ PUB socket
void* get_zmq_pub_socket(void) {
    return g_zmq_pub_socket;
}

// Main system loop
int system_run(void) {
    if (!g_system_state.system_initialized) {
        printf("AtomOS: System not initialized\n");
        return -1;
    }
    
    printf("AtomOS: Starting main system loop...\n");
    
    // Main system loop
    while (g_system_state.system_initialized) {
        // Run scheduler
        scheduler_run();
        
        // Process IPC messages
        process_ipc_messages();
        
        // Sleep for a short time to prevent busy waiting
        usleep(1000); // 1ms
    }
    
    return 0;
}

// Process IPC messages
static void process_ipc_messages(void) {
    // Check for messages in ring buffer
    ipc_message_t message;
    while (ipc_ring_buffer_pop(&g_system_state.ipc_buffer, &message)) {
        // Process message based on type
        switch (message.message_type) {
            case 1: // Process creation request
                handle_process_creation(&message);
                break;
            case 2: // Memory allocation request
                handle_memory_allocation(&message);
                break;
            case 3: // I/O request
                handle_io_request(&message);
                break;
            case 4: // Network request
                handle_network_request(&message);
                break;
            default:
                printf("AtomOS: Unknown message type %lu\n", message.message_type);
                break;
        }
    }
}

// Handle process creation message
static void handle_process_creation(const ipc_message_t* message) {
    printf("AtomOS: Handling process creation request from PID %lu\n", message->sender_pid);
    // Implementation would create new process
}

// Handle memory allocation message
static void handle_memory_allocation(const ipc_message_t* message) {
    printf("AtomOS: Handling memory allocation request from PID %lu\n", message->sender_pid);
    // Implementation would allocate memory
}

// Handle I/O request message
static void handle_io_request(const ipc_message_t* message) {
    printf("AtomOS: Handling I/O request from PID %lu\n", message->sender_pid);
    // Implementation would handle I/O
}

// Handle network request message
static void handle_network_request(const ipc_message_t* message) {
    printf("AtomOS: Handling network request from PID %lu\n", message->sender_pid);
    // Implementation would handle network
}
