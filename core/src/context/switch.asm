; Context Switch Assembly Code
; Handles switching between processes in the microkernel

section .text

; Context switch function
; Switches from one process to another
; rdi = from_pid, rsi = to_pid
global context_switch
context_switch:
    ; Save current process state
    push rbp
    mov rbp, rsp
    
    ; Save all general purpose registers
    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15
    
    ; Save flags
    pushfq
    
    ; Get current process PCB address
    ; In a real kernel, this would be a global variable
    ; For simulation, we'll use a simple approach
    mov rax, rdi  ; from_pid
    call get_pcb_address
    mov rbx, rax  ; PCB address
    
    ; Save current process registers to PCB
    ; This is a simplified version - real context switch
    ; would save all registers, including segment registers
    mov [rbx + 0x00], rax   ; Save RAX
    mov [rbx + 0x08], rcx   ; Save RCX
    mov [rbx + 0x10], rdx   ; Save RDX
    mov [rbx + 0x18], rsi   ; Save RSI
    mov [rbx + 0x20], rdi   ; Save RDI
    mov [rbx + 0x28], r8    ; Save R8
    mov [rbx + 0x30], r9    ; Save R9
    mov [rbx + 0x38], r10   ; Save R10
    mov [rbx + 0x40], r11   ; Save R11
    mov [rbx + 0x48], r12   ; Save R12
    mov [rbx + 0x50], r13   ; Save R13
    mov [rbx + 0x58], r14   ; Save R14
    mov [rbx + 0x60], r15   ; Save R15
    
    ; Save stack pointer and base pointer
    mov [rbx + 0x68], rsp   ; Save RSP
    mov [rbx + 0x70], rbp   ; Save RBP
    
    ; Save flags
    mov rax, [rsp]
    mov [rbx + 0x78], rax   ; Save flags
    
    ; Get new process PCB address
    mov rax, rsi  ; to_pid
    call get_pcb_address
    mov rbx, rax  ; PCB address
    
    ; Restore new process registers from PCB
    mov rax, [rbx + 0x00]   ; Restore RAX
    mov rcx, [rbx + 0x08]   ; Restore RCX
    mov rdx, [rbx + 0x10]   ; Restore RDX
    mov rsi, [rbx + 0x18]   ; Restore RSI
    mov rdi, [rbx + 0x20]   ; Restore RDI
    mov r8, [rbx + 0x28]    ; Restore R8
    mov r9, [rbx + 0x30]    ; Restore R9
    mov r10, [rbx + 0x38]   ; Restore R10
    mov r11, [rbx + 0x40]   ; Restore R11
    mov r12, [rbx + 0x48]   ; Restore R12
    mov r13, [rbx + 0x50]   ; Restore R13
    mov r14, [rbx + 0x58]   ; Restore R14
    mov r15, [rbx + 0x60]   ; Restore R15
    
    ; Restore stack pointer and base pointer
    mov rsp, [rbx + 0x68]   ; Restore RSP
    mov rbp, [rbx + 0x70]   ; Restore RBP
    
    ; Restore flags
    mov rax, [rbx + 0x78]   ; Restore flags
    mov [rsp], rax
    
    ; Update current process pointer
    ; In a real kernel, this would update a global variable
    ; For simulation, we'll just return the new PID
    
    ; Restore registers (except rax which contains return value)
    popfq
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    pop rbp
    
    ; Return new process ID
    mov rax, rsi
    ret

; Get PCB address for a given PID
; rdi = pid, returns address in rax
get_pcb_address:
    ; In a real kernel, this would look up the PCB in a table
    ; For simulation, we'll use a simple calculation
    ; PCB size is approximately 256 bytes
    mov rax, rdi
    shl rax, 8  ; Multiply by 256 (PCB size)
    add rax, 0x1000  ; Add base address
    ret

; Save process state
; rdi = pid, rsi = state data
global save_process_state
save_process_state:
    push rbp
    mov rbp, rsp
    
    ; Get PCB address
    call get_pcb_address
    mov rbx, rax
    
    ; Save state data to PCB
    ; This is a simplified version
    mov rax, rsi
    mov [rbx + 0x80], rax  ; Save state
    
    pop rbp
    ret

; Restore process state
; rdi = pid, returns state in rax
global restore_process_state
restore_process_state:
    push rbp
    mov rbp, rsp
    
    ; Get PCB address
    call get_pcb_address
    mov rbx, rax
    
    ; Restore state data from PCB
    mov rax, [rbx + 0x80]  ; Restore state
    
    pop rbp
    ret

; Process suspension
; rdi = pid
global suspend_process
suspend_process:
    push rbp
    mov rbp, rsp
    
    ; Get PCB address
    call get_pcb_address
    mov rbx, rax
    
    ; Set process state to suspended
    mov rax, 4  ; PROCESS_STATE_SUSPENDED
    mov [rbx + 0x88], rax  ; Update state
    
    pop rbp
    ret

; Process resumption
; rdi = pid
global resume_process
resume_process:
    push rbp
    mov rbp, rsp
    
    ; Get PCB address
    call get_pcb_address
    mov rbx, rax
    
    ; Set process state to running
    mov rax, 1  ; PROCESS_STATE_RUNNING
    mov [rbx + 0x88], rax  ; Update state
    
    pop rbp
    ret
