cmake_minimum_required(VERSION 3.16)
project(AtomOSCore)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Find required packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(ZMQ REQUIRED libzmq)

# Include directories
include_directories(include)

# Assembly sources
set(ASM_SOURCES
    src/boot/bootstrap.asm
    src/context/switch.asm
    src/syscall/syscall_entry.asm
    src/ipc/ring_buffer.asm
)

# C sources
set(C_SOURCES
    src/ipc/ipc_manager.c
    src/syscall/dispatcher.c
    src/context/scheduler.c
    src/boot/init.c
    src/common/safe_memory.c
)

# Create object files from assembly
foreach(asm_file ${ASM_SOURCES})
    get_filename_component(asm_name ${asm_file} NAME_WE)
    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${asm_name}.o
        COMMAND nasm -f elf64 ${CMAKE_CURRENT_SOURCE_DIR}/${asm_file} -o ${CMAKE_CURRENT_BINARY_DIR}/${asm_name}.o
        DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/${asm_file}
        COMMENT "Assembling ${asm_file}"
    )
    list(APPEND ASM_OBJECTS ${CMAKE_CURRENT_BINARY_DIR}/${asm_name}.o)
endforeach()

# Create the main executable
add_executable(atomos-core ${C_SOURCES} ${ASM_OBJECTS})

# Link libraries
target_link_libraries(atomos-core ${ZMQ_LIBRARIES})
target_include_directories(atomos-core PRIVATE ${ZMQ_INCLUDE_DIRS})
target_compile_options(atomos-core PRIVATE ${ZMQ_CFLAGS_OTHER})

# Compiler flags for safety
target_compile_options(atomos-core PRIVATE 
    -Wall -Wextra -Werror
    -fno-stack-protector
    -fno-builtin
    -fno-common
    -fno-pie
    -mno-red-zone
    -mcmodel=kernel
)

# Linker flags
set_target_properties(atomos-core PROPERTIES
    LINK_FLAGS "-static -nostdlib -nostartfiles"
)

# Enable testing
enable_testing()

# Add tests
add_subdirectory(tests)
