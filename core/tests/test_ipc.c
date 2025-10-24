#include "atomos.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

// Test IPC ring buffer functionality
static void test_ipc_ring_buffer_init(void) {
    printf("Testing IPC ring buffer initialization...\n");
    
    ipc_ring_buffer_t buffer;
    ipc_ring_buffer_init(&buffer);
    
    assert(buffer.head == 0);
    assert(buffer.tail == 0);
    assert(buffer.count == 0);
    assert(buffer.full == false);
    
    printf("IPC ring buffer initialization test passed\n");
}

static void test_ipc_ring_buffer_push_pop(void) {
    printf("Testing IPC ring buffer push/pop...\n");
    
    ipc_ring_buffer_t buffer;
    ipc_ring_buffer_init(&buffer);
    
    // Create test message
    ipc_message_t message;
    message.message_id = 1;
    message.sender_pid = 100;
    message.receiver_pid = 200;
    message.message_type = 1;
    message.data_size = 10;
    message.timestamp = 12345;
    strcpy((char*)message.data, "test data");
    
    // Push message
    bool result = ipc_ring_buffer_push(&buffer, &message);
    assert(result == true);
    assert(buffer.count == 1);
    
    // Pop message
    ipc_message_t received_message;
    result = ipc_ring_buffer_pop(&buffer, &received_message);
    assert(result == true);
    assert(buffer.count == 0);
    
    // Verify message content
    assert(received_message.message_id == message.message_id);
    assert(received_message.sender_pid == message.sender_pid);
    assert(received_message.receiver_pid == message.receiver_pid);
    assert(received_message.message_type == message.message_type);
    assert(received_message.data_size == message.data_size);
    assert(received_message.timestamp == message.timestamp);
    assert(strcmp((char*)received_message.data, "test data") == 0);
    
    printf("IPC ring buffer push/pop test passed\n");
}

static void test_ipc_ring_buffer_wraparound(void) {
    printf("Testing IPC ring buffer wraparound...\n");
    
    ipc_ring_buffer_t buffer;
    ipc_ring_buffer_init(&buffer);
    
    // Fill buffer to capacity
    for (int i = 0; i < 256; i++) {
        ipc_message_t message;
        message.message_id = i;
        message.sender_pid = 100;
        message.receiver_pid = 200;
        message.message_type = 1;
        message.data_size = 0;
        message.timestamp = i;
        
        bool result = ipc_ring_buffer_push(&buffer, &message);
        assert(result == true);
    }
    
    // Buffer should be full
    assert(buffer.full == true);
    assert(buffer.count == 256);
    
    // Try to push one more message (should fail)
    ipc_message_t message;
    message.message_id = 999;
    message.sender_pid = 100;
    message.receiver_pid = 200;
    message.message_type = 1;
    message.data_size = 0;
    message.timestamp = 999;
    
    bool result = ipc_ring_buffer_push(&buffer, &message);
    assert(result == false);
    
    // Pop all messages
    for (int i = 0; i < 256; i++) {
        ipc_message_t received_message;
        result = ipc_ring_buffer_pop(&buffer, &received_message);
        assert(result == true);
        assert(received_message.message_id == i);
    }
    
    // Buffer should be empty
    assert(buffer.count == 0);
    assert(buffer.full == false);
    
    printf("IPC ring buffer wraparound test passed\n");
}

// Test IPC message integrity
static void test_ipc_message_integrity(void) {
    printf("Testing IPC message integrity...\n");
    
    ipc_ring_buffer_t buffer;
    ipc_ring_buffer_init(&buffer);
    
    // Create multiple messages with different content
    for (int i = 0; i < 10; i++) {
        ipc_message_t message;
        message.message_id = i;
        message.sender_pid = 100 + i;
        message.receiver_pid = 200 + i;
        message.message_type = i % 4 + 1;
        message.data_size = i * 10;
        message.timestamp = 1000 + i;
        
        // Fill data with pattern
        for (int j = 0; j < 256; j++) {
            message.data[j] = (i + j) % 256;
        }
        
        bool result = ipc_ring_buffer_push(&buffer, &message);
        assert(result == true);
    }
    
    // Pop and verify all messages
    for (int i = 0; i < 10; i++) {
        ipc_message_t received_message;
        bool result = ipc_ring_buffer_pop(&buffer, &received_message);
        assert(result == true);
        
        assert(received_message.message_id == i);
        assert(received_message.sender_pid == 100 + i);
        assert(received_message.receiver_pid == 200 + i);
        assert(received_message.message_type == i % 4 + 1);
        assert(received_message.data_size == i * 10);
        assert(received_message.timestamp == 1000 + i);
        
        // Verify data pattern
        for (int j = 0; j < 256; j++) {
            assert(received_message.data[j] == (i + j) % 256);
        }
    }
    
    printf("IPC message integrity test passed\n");
}

// Test IPC buffer status functions
static void test_ipc_buffer_status(void) {
    printf("Testing IPC buffer status functions...\n");
    
    ipc_ring_buffer_t buffer;
    ipc_ring_buffer_init(&buffer);
    
    // Test empty buffer
    assert(ipc_ring_buffer_is_empty(&buffer) == true);
    assert(ipc_ring_buffer_is_full(&buffer) == false);
    
    // Add one message
    ipc_message_t message;
    message.message_id = 1;
    message.sender_pid = 100;
    message.receiver_pid = 200;
    message.message_type = 1;
    message.data_size = 0;
    message.timestamp = 12345;
    
    bool result = ipc_ring_buffer_push(&buffer, &message);
    assert(result == true);
    assert(ipc_ring_buffer_is_empty(&buffer) == false);
    assert(ipc_ring_buffer_is_full(&buffer) == false);
    
    // Clear buffer
    ipc_ring_buffer_clear(&buffer);
    assert(buffer.head == 0);
    assert(buffer.tail == 0);
    assert(buffer.count == 0);
    assert(buffer.full == false);
    assert(ipc_ring_buffer_is_empty(&buffer) == true);
    
    printf("IPC buffer status test passed\n");
}

// Run all IPC tests
int run_ipc_tests(void) {
    printf("Running IPC tests...\n");
    
    test_ipc_ring_buffer_init();
    test_ipc_ring_buffer_push_pop();
    test_ipc_ring_buffer_wraparound();
    test_ipc_message_integrity();
    test_ipc_buffer_status();
    
    printf("All IPC tests passed!\n");
    return 0;
}
