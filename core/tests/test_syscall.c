#include "atomos.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

// Test syscall dispatcher
static void test_syscall_dispatcher(void) {
    printf("Testing syscall dispatcher...\n");
    
    // Test valid syscall
    syscall_context_t context;
    context.syscall_number = SYSCALL_EXIT;
    context.process_id = 100;
    context.args[0] = 0; // exit code
    context.handled = false;
    
    int result = syscall_dispatcher(&context);
    assert(result == 0);
    
    // Test invalid syscall
    context.syscall_number = 999;
    result = syscall_dispatcher(&context);
    assert(result < 0);
    
    printf("Syscall dispatcher test passed\n");
}

// Test syscall argument validation
static void test_syscall_validation(void) {
    printf("Testing syscall validation...\n");
    
    // Test valid syscall numbers
    assert(validate_syscall(SYSCALL_EXIT) == 1);
    assert(validate_syscall(SYSCALL_FORK) == 1);
    assert(validate_syscall(SYSCALL_READ) == 1);
    assert(validate_syscall(SYSCALL_WRITE) == 1);
    assert(validate_syscall(SYSCALL_OPEN) == 1);
    assert(validate_syscall(SYSCALL_CLOSE) == 1);
    assert(validate_syscall(SYSCALL_MMAP) == 1);
    assert(validate_syscall(SYSCALL_MUNMAP) == 1);
    assert(validate_syscall(SYSCALL_BRK) == 1);
    assert(validate_syscall(SYSCALL_SOCKET) == 1);
    assert(validate_syscall(SYSCALL_BIND) == 1);
    assert(validate_syscall(SYSCALL_LISTEN) == 1);
    assert(validate_syscall(SYSCALL_ACCEPT) == 1);
    assert(validate_syscall(SYSCALL_CONNECT) == 1);
    assert(validate_syscall(SYSCALL_SEND) == 1);
    assert(validate_syscall(SYSCALL_RECV) == 1);
    assert(validate_syscall(SYSCALL_CLOSE_SOCKET) == 1);
    
    // Test invalid syscall numbers
    assert(validate_syscall(0) == 0);
    assert(validate_syscall(65) == 0);
    assert(validate_syscall(999) == 0);
    
    printf("Syscall validation test passed\n");
}

// Test syscall argument validation
static void test_syscall_args_validation(void) {
    printf("Testing syscall argument validation...\n");
    
    // Test valid arguments
    assert(validate_syscall_args(SYSCALL_READ, 1, 2, 3) == 1);
    assert(validate_syscall_args(SYSCALL_WRITE, 1, 2, 3) == 1);
    assert(validate_syscall_args(SYSCALL_OPEN, 1, 2, 3) == 1);
    assert(validate_syscall_args(SYSCALL_CLOSE, 1, 2, 3) == 1);
    
    // Test invalid arguments (null pointers)
    assert(validate_syscall_args(SYSCALL_READ, 0, 2, 3) == 0);
    assert(validate_syscall_args(SYSCALL_WRITE, 1, 0, 3) == 0);
    assert(validate_syscall_args(SYSCALL_OPEN, 1, 2, 0) == 0);
    
    printf("Syscall argument validation test passed\n");
}

// Test specific syscall handlers
static void test_syscall_handlers(void) {
    printf("Testing syscall handlers...\n");
    
    // Test exit handler
    syscall_context_t context;
    context.syscall_number = SYSCALL_EXIT;
    context.process_id = 100;
    context.args[0] = 42; // exit code
    context.handled = false;
    
    int result = syscall_dispatcher(&context);
    assert(result == 0);
    
    // Test fork handler
    context.syscall_number = SYSCALL_FORK;
    context.process_id = 100;
    result = syscall_dispatcher(&context);
    assert(result >= 0); // Should return child PID
    
    // Test read handler
    context.syscall_number = SYSCALL_READ;
    context.process_id = 100;
    context.args[0] = 1; // fd
    context.args[1] = (uint64_t)"test"; // buf
    context.args[2] = 4; // count
    result = syscall_dispatcher(&context);
    assert(result == 4); // Should return bytes read
    
    // Test write handler
    context.syscall_number = SYSCALL_WRITE;
    context.process_id = 100;
    context.args[0] = 1; // fd
    context.args[1] = (uint64_t)"test"; // buf
    context.args[2] = 4; // count
    result = syscall_dispatcher(&context);
    assert(result == 4); // Should return bytes written
    
    // Test open handler
    context.syscall_number = SYSCALL_OPEN;
    context.process_id = 100;
    context.args[0] = (uint64_t)"/test/file"; // path
    context.args[1] = 0; // flags
    result = syscall_dispatcher(&context);
    assert(result > 0); // Should return file descriptor
    
    // Test close handler
    context.syscall_number = SYSCALL_CLOSE;
    context.process_id = 100;
    context.args[0] = 3; // fd
    result = syscall_dispatcher(&context);
    assert(result == 0); // Should succeed
    
    printf("Syscall handlers test passed\n");
}

// Test syscall context structure
static void test_syscall_context(void) {
    printf("Testing syscall context structure...\n");
    
    syscall_context_t context;
    context.syscall_number = SYSCALL_READ;
    context.process_id = 100;
    context.args[0] = 1;
    context.args[1] = 2;
    context.args[2] = 3;
    context.args[3] = 4;
    context.args[4] = 5;
    context.args[5] = 6;
    context.return_value = 0;
    context.handled = false;
    
    // Verify context structure
    assert(context.syscall_number == SYSCALL_READ);
    assert(context.process_id == 100);
    assert(context.args[0] == 1);
    assert(context.args[1] == 2);
    assert(context.args[2] == 3);
    assert(context.args[3] == 4);
    assert(context.args[4] == 5);
    assert(context.args[5] == 6);
    assert(context.return_value == 0);
    assert(context.handled == false);
    
    printf("Syscall context test passed\n");
}

// Test syscall error handling
static void test_syscall_error_handling(void) {
    printf("Testing syscall error handling...\n");
    
    // Test null context
    int result = syscall_dispatcher(NULL);
    assert(result < 0);
    
    // Test invalid syscall number
    syscall_context_t context;
    context.syscall_number = 999;
    context.process_id = 100;
    context.handled = false;
    
    result = syscall_dispatcher(&context);
    assert(result < 0);
    
    printf("Syscall error handling test passed\n");
}

// Run all syscall tests
int run_syscall_tests(void) {
    printf("Running syscall tests...\n");
    
    test_syscall_dispatcher();
    test_syscall_validation();
    test_syscall_args_validation();
    test_syscall_handlers();
    test_syscall_context();
    test_syscall_error_handling();
    
    printf("All syscall tests passed!\n");
    return 0;
}
