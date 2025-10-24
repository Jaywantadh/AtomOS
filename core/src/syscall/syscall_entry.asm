; System Call Entry Point
; Handles system call entry and register management

section .text

; System call entry point
; This is called when a process makes a system call
; Registers contain:
;   rax = syscall number
;   rdi, rsi, rdx, r10, r8, r9 = arguments
global syscall_entry
syscall_entry:
    ; Save all registers
    push rbp
    mov rbp, rsp
    
    ; Save general purpose registers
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
    
    ; Set up syscall context structure
    ; This will be passed to the C syscall dispatcher
    sub rsp, 64  ; Allocate space for syscall context
    
    ; Fill syscall context
    mov [rsp + 0x00], rax  ; syscall number
    mov [rsp + 0x08], rdi  ; arg1
    mov [rsp + 0x10], rsi  ; arg2
    mov [rsp + 0x18], rdx  ; arg3
    mov [rsp + 0x20], r10  ; arg4
    mov [rsp + 0x28], r8   ; arg5
    mov [rsp + 0x30], r9   ; arg6
    
    ; Get current process ID
    ; In a real kernel, this would be stored in a global variable
    ; For simulation, we'll use a simple approach
    call get_current_process_id
    mov [rsp + 0x38], rax  ; process_id
    
    ; Call C syscall dispatcher
    mov rdi, rsp  ; Pass context structure
    call syscall_dispatcher
    
    ; Store return value
    mov [rsp + 0x40], rax  ; return_value
    
    ; Restore registers
    add rsp, 64   ; Deallocate context space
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
    
    ; Return to user space
    ; In a real kernel, this would use iret
    ; Here we just return
    ret

; Get current process ID
; Returns PID in rax
get_current_process_id:
    ; In a real kernel, this would read from a global variable
    ; For simulation, we'll use a simple approach
    mov rax, 1  ; Return PID 1 (init process)
    ret

; System call wrapper functions
; These provide a C-callable interface for system calls

; Exit system call
global syscall_exit
syscall_exit:
    mov rax, 1  ; SYSCALL_EXIT
    int 0x80    ; Software interrupt (simulated)
    ret

; Fork system call
global syscall_fork
syscall_fork:
    mov rax, 2  ; SYSCALL_FORK
    int 0x80    ; Software interrupt (simulated)
    ret

; Read system call
global syscall_read
syscall_read:
    mov rax, 3  ; SYSCALL_READ
    int 0x80    ; Software interrupt (simulated)
    ret

; Write system call
global syscall_write
syscall_write:
    mov rax, 4  ; SYSCALL_WRITE
    int 0x80    ; Software interrupt (simulated)
    ret

; Open system call
global syscall_open
syscall_open:
    mov rax, 5  ; SYSCALL_OPEN
    int 0x80    ; Software interrupt (simulated)
    ret

; Close system call
global syscall_close
syscall_close:
    mov rax, 6  ; SYSCALL_CLOSE
    int 0x80    ; Software interrupt (simulated)
    ret

; Memory map system call
global syscall_mmap
syscall_mmap:
    mov rax, 9  ; SYSCALL_MMAP
    int 0x80    ; Software interrupt (simulated)
    ret

; Memory unmap system call
global syscall_munmap
syscall_munmap:
    mov rax, 11 ; SYSCALL_MUNMAP
    int 0x80    ; Software interrupt (simulated)
    ret

; Break system call
global syscall_brk
syscall_brk:
    mov rax, 12 ; SYSCALL_BRK
    int 0x80    ; Software interrupt (simulated)
    ret

; Socket system call
global syscall_socket
syscall_socket:
    mov rax, 41 ; SYSCALL_SOCKET
    int 0x80    ; Software interrupt (simulated)
    ret

; Bind system call
global syscall_bind
syscall_bind:
    mov rax, 49 ; SYSCALL_BIND
    int 0x80    ; Software interrupt (simulated)
    ret

; Listen system call
global syscall_listen
syscall_listen:
    mov rax, 50 ; SYSCALL_LISTEN
    int 0x80    ; Software interrupt (simulated)
    ret

; Accept system call
global syscall_accept
syscall_accept:
    mov rax, 43 ; SYSCALL_ACCEPT
    int 0x80    ; Software interrupt (simulated)
    ret

; Connect system call
global syscall_connect
syscall_connect:
    mov rax, 42 ; SYSCALL_CONNECT
    int 0x80    ; Software interrupt (simulated)
    ret

; Send system call
global syscall_send
syscall_send:
    mov rax, 44 ; SYSCALL_SEND
    int 0x80    ; Software interrupt (simulated)
    ret

; Receive system call
global syscall_recv
syscall_recv:
    mov rax, 45 ; SYSCALL_RECV
    int 0x80    ; Software interrupt (simulated)
    ret

; System call validation
; Validates that a syscall number is valid
; rdi = syscall number, returns 1 if valid, 0 if invalid
global validate_syscall
validate_syscall:
    ; Check if syscall number is within valid range
    cmp rdi, 1
    jl invalid_syscall
    cmp rdi, 64
    jg invalid_syscall
    
    ; Valid syscall
    mov rax, 1
    ret

invalid_syscall:
    mov rax, 0
    ret

; System call argument validation
; Validates syscall arguments
; rdi = syscall number, rsi = arg1, rdx = arg2, rcx = arg3
; Returns 1 if valid, 0 if invalid
global validate_syscall_args
validate_syscall_args:
    ; Basic validation - check for null pointers where appropriate
    ; This is a simplified version
    
    ; Check for null pointer arguments
    test rsi, rsi
    jz invalid_args
    test rdx, rdx
    jz invalid_args
    
    ; Valid arguments
    mov rax, 1
    ret

invalid_args:
    mov rax, 0
    ret
