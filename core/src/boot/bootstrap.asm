; AtomOS Bootstrap Assembly Code
; Safe initialization routine for microkernel simulation
; No real boot - just simulation entry point

section .text
global bootstrap_init

; Bootstrap initialization
; Sets up basic system state and calls C initialization
bootstrap_init:
    ; Save registers
    push rbp
    mov rbp, rsp
    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi

    ; Initialize basic system state
    ; Clear direction flag
    cld
    
    ; Set up stack for kernel mode
    ; In a real kernel, this would set up the kernel stack
    ; Here we just ensure we have a valid stack
    mov rsp, rbp
    
    ; Initialize segment registers (simulated)
    ; In real mode, we'd set up GDT, but this is userspace simulation
    ; Just ensure we have valid segment selectors
    mov ax, 0x10  ; Data segment
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    
    ; Set up basic CPU state
    ; Enable interrupts (simulated)
    sti
    
    ; Call C initialization function
    ; This will set up the rest of the system
    call system_init
    
    ; Check if initialization was successful
    cmp rax, 0
    jne bootstrap_error
    
    ; Restore registers
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    pop rbp
    
    ; Return success
    mov rax, 0
    ret

bootstrap_error:
    ; Handle initialization error
    ; In a real kernel, this might panic
    ; Here we just return error code
    mov rax, -1
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    pop rbp
    ret

; System call entry point
; This is called when a process makes a system call
global syscall_entry
syscall_entry:
    ; Save all registers
    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push rbp
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15
    
    ; Set up syscall context
    ; rax contains syscall number
    ; rdi, rsi, rdx, r10, r8, r9 contain arguments
    mov rbx, rax        ; syscall number
    mov rcx, rdi        ; arg1
    mov rdx, rsi        ; arg2
    mov rsi, rdx        ; arg3
    mov rdi, r10        ; arg4
    mov r8, r8          ; arg5
    mov r9, r9          ; arg6
    
    ; Call syscall dispatcher
    ; This will handle the actual syscall
    call syscall_dispatcher
    
    ; Restore all registers
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rbp
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    
    ; Return to user space
    ; In a real kernel, this would use iret
    ; Here we just return
    ret

; Context switch function
; Switches from one process to another
global context_switch
context_switch:
    ; rdi = from_pid, rsi = to_pid
    push rbp
    mov rbp, rsp
    
    ; Save current process state
    ; This is a simplified version - real context switch
    ; would save/restore all registers and memory mappings
    
    ; For now, just update the current process pointer
    ; In a real implementation, this would:
    ; 1. Save current process registers to PCB
    ; 2. Load new process registers from PCB
    ; 3. Update memory mappings
    ; 4. Switch stacks
    
    ; Update current process
    mov rax, rsi  ; to_pid
    ; In real kernel: mov [current_process], rax
    
    pop rbp
    ret

; Safe memory operations
; These functions provide safe memory access without direct hardware access

; Safe memory copy
global safe_copy_memory
safe_copy_memory:
    ; rdi = dest, rsi = src, rdx = size
    push rbp
    mov rbp, rsp
    push rcx
    
    ; Check for null pointers
    test rdi, rdi
    jz safe_copy_error
    test rsi, rsi
    jz safe_copy_error
    
    ; Check for zero size
    test rdx, rdx
    jz safe_copy_done
    
    ; Perform the copy
    mov rcx, rdx
    rep movsb
    
    ; Success
    mov rax, 0
    jmp safe_copy_done

safe_copy_error:
    mov rax, -1

safe_copy_done:
    pop rcx
    pop rbp
    ret

; Safe memory set
global safe_memset
safe_memset:
    ; rdi = dest, rsi = value, rdx = size
    push rbp
    mov rbp, rsp
    push rcx
    
    ; Check for null pointer
    test rdi, rdi
    jz safe_memset_error
    
    ; Check for zero size
    test rdx, rdx
    jz safe_memset_done
    
    ; Perform the set
    mov rcx, rdx
    mov al, sil
    rep stosb
    
    ; Success
    mov rax, 0
    jmp safe_memset_done

safe_memset_error:
    mov rax, -1

safe_memset_done:
    pop rcx
    pop rbp
    ret
