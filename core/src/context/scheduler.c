#include "atomos.h"
#include <stdio.h>
#include <string.h>

// Scheduler state
static uint64_t g_current_process = 0;
static uint64_t g_scheduler_ticks = 0;
static const uint64_t SCHEDULER_QUANTUM = 100; // 100ms quantum

// Initialize scheduler
int scheduler_init(void) {
    g_current_process = 0;
    g_scheduler_ticks = 0;
    return 0;
}

// Run scheduler
int scheduler_run(void) {
    system_state_t* state = get_system_state();
    if (!state || !state->system_initialized) {
        return -1;
    }
    
    // Increment scheduler ticks
    g_scheduler_ticks++;
    
    // Check if we need to schedule a new process
    if (g_scheduler_ticks % SCHEDULER_QUANTUM == 0) {
        return schedule_next_process();
    }
    
    return 0;
}

// Schedule next process
static int schedule_next_process(void) {
    system_state_t* state = get_system_state();
    if (!state) {
        return -1;
    }
    
    // Find next runnable process
    uint64_t next_pid = find_next_runnable_process();
    if (next_pid == 0) {
        // No runnable processes
        return 0;
    }
    
    // If we're switching to a different process
    if (next_pid != g_current_process) {
        printf("AtomOS: Context switch from PID %lu to PID %lu\n", 
               g_current_process, next_pid);
        
        // Perform context switch
        context_switch(g_current_process, next_pid);
        
        // Update current process
        g_current_process = next_pid;
        state->current_process = next_pid;
        
        // Update process last run time
        process_control_block_t* pcb = process_get(next_pid);
        if (pcb) {
            pcb->last_run = get_current_time();
        }
    }
    
    return 0;
}

// Find next runnable process
static uint64_t find_next_runnable_process(void) {
    system_state_t* state = get_system_state();
    if (!state) {
        return 0;
    }
    
    // Simple round-robin scheduler
    // In a real kernel, this would be more sophisticated
    
    // Start from current process + 1
    uint64_t start_pid = g_current_process + 1;
    if (start_pid >= MAX_PROCESSES) {
        start_pid = 1; // Start from init process
    }
    
    // Look for runnable processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        uint64_t pid = (start_pid + i) % MAX_PROCESSES;
        if (pid == 0) continue; // Skip PID 0
        
        process_control_block_t* pcb = process_get(pid);
        if (pcb && pcb->pid == pid && pcb->state == PROCESS_STATE_RUNNING) {
            return pid;
        }
    }
    
    // If no runnable processes found, return current process
    return g_current_process;
}

// Get current process
uint64_t scheduler_get_current_process(void) {
    return g_current_process;
}

// Set current process
void scheduler_set_current_process(uint64_t pid) {
    g_current_process = pid;
}

// Get scheduler statistics
void scheduler_get_stats(uint64_t* current_process, uint64_t* ticks) {
    if (current_process) {
        *current_process = g_current_process;
    }
    if (ticks) {
        *ticks = g_scheduler_ticks;
    }
}

// Process management functions

// Create process
int process_create(const char* name, uint64_t priority, uint64_t* pid) {
    system_state_t* state = get_system_state();
    if (!state || !pid) {
        return -1;
    }
    
    // Find free process slot
    int slot = -1;
    for (int i = 1; i < MAX_PROCESSES; i++) {
        if (state->processes[i].pid == 0) {
            slot = i;
            break;
        }
    }
    
    if (slot == -1) {
        printf("AtomOS: No free process slots\n");
        return -1;
    }
    
    // Initialize process control block
    process_control_block_t* pcb = &state->processes[slot];
    pcb->pid = state->next_pid++;
    pcb->state = PROCESS_STATE_RUNNING;
    pcb->priority = priority;
    pcb->program_counter = 0;
    pcb->stack_pointer = 0;
    pcb->base_pointer = 0;
    pcb->memory_start = 0;
    pcb->memory_size = 0;
    pcb->created_at = get_current_time();
    pcb->last_run = pcb->created_at;
    
    // Copy process name
    strncpy(pcb->name, name, MAX_PROCESS_NAME - 1);
    pcb->name[MAX_PROCESS_NAME - 1] = '\0';
    
    // Initialize registers
    for (int i = 0; i < 16; i++) {
        pcb->registers[i] = 0;
    }
    
    *pid = pcb->pid;
    state->process_count++;
    
    printf("AtomOS: Created process %s with PID %lu\n", name, pcb->pid);
    
    return 0;
}

// Kill process
int process_kill(uint64_t pid) {
    system_state_t* state = get_system_state();
    if (!state) {
        return -1;
    }
    
    // Find process
    process_control_block_t* pcb = process_get(pid);
    if (!pcb) {
        printf("AtomOS: Process %lu not found\n", pid);
        return -1;
    }
    
    // Terminate process
    pcb->state = PROCESS_STATE_TERMINATED;
    pcb->pid = 0; // Mark slot as free
    state->process_count--;
    
    printf("AtomOS: Process %lu terminated\n", pid);
    
    return 0;
}

// Suspend process
int process_suspend(uint64_t pid) {
    process_control_block_t* pcb = process_get(pid);
    if (!pcb) {
        return -1;
    }
    
    pcb->state = PROCESS_STATE_SUSPENDED;
    printf("AtomOS: Process %lu suspended\n", pid);
    
    return 0;
}

// Resume process
int process_resume(uint64_t pid) {
    process_control_block_t* pcb = process_get(pid);
    if (!pcb) {
        return -1;
    }
    
    pcb->state = PROCESS_STATE_RUNNING;
    printf("AtomOS: Process %lu resumed\n", pid);
    
    return 0;
}

// Get process control block
process_control_block_t* process_get(uint64_t pid) {
    system_state_t* state = get_system_state();
    if (!state) {
        return NULL;
    }
    
    // Find process
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (state->processes[i].pid == pid) {
            return &state->processes[i];
        }
    }
    
    return NULL;
}

// Get current time (simulated)
uint64_t get_current_time(void) {
    // In a real kernel, this would read from a hardware timer
    // For simulation, we'll use a simple counter
    static uint64_t time_counter = 0;
    return ++time_counter;
}
