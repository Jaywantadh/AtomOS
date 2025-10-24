#include "atomos.h"
#include <stdio.h>
#include <string.h>
#include <zmq.h>
#include <pthread.h>

// IPC manager state
static pthread_t g_ipc_thread;
static bool g_ipc_running = false;

// IPC message processing thread
static void* ipc_thread_func(void* arg) {
    system_state_t* state = get_system_state();
    void* rep_socket = get_zmq_rep_socket();
    void* pub_socket = get_zmq_pub_socket();
    
    printf("AtomOS: IPC thread started\n");
    
    while (g_ipc_running) {
        // Check for incoming messages on REP socket
        zmq_pollitem_t items[1];
        items[0].socket = rep_socket;
        items[0].events = ZMQ_POLLIN;
        
        int rc = zmq_poll(items, 1, 100); // 100ms timeout
        if (rc > 0 && items[0].revents & ZMQ_POLLIN) {
            // Receive message
            char buffer[1024];
            int size = zmq_recv(rep_socket, buffer, sizeof(buffer), 0);
            if (size > 0) {
                printf("AtomOS: Received IPC message (%d bytes)\n", size);
                
                // Process message
                process_ipc_message(buffer, size);
                
                // Send response
                const char* response = "OK";
                zmq_send(rep_socket, response, strlen(response), 0);
            }
        }
        
        // Process messages from ring buffer
        process_ring_buffer_messages();
    }
    
    printf("AtomOS: IPC thread stopped\n");
    return NULL;
}

// Initialize IPC manager
int ipc_manager_init(void) {
    printf("AtomOS: Initializing IPC manager...\n");
    
    g_ipc_running = true;
    
    // Start IPC thread
    int rc = pthread_create(&g_ipc_thread, NULL, ipc_thread_func, NULL);
    if (rc != 0) {
        printf("AtomOS: Failed to create IPC thread\n");
        return -1;
    }
    
    printf("AtomOS: IPC manager initialized\n");
    return 0;
}

// Shutdown IPC manager
void ipc_manager_shutdown(void) {
    printf("AtomOS: Shutting down IPC manager...\n");
    
    g_ipc_running = false;
    
    // Wait for IPC thread to finish
    pthread_join(g_ipc_thread, NULL);
    
    printf("AtomOS: IPC manager shutdown complete\n");
}

// Process IPC message
static void process_ipc_message(const char* buffer, int size) {
    // Parse message format: [syscall_id, process_id, arg1, arg2, ...]
    // This is a simplified parser
    
    if (size < 8) {
        printf("AtomOS: Invalid IPC message size\n");
        return;
    }
    
    // Extract syscall ID and process ID
    uint64_t syscall_id = *(uint64_t*)buffer;
    uint64_t process_id = *(uint64_t*)(buffer + 8);
    
    printf("AtomOS: Processing IPC message - syscall %lu from process %lu\n", 
           syscall_id, process_id);
    
    // Create syscall context
    syscall_context_t context;
    context.syscall_number = syscall_id;
    context.process_id = process_id;
    context.handled = false;
    
    // Extract arguments (simplified)
    if (size >= 16) {
        context.args[0] = *(uint64_t*)(buffer + 16);
    }
    if (size >= 24) {
        context.args[1] = *(uint64_t*)(buffer + 24);
    }
    if (size >= 32) {
        context.args[2] = *(uint64_t*)(buffer + 32);
    }
    if (size >= 40) {
        context.args[3] = *(uint64_t*)(buffer + 40);
    }
    if (size >= 48) {
        context.args[4] = *(uint64_t*)(buffer + 48);
    }
    if (size >= 56) {
        context.args[5] = *(uint64_t*)(buffer + 56);
    }
    
    // Dispatch syscall
    int result = syscall_dispatcher(&context);
    printf("AtomOS: Syscall %lu completed with result %d\n", syscall_id, result);
}

// Process messages from ring buffer
static void process_ring_buffer_messages(void) {
    system_state_t* state = get_system_state();
    if (!state) {
        return;
    }
    
    // Process messages from ring buffer
    ipc_message_t message;
    while (ipc_ring_buffer_pop(&state->ipc_buffer, &message)) {
        printf("AtomOS: Processing ring buffer message from PID %lu to PID %lu\n",
               message.sender_pid, message.receiver_pid);
        
        // Handle message based on type
        switch (message.message_type) {
            case 1: // Process creation
                handle_process_creation_message(&message);
                break;
            case 2: // Memory allocation
                handle_memory_allocation_message(&message);
                break;
            case 3: // I/O operation
                handle_io_operation_message(&message);
                break;
            case 4: // Network operation
                handle_network_operation_message(&message);
                break;
            default:
                printf("AtomOS: Unknown message type %lu\n", message.message_type);
                break;
        }
    }
}

// Handle process creation message
static void handle_process_creation_message(const ipc_message_t* message) {
    printf("AtomOS: Handling process creation message\n");
    
    // Extract process name from message data
    char process_name[64];
    strncpy(process_name, (char*)message->data, sizeof(process_name) - 1);
    process_name[sizeof(process_name) - 1] = '\0';
    
    // Create process
    uint64_t pid;
    int result = process_create(process_name, 5, &pid);
    if (result == 0) {
        printf("AtomOS: Created process %s with PID %lu\n", process_name, pid);
    } else {
        printf("AtomOS: Failed to create process %s\n", process_name);
    }
}

// Handle memory allocation message
static void handle_memory_allocation_message(const ipc_message_t* message) {
    printf("AtomOS: Handling memory allocation message\n");
    
    // Extract allocation size from message data
    uint64_t size = *(uint64_t*)message->data;
    
    // Allocate memory
    uint64_t address;
    int result = safe_memory_alloc(size, &address);
    if (result == 0) {
        printf("AtomOS: Allocated %lu bytes at address 0x%lx\n", size, address);
    } else {
        printf("AtomOS: Failed to allocate %lu bytes\n", size);
    }
}

// Handle I/O operation message
static void handle_io_operation_message(const ipc_message_t* message) {
    printf("AtomOS: Handling I/O operation message\n");
    
    // Extract I/O operation details from message data
    char operation[64];
    strncpy(operation, (char*)message->data, sizeof(operation) - 1);
    operation[sizeof(operation) - 1] = '\0';
    
    printf("AtomOS: I/O operation: %s\n", operation);
}

// Handle network operation message
static void handle_network_operation_message(const ipc_message_t* message) {
    printf("AtomOS: Handling network operation message\n");
    
    // Extract network operation details from message data
    char operation[64];
    strncpy(operation, (char*)message->data, sizeof(operation) - 1);
    operation[sizeof(operation) - 1] = '\0';
    
    printf("AtomOS: Network operation: %s\n", operation);
}

// Send IPC message
int ipc_send_message(uint64_t sender_pid, uint64_t receiver_pid, 
                    uint64_t message_type, const void* data, uint64_t data_size) {
    system_state_t* state = get_system_state();
    if (!state) {
        return -1;
    }
    
    // Create message
    ipc_message_t message;
    message.message_id = get_current_time();
    message.sender_pid = sender_pid;
    message.receiver_pid = receiver_pid;
    message.message_type = message_type;
    message.data_size = data_size;
    message.timestamp = get_current_time();
    
    // Copy data
    if (data && data_size > 0) {
        size_t copy_size = (data_size > 256) ? 256 : data_size;
        memcpy(message.data, data, copy_size);
    }
    
    // Push to ring buffer
    if (!ipc_ring_buffer_push(&state->ipc_buffer, &message)) {
        printf("AtomOS: Failed to send IPC message - buffer full\n");
        return -1;
    }
    
    printf("AtomOS: Sent IPC message from PID %lu to PID %lu\n", sender_pid, receiver_pid);
    return 0;
}

// Receive IPC message
int ipc_receive_message(uint64_t receiver_pid, ipc_message_t* message) {
    system_state_t* state = get_system_state();
    if (!state || !message) {
        return -1;
    }
    
    // Check ring buffer for messages
    ipc_message_t temp_message;
    while (ipc_ring_buffer_pop(&state->ipc_buffer, &temp_message)) {
        if (temp_message.receiver_pid == receiver_pid) {
            *message = temp_message;
            return 0;
        } else {
            // Put message back (this is a simplified approach)
            ipc_ring_buffer_push(&state->ipc_buffer, &temp_message);
        }
    }
    
    return -1; // No messages
}

// Get IPC message count
int ipc_get_message_count(uint64_t receiver_pid) {
    system_state_t* state = get_system_state();
    if (!state) {
        return -1;
    }
    
    // Count messages for this process
    int count = 0;
    ipc_message_t temp_message;
    
    // This is a simplified approach - in a real implementation,
    // we'd need a more sophisticated message queuing system
    while (ipc_ring_buffer_pop(&state->ipc_buffer, &temp_message)) {
        if (temp_message.receiver_pid == receiver_pid) {
            count++;
        }
        // Put message back
        ipc_ring_buffer_push(&state->ipc_buffer, &temp_message);
    }
    
    return count;
}
