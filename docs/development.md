# AtomOS Development Guide

## Prerequisites

### Required Software
- Docker and Docker Compose
- Go 1.22+
- NASM (Netwide Assembler)
- CMake 3.16+
- GCC/G++
- Protocol Buffers compiler (protoc)

### Development Environment Setup

```bash
# Install dependencies on Ubuntu/Debian
sudo apt-get update
sudo apt-get install -y \
    docker.io docker-compose \
    golang-go \
    nasm \
    cmake \
    build-essential \
    protobuf-compiler \
    libzmq3-dev

# Install Go dependencies
go install google.golang.org/protobuf/cmd/protoc-gen-go@latest
go install google.golang.org/grpc/cmd/protoc-gen-go-grpc@latest
```

## Building from Source

### 1. Clone and Setup

```bash
git clone <repository-url>
cd AtomOS
```

### 2. Generate Protocol Buffers

```bash
make proto
```

This generates Go code from `.proto` files in the `proto/` directory.

### 3. Build Core Microkernel

```bash
make core
```

This compiles the Assembly and C code using CMake and NASM.

### 4. Build Go Services

```bash
make services
```

This builds all Go microservices and the CLI client.

### 5. Build Docker Images

```bash
make docker
```

This builds Docker images for all components.

## Running the System

### 1. Start All Services

```bash
make up
```

This starts the complete AtomOS system using Docker Compose.

### 2. Access Services

- **API Gateway**: http://localhost:8080
- **Grafana**: http://localhost:3000 (admin/admin)
- **Prometheus**: http://localhost:9090
- **Service Metrics**: http://localhost:8080-8084/metrics

### 3. Use CLI Client

```bash
./client/bin/atomos-cli
```

## Development Workflow

### 1. Core Development

**Location**: `core/`

**Build Process**:
```bash
cd core
cmake -B build
cmake --build build
```

**Testing**:
```bash
cd core
ctest --test-dir build
```

**Key Files**:
- `src/boot/bootstrap.asm` - System initialization
- `src/context/switch.asm` - Context switching
- `src/syscall/syscall_entry.asm` - System call handling
- `src/ipc/ring_buffer.asm` - IPC operations
- `src/ipc/ipc_manager.c` - ZeroMQ communication
- `src/syscall/dispatcher.c` - System call routing
- `src/context/scheduler.c` - Process scheduling
- `src/common/safe_memory.c` - Memory management

### 2. Service Development

**Location**: `services/`

**Structure**:
```
service-name/
├── main.go           # Entry point
├── handler.go        # gRPC handlers
├── service.go        # Business logic
├── zmq_client.go     # ZeroMQ client
├── metrics.go        # Prometheus metrics
├── go.mod            # Go module
└── Dockerfile        # Container definition
```

**Development**:
```bash
cd services/memory-manager
go mod tidy
go build -o memory-manager .
go test ./...
```

### 3. API Gateway Development

**Location**: `gateway/`

**Features**:
- REST API endpoints
- gRPC client connections
- Request routing
- OpenAPI documentation

**Development**:
```bash
cd gateway
go mod tidy
go build -o gateway .
go test ./...
```

### 4. CLI Client Development

**Location**: `client/`

**Features**:
- Interactive shell
- Command parsing
- HTTP client
- Pretty output

**Development**:
```bash
cd client
go mod tidy
go build -o atomos-cli .
go test ./...
```

## Testing

### 1. Core Tests

**Location**: `core/tests/`

**Test Categories**:
- IPC message integrity
- Syscall dispatcher routing
- Ring buffer operations
- Context switch state preservation
- Memory allocation/deallocation

**Running Tests**:
```bash
cd core
ctest --test-dir build
```

### 2. Service Tests

**Location**: `services/*/`

**Test Categories**:
- Unit tests for business logic
- gRPC handler tests
- ZeroMQ communication tests
- Metrics collection tests

**Running Tests**:
```bash
cd services/memory-manager
go test ./...
```

### 3. Integration Tests

**Location**: `tests/integration/`

**Test Categories**:
- End-to-end workflows
- Service communication
- API Gateway functionality
- CLI client operations

**Running Tests**:
```bash
make test
```

## Debugging

### 1. Core Debugging

**Tools**:
- GDB for C code
- NASM debugger for Assembly
- Valgrind for memory issues

**Debug Build**:
```bash
cd core
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
gdb ./build/atomos-core
```

### 2. Service Debugging

**Tools**:
- Go debugger (delve)
- Logging and tracing
- Prometheus metrics

**Debug Build**:
```bash
cd services/memory-manager
go build -gcflags="all=-N -l" -o memory-manager .
dlv exec ./memory-manager
```

### 3. Container Debugging

**Tools**:
- Docker logs
- Container inspection
- Network debugging

**Debug Commands**:
```bash
# View logs
docker-compose logs core
docker-compose logs memory-manager

# Inspect container
docker exec -it atomos-core /bin/bash

# Network debugging
docker network inspect atomos_atomos-net
```

## Adding New Services

### 1. Create Service Structure

```bash
mkdir services/new-service
cd services/new-service
```

### 2. Initialize Go Module

```bash
go mod init atomos/services/new-service
```

### 3. Implement Service

**Required Files**:
- `main.go` - Entry point
- `handler.go` - gRPC handlers
- `service.go` - Business logic
- `zmq_client.go` - ZeroMQ client
- `metrics.go` - Prometheus metrics
- `Dockerfile` - Container definition

### 4. Add to Docker Compose

```yaml
services:
  new-service:
    build:
      context: ../services/new-service
      dockerfile: Dockerfile
    container_name: atomos-new-service
    networks:
      - atomos-net
    environment:
      - CORE_ADDRESS=core:5555
      - PORT=50056
      - METRICS_PORT=8085
    ports:
      - "50056:50056"
      - "8085:8085"
    depends_on:
      - core
```

### 5. Update Gateway

Add gRPC client connection and REST endpoints for the new service.

## Performance Optimization

### 1. Core Optimization

**Assembly Optimization**:
- Use efficient register allocation
- Minimize memory accesses
- Optimize critical paths

**C Optimization**:
- Profile with gprof
- Use compiler optimizations
- Minimize system calls

### 2. Service Optimization

**Go Optimization**:
- Profile with pprof
- Use connection pooling
- Optimize serialization

**ZeroMQ Optimization**:
- Use appropriate patterns
- Optimize message sizes
- Connection reuse

### 3. Container Optimization

**Docker Optimization**:
- Multi-stage builds
- Minimal base images
- Resource limits

## Security Considerations

### 1. Container Security

- Use non-root users
- Minimal base images
- No privileged mode
- Resource limits

### 2. Network Security

- Internal Docker networks
- Service authentication
- Encrypted communication

### 3. Code Security

- Input validation
- Bounds checking
- Safe memory operations
- Error handling

## Monitoring and Observability

### 1. Metrics

**Core Metrics**:
- System health
- Process counts
- Memory usage
- Context switches

**Service Metrics**:
- Request rates
- Latency
- Error rates
- Resource usage

### 2. Logging

**Structured Logging**:
- JSON format
- Consistent fields
- Log levels
- Correlation IDs

### 3. Tracing

**Distributed Tracing**:
- Request correlation
- Service dependencies
- Performance analysis

## Troubleshooting

### 1. Common Issues

**Build Issues**:
- Missing dependencies
- Version conflicts
- Path issues

**Runtime Issues**:
- Port conflicts
- Network connectivity
- Resource limits

**Service Issues**:
- gRPC connection failures
- ZeroMQ communication errors
- Metrics collection problems

### 2. Debugging Steps

1. Check container logs
2. Verify network connectivity
3. Test individual components
4. Monitor resource usage
5. Check configuration

### 3. Recovery Procedures

**Service Restart**:
```bash
docker-compose restart service-name
```

**Full System Restart**:
```bash
make down
make up
```

**Clean Restart**:
```bash
make clean
make up
```

## Contributing

### 1. Code Style

**Assembly**:
- Use consistent indentation
- Comment complex operations
- Follow x86-64 conventions

**C**:
- Follow C99 standard
- Use consistent naming
- Add error checking

**Go**:
- Follow Go conventions
- Use gofmt
- Add tests

### 2. Testing Requirements

- Unit tests for all functions
- Integration tests for workflows
- Performance tests for critical paths
- Security tests for vulnerabilities

### 3. Documentation

- Update README files
- Add code comments
- Update architecture docs
- Include examples

## Release Process

### 1. Version Management

- Semantic versioning
- Changelog updates
- Tag releases
- Docker image tagging

### 2. Testing

- Full test suite
- Performance benchmarks
- Security scans
- Documentation review

### 3. Deployment

- Docker image builds
- Registry publishing
- Documentation updates
- Announcement
