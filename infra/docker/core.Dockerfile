# Multi-stage Dockerfile for AtomOS Core
# Build stage with NASM, CMake, GCC and runtime stage minimal

# Build stage
FROM ubuntu:22.04 AS builder

# Install build dependencies
RUN apt-get update && apt-get install -y \
    nasm \
    cmake \
    gcc \
    g++ \
    make \
    pkg-config \
    libzmq3-dev \
    libzmq-dev \
    libcunit1-dev \
    && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /build

# Copy source code
COPY core/ ./core/

# Build the core
WORKDIR /build/core
RUN cmake -B build -DCMAKE_BUILD_TYPE=Release
RUN cmake --build build

# Runtime stage
FROM ubuntu:22.04 AS runtime

# Install runtime dependencies
RUN apt-get update && apt-get install -y \
    libzmq5 \
    && rm -rf /var/lib/apt/lists/*

# Create non-root user for safety
RUN useradd -m -s /bin/bash atomos

# Set working directory
WORKDIR /app

# Copy built binary from builder stage
COPY --from=builder /build/core/build/atomos-core ./atomos-core

# Change ownership to atomos user
RUN chown atomos:atomos /app/atomos-core

# Switch to non-root user
USER atomos

# Expose ports for ZeroMQ communication
EXPOSE 5555 5556

# Set environment variables
ENV ATOMOS_CORE_PORT=5555
ENV ATOMOS_EVENT_PORT=5556

# Health check
HEALTHCHECK --interval=30s --timeout=10s --start-period=5s --retries=3 \
    CMD pgrep -f atomos-core || exit 1

# Run the core
CMD ["./atomos-core"]
