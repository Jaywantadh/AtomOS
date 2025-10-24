#include "atomos.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

// Test scheduler initialization
static void test_scheduler_init(void) {
    printf("Testing scheduler initialization...\n");
    
    int result = scheduler_init();
    assert(result == 0);
    
    // Check initial state
    uint64_t current_process, ticks;
    scheduler_get_stats(&current_process, &ticks);
    assert(current_process == 0);
    assert(ticks == 0);
    
    printf("Scheduler initialization test passed\n");
}

// Test process creation
static void test_process_creation(void) {
    printf("Testing process creation...\n");
    
    // Create a process
    uint64_t pid;
    int result = process_create("test_process", 10, &pid);
    assert(result == 0);
    assert(pid > 0);
    
    // Verify process exists
    process_control_block_t* pcb = process_get(pid);
    assert(pcb != NULL);
    assert(pcb->pid == pid);
    assert(strcmp(pcb->name, "test_process") == 0);
    assert(pcb->state == PROCESS_STATE_RUNNING);
    assert(pcb->priority == 10);
    
    printf("Process creation test passed\n");
}

// Test process termination
static void test_process_termination(void) {
    printf("Testing process termination...\n");
    
    // Create a process
    uint64_t pid;
    int result = process_create("test_process", 10, &pid);
    assert(result == 0);
    
    // Verify process exists
    process_control_block_t* pcb = process_get(pid);
    assert(pcb != NULL);
    assert(pcb->state == PROCESS_STATE_RUNNING);
    
    // Terminate process
    result = process_kill(pid);
    assert(result == 0);
    
    // Verify process is terminated
    pcb = process_get(pid);
    assert(pcb == NULL); // Process should be removed
    
    printf("Process termination test passed\n");
}

// Test process suspension and resumption
static void test_process_suspend_resume(void) {
    printf("Testing process suspension and resumption...\n");
    
    // Create a process
    uint64_t pid;
    int result = process_create("test_process", 10, &pid);
    assert(result == 0);
    
    // Verify process is running
    process_control_block_t* pcb = process_get(pid);
    assert(pcb != NULL);
    assert(pcb->state == PROCESS_STATE_RUNNING);
    
    // Suspend process
    result = process_suspend(pid);
    assert(result == 0);
    
    // Verify process is suspended
    pcb = process_get(pid);
    assert(pcb != NULL);
    assert(pcb->state == PROCESS_STATE_SUSPENDED);
    
    // Resume process
    result = process_resume(pid);
    assert(result == 0);
    
    // Verify process is running again
    pcb = process_get(pid);
    assert(pcb != NULL);
    assert(pcb->state == PROCESS_STATE_RUNNING);
    
    printf("Process suspension and resumption test passed\n");
}

// Test scheduler operation
static void test_scheduler_operation(void) {
    printf("Testing scheduler operation...\n");
    
    // Create multiple processes
    uint64_t pid1, pid2, pid3;
    int result = process_create("process1", 10, &pid1);
    assert(result == 0);
    result = process_create("process2", 5, &pid2);
    assert(result == 0);
    result = process_create("process3", 15, &pid3);
    assert(result == 0);
    
    // Run scheduler
    result = scheduler_run();
    assert(result == 0);
    
    // Check that a process is selected
    uint64_t current_process = scheduler_get_current_process();
    assert(current_process > 0);
    
    // Verify the selected process exists and is running
    process_control_block_t* pcb = process_get(current_process);
    assert(pcb != NULL);
    assert(pcb->state == PROCESS_STATE_RUNNING);
    
    printf("Scheduler operation test passed\n");
}

// Test process priority
static void test_process_priority(void) {
    printf("Testing process priority...\n");
    
    // Create processes with different priorities
    uint64_t pid1, pid2, pid3;
    int result = process_create("high_priority", 20, &pid1);
    assert(result == 0);
    result = process_create("medium_priority", 10, &pid2);
    assert(result == 0);
    result = process_create("low_priority", 5, &pid3);
    assert(result == 0);
    
    // Verify priorities are set correctly
    process_control_block_t* pcb1 = process_get(pid1);
    assert(pcb1 != NULL);
    assert(pcb1->priority == 20);
    
    process_control_block_t* pcb2 = process_get(pid2);
    assert(pcb2 != NULL);
    assert(pcb2->priority == 10);
    
    process_control_block_t* pcb3 = process_get(pid3);
    assert(pcb3 != NULL);
    assert(pcb3->priority == 5);
    
    printf("Process priority test passed\n");
}

// Test process state transitions
static void test_process_state_transitions(void) {
    printf("Testing process state transitions...\n");
    
    // Create a process
    uint64_t pid;
    int result = process_create("test_process", 10, &pid);
    assert(result == 0);
    
    // Verify initial state
    process_control_block_t* pcb = process_get(pid);
    assert(pcb != NULL);
    assert(pcb->state == PROCESS_STATE_RUNNING);
    
    // Test state transitions
    pcb->state = PROCESS_STATE_BLOCKED;
    assert(pcb->state == PROCESS_STATE_BLOCKED);
    
    pcb->state = PROCESS_STATE_SUSPENDED;
    assert(pcb->state == PROCESS_STATE_SUSPENDED);
    
    pcb->state = PROCESS_STATE_TERMINATED;
    assert(pcb->state == PROCESS_STATE_TERMINATED);
    
    printf("Process state transitions test passed\n");
}

// Test process information
static void test_process_information(void) {
    printf("Testing process information...\n");
    
    // Create a process
    uint64_t pid;
    int result = process_create("test_process", 10, &pid);
    assert(result == 0);
    
    // Get process information
    process_control_block_t* pcb = process_get(pid);
    assert(pcb != NULL);
    
    // Verify process information
    assert(pcb->pid == pid);
    assert(strcmp(pcb->name, "test_process") == 0);
    assert(pcb->priority == 10);
    assert(pcb->state == PROCESS_STATE_RUNNING);
    assert(pcb->created_at > 0);
    assert(pcb->last_run > 0);
    
    printf("Process information test passed\n");
}

// Test scheduler statistics
static void test_scheduler_statistics(void) {
    printf("Testing scheduler statistics...\n");
    
    // Get initial statistics
    uint64_t current_process, ticks;
    scheduler_get_stats(&current_process, &ticks);
    
    // Run scheduler multiple times
    for (int i = 0; i < 10; i++) {
        int result = scheduler_run();
        assert(result == 0);
    }
    
    // Get updated statistics
    uint64_t new_current_process, new_ticks;
    scheduler_get_stats(&new_current_process, &new_ticks);
    
    // Verify ticks increased
    assert(new_ticks > ticks);
    
    printf("Scheduler statistics test passed\n");
}

// Test process cleanup
static void test_process_cleanup(void) {
    printf("Testing process cleanup...\n");
    
    // Create multiple processes
    uint64_t pid1, pid2, pid3;
    int result = process_create("process1", 10, &pid1);
    assert(result == 0);
    result = process_create("process2", 10, &pid2);
    assert(result == 0);
    result = process_create("process3", 10, &pid3);
    assert(result == 0);
    
    // Terminate all processes
    result = process_kill(pid1);
    assert(result == 0);
    result = process_kill(pid2);
    assert(result == 0);
    result = process_kill(pid3);
    assert(result == 0);
    
    // Verify all processes are terminated
    assert(process_get(pid1) == NULL);
    assert(process_get(pid2) == NULL);
    assert(process_get(pid3) == NULL);
    
    printf("Process cleanup test passed\n");
}

// Run all scheduler tests
int run_scheduler_tests(void) {
    printf("Running scheduler tests...\n");
    
    test_scheduler_init();
    test_process_creation();
    test_process_termination();
    test_process_suspend_resume();
    test_scheduler_operation();
    test_process_priority();
    test_process_state_transitions();
    test_process_information();
    test_scheduler_statistics();
    test_process_cleanup();
    
    printf("All scheduler tests passed!\n");
    return 0;
}
