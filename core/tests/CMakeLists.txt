# Test executable
add_executable(core-tests
    test_ipc.c
    test_syscall.c
    test_memory.c
    test_scheduler.c
)

# Link with main core library
target_link_libraries(core-tests atomos-core)

# Add tests
add_test(NAME ipc_tests COMMAND core-tests --test=ipc)
add_test(NAME syscall_tests COMMAND core-tests --test=syscall)
add_test(NAME memory_tests COMMAND core-tests --test=memory)
add_test(NAME scheduler_tests COMMAND core-tests --test=scheduler)
