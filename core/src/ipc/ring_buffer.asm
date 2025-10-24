; IPC Ring Buffer Assembly Code
; Low-level ring buffer operations for inter-process communication

section .text

; Initialize ring buffer
; rdi = buffer address
global ipc_ring_buffer_init
ipc_ring_buffer_init:
    push rbp
    mov rbp, rsp
    
    ; Initialize buffer structure
    mov qword [rdi + 0x00], 0  ; head = 0
    mov qword [rdi + 0x08], 0  ; tail = 0
    mov qword [rdi + 0x10], 0  ; count = 0
    mov byte [rdi + 0x18], 0   ; full = false
    
    pop rbp
    ret

; Push message to ring buffer
; rdi = buffer address, rsi = message address
; Returns 1 if successful, 0 if buffer full
global ipc_ring_buffer_push
ipc_ring_buffer_push:
    push rbp
    mov rbp, rsp
    push rbx
    push rcx
    push rdx
    
    ; Check if buffer is full
    mov rax, [rdi + 0x18]  ; full flag
    test rax, rax
    jnz buffer_full
    
    ; Get current head position
    mov rbx, [rdi + 0x00]  ; head
    
    ; Calculate message slot address
    ; Each message is 256 bytes
    mov rcx, rbx
    shl rcx, 8  ; Multiply by 256
    add rcx, rdi
    add rcx, 32  ; Skip buffer header (32 bytes)
    
    ; Copy message data
    ; Message structure: 8 bytes each for fields
    mov rdx, [rsi + 0x00]  ; message_id
    mov [rcx + 0x00], rdx
    mov rdx, [rsi + 0x08]  ; sender_pid
    mov [rcx + 0x08], rdx
    mov rdx, [rsi + 0x10]  ; receiver_pid
    mov [rcx + 0x10], rdx
    mov rdx, [rsi + 0x18]  ; message_type
    mov [rcx + 0x18], rdx
    mov rdx, [rsi + 0x20]  ; data_size
    mov [rcx + 0x20], rdx
    mov rdx, [rsi + 0x28]  ; timestamp
    mov [rcx + 0x28], rdx
    
    ; Copy data field (256 bytes)
    mov rdx, 0
copy_data_loop:
    cmp rdx, 256
    jge copy_data_done
    mov al, [rsi + 0x30 + rdx]
    mov [rcx + 0x30 + rdx], al
    inc rdx
    jmp copy_data_loop

copy_data_done:
    ; Update head pointer
    inc rbx
    cmp rbx, 256  ; Buffer size
    jl update_head
    mov rbx, 0    ; Wrap around
update_head:
    mov [rdi + 0x00], rbx  ; Update head
    
    ; Update count
    mov rcx, [rdi + 0x10]  ; count
    inc rcx
    mov [rdi + 0x10], rcx  ; Update count
    
    ; Check if buffer is now full
    cmp rcx, 256
    jl not_full
    mov byte [rdi + 0x18], 1  ; Set full flag
not_full:
    
    ; Success
    mov rax, 1
    jmp push_done

buffer_full:
    mov rax, 0

push_done:
    pop rdx
    pop rcx
    pop rbx
    pop rbp
    ret

; Pop message from ring buffer
; rdi = buffer address, rsi = message address
; Returns 1 if successful, 0 if buffer empty
global ipc_ring_buffer_pop
ipc_ring_buffer_pop:
    push rbp
    mov rbp, rsp
    push rbx
    push rcx
    push rdx
    
    ; Check if buffer is empty
    mov rax, [rdi + 0x10]  ; count
    test rax, rax
    jz buffer_empty
    
    ; Get current tail position
    mov rbx, [rdi + 0x08]  ; tail
    
    ; Calculate message slot address
    ; Each message is 256 bytes
    mov rcx, rbx
    shl rcx, 8  ; Multiply by 256
    add rcx, rdi
    add rcx, 32  ; Skip buffer header (32 bytes)
    
    ; Copy message data
    ; Message structure: 8 bytes each for fields
    mov rdx, [rcx + 0x00]  ; message_id
    mov [rsi + 0x00], rdx
    mov rdx, [rcx + 0x08]  ; sender_pid
    mov [rsi + 0x08], rdx
    mov rdx, [rcx + 0x10]  ; receiver_pid
    mov [rsi + 0x10], rdx
    mov rdx, [rcx + 0x18]  ; message_type
    mov [rsi + 0x18], rdx
    mov rdx, [rcx + 0x20]  ; data_size
    mov [rsi + 0x20], rdx
    mov rdx, [rcx + 0x28]  ; timestamp
    mov [rsi + 0x28], rdx
    
    ; Copy data field (256 bytes)
    mov rdx, 0
copy_data_loop_pop:
    cmp rdx, 256
    jge copy_data_done_pop
    mov al, [rcx + 0x30 + rdx]
    mov [rsi + 0x30 + rdx], al
    inc rdx
    jmp copy_data_loop_pop

copy_data_done_pop:
    ; Update tail pointer
    inc rbx
    cmp rbx, 256  ; Buffer size
    jl update_tail
    mov rbx, 0    ; Wrap around
update_tail:
    mov [rdi + 0x08], rbx  ; Update tail
    
    ; Update count
    mov rcx, [rdi + 0x10]  ; count
    dec rcx
    mov [rdi + 0x10], rcx  ; Update count
    
    ; Clear full flag if buffer is no longer full
    mov byte [rdi + 0x18], 0  ; Clear full flag
    
    ; Success
    mov rax, 1
    jmp pop_done

buffer_empty:
    mov rax, 0

pop_done:
    pop rdx
    pop rcx
    pop rbx
    pop rbp
    ret

; Get ring buffer status
; rdi = buffer address
; Returns: rax = count, rbx = head, rcx = tail, rdx = full flag
global ipc_ring_buffer_status
ipc_ring_buffer_status:
    mov rax, [rdi + 0x10]  ; count
    mov rbx, [rdi + 0x00]  ; head
    mov rcx, [rdi + 0x08]  ; tail
    mov rdx, [rdi + 0x18]  ; full flag
    ret

; Check if ring buffer is empty
; rdi = buffer address
; Returns 1 if empty, 0 if not empty
global ipc_ring_buffer_is_empty
ipc_ring_buffer_is_empty:
    mov rax, [rdi + 0x10]  ; count
    test rax, rax
    jz is_empty
    mov rax, 0
    ret
is_empty:
    mov rax, 1
    ret

; Check if ring buffer is full
; rdi = buffer address
; Returns 1 if full, 0 if not full
global ipc_ring_buffer_is_full
ipc_ring_buffer_is_full:
    mov rax, [rdi + 0x18]  ; full flag
    ret

; Clear ring buffer
; rdi = buffer address
global ipc_ring_buffer_clear
ipc_ring_buffer_clear:
    mov qword [rdi + 0x00], 0  ; head = 0
    mov qword [rdi + 0x08], 0  ; tail = 0
    mov qword [rdi + 0x10], 0  ; count = 0
    mov byte [rdi + 0x18], 0   ; full = false
    ret
