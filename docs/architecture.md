# AtomOS Architecture

## Overview

AtomOS is a hybrid microkernel simulation environment that demonstrates modular low-level operations written in Assembly and C/C++, managed and orchestrated via Go-based microservices.

## System Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                        AtomOS System                           │
├─────────────────────────────────────────────────────────────────┤
│  CLI Client  │  API Gateway  │  Grafana  │  Prometheus        │
├─────────────────────────────────────────────────────────────────┤
│                    Go Microservices                            │
│  Memory      │  Process      │  I/O       │  Network  │ Logger │
│  Manager     │  Manager      │  Manager   │  Manager  │        │
├─────────────────────────────────────────────────────────────────┤
│                    Core Microkernel                             │
│  Assembly (x86-64) + C + ZeroMQ + IPC Ring Buffer            │
├─────────────────────────────────────────────────────────────────┤
│                    Docker Containers                           │
│  Isolated, Safe Execution Environment                         │
└─────────────────────────────────────────────────────────────────┘
```

## Core Components

### 1. Core Microkernel (Assembly + C)

**Location**: `core/`

**Components**:
- **Bootstrap** (`src/boot/bootstrap.asm`): Safe initialization routine
- **Context Switch** (`src/context/switch.asm`): Process context switching
- **Syscall Entry** (`src/syscall/syscall_entry.asm`): System call handling
- **IPC Ring Buffer** (`src/ipc/ring_buffer.asm`): Inter-process communication
- **IPC Manager** (`src/ipc/ipc_manager.c`): ZeroMQ communication
- **Syscall Dispatcher** (`src/syscall/dispatcher.c`): System call routing
- **Scheduler** (`src/context/scheduler.c`): Process scheduling
- **Safe Memory** (`src/common/safe_memory.c`): Memory management

**Safety Features**:
- No direct hardware access
- Simulated memory operations
- Virtual interrupt handling
- Safe execution in Docker containers

### 2. Go Microservices

**Location**: `services/`

#### Memory Manager (`services/memory-manager/`)
- Virtual address space simulation
- Page allocation (4KB pages)
- Memory usage tracking
- gRPC server on port 50051
- Metrics on port 8080

#### Process Manager (`services/process-manager/`)
- Process table management
- Process lifecycle (create, suspend, resume, kill)
- Priority-based scheduling
- gRPC server on port 50052
- Metrics on port 8081

#### I/O Manager (`services/io-manager/`)
- Virtual filesystem with directory hierarchy
- File operations (create, read, write, delete)
- Permission system
- gRPC server on port 50053
- Metrics on port 8082

#### Network Manager (`services/network-manager/`)
- Simulated TCP/IP stack
- Virtual socket management
- Connection state machine
- gRPC server on port 50054
- Metrics on port 8083

#### Logger Service (`services/logger/`)
- Centralized logging
- Structured JSON logs
- Log streaming
- gRPC server on port 50055
- Metrics on port 8084

### 3. API Gateway

**Location**: `gateway/`

**Features**:
- REST API endpoints
- gRPC client connections to services
- Request routing and validation
- OpenAPI documentation
- Port 8080

**Endpoints**:
```
POST   /api/v1/system/boot
POST   /api/v1/process/start
GET    /api/v1/process/:id
DELETE /api/v1/process/:id
GET    /api/v1/processes
POST   /api/v1/memory/alloc
DELETE /api/v1/memory/:address
GET    /api/v1/memory/stats
POST   /api/v1/file/create
GET    /api/v1/file/:path
PUT    /api/v1/file/:path
DELETE /api/v1/file/:path
GET    /api/v1/files
GET    /api/v1/logs
```

### 4. CLI Client

**Location**: `client/`

**Features**:
- Interactive shell
- Command-line interface
- HTTP client for API calls
- Pretty formatted output

**Commands**:
```
atomos> sys boot
atomos> process start --name calc --priority 10
atomos> process list
atomos> memory alloc --size 256
atomos> file create /home/user/test.txt "Hello AtomOS"
atomos> file read /home/user/test.txt
atomos> logs --service process-manager --level info
atomos> monitor
```

## Communication Architecture

### 1. Core-to-Service Communication

**Protocol**: ZeroMQ
**Pattern**: REQ/REP for synchronous, PUB/SUB for asynchronous
**Ports**: 5555 (REP), 5556 (PUB)

**Message Format**:
```json
{
  "type": "syscall_request",
  "timestamp": 1234567890,
  "data": {
    "syscall_id": 1,
    "process_id": 100,
    "args": [1, 2, 3, 4, 5, 6]
  }
}
```

### 2. Service-to-Service Communication

**Protocol**: gRPC
**Features**: Type-safe, versioned APIs
**Ports**: 50051-50055

### 3. Client-to-System Communication

**Protocol**: HTTP REST
**Gateway**: Port 8080
**Features**: JSON request/response

## Data Flow

### Process Creation Flow

```
1. CLI Client → API Gateway (HTTP)
2. API Gateway → Process Manager (gRPC)
3. Process Manager → Core (ZeroMQ)
4. Core → Process Manager (ZeroMQ)
5. Process Manager → API Gateway (gRPC)
6. API Gateway → CLI Client (HTTP)
```

### Memory Allocation Flow

```
1. CLI Client → API Gateway (HTTP)
2. API Gateway → Memory Manager (gRPC)
3. Memory Manager → Core (ZeroMQ)
4. Core → Memory Manager (ZeroMQ)
5. Memory Manager → API Gateway (gRPC)
6. API Gateway → CLI Client (HTTP)
```

## Safety Guarantees

### 1. Container Isolation
- All components run in Docker containers
- No privileged access
- Network isolation via Docker networks

### 2. Memory Safety
- Simulated memory operations
- No direct hardware access
- Bounds checking and validation

### 3. Process Safety
- Virtual process management
- No real process creation
- Simulated context switching

### 4. I/O Safety
- Virtual filesystem
- No real file system access
- Simulated network operations

## Monitoring and Observability

### 1. Prometheus Metrics

**Core Metrics**:
- System health status
- Process counts and states
- Memory usage and allocation
- Context switch rates
- I/O operations

**Service Metrics**:
- gRPC request rates and latencies
- ZeroMQ message counts
- Error rates and types
- Resource utilization

### 2. Grafana Dashboards

**System Overview**:
- Health status across all services
- Active process count
- Memory usage trends
- Process state distribution
- Context switch rates

**Service-Specific Dashboards**:
- Memory Manager: allocation rates, fragmentation
- Process Manager: lifecycle events, scheduling
- I/O Manager: throughput, file operations
- Network Manager: connection states, packet flow

## Deployment Architecture

### Docker Compose Services

```yaml
services:
  core:              # Assembly + C microkernel
  memory-manager:    # Memory management service
  process-manager:   # Process management service
  io-manager:        # I/O management service
  network-manager:   # Network management service
  logger:            # Logging service
  gateway:           # API Gateway
  prometheus:        # Metrics collection
  grafana:           # Monitoring dashboards
  client:            # CLI client
```

### Network Configuration

**Network**: `atomos-net` (172.20.0.0/16)
**Ports**:
- Core: 5555, 5556
- Services: 50051-50055, 8080-8084
- Gateway: 8080
- Prometheus: 9090
- Grafana: 3000

## Development Workflow

### 1. Build Process

```bash
# Generate gRPC code
make proto

# Build core (Assembly + C)
make core

# Build services (Go)
make services

# Build Docker images
make docker
```

### 2. Testing

```bash
# Run core tests
make test

# Run service tests
cd services/memory-manager && go test ./...
```

### 3. Deployment

```bash
# Start system
make up

# Access services
curl http://localhost:8080/api/v1/system/boot
./client/bin/atomos-cli
```

## Security Considerations

### 1. Container Security
- Non-root users in containers
- Minimal base images
- No privileged mode

### 2. Network Security
- Internal Docker networks
- No external network access for core
- Service-to-service authentication

### 3. Data Security
- No persistent sensitive data
- In-memory only storage
- Secure communication protocols

## Performance Characteristics

### 1. Latency
- Core operations: < 1ms
- Service communication: < 10ms
- API requests: < 100ms

### 2. Throughput
- Process creation: 1000+ ops/sec
- Memory allocation: 10000+ ops/sec
- I/O operations: 5000+ ops/sec

### 3. Resource Usage
- Core: < 50MB RAM
- Services: < 100MB RAM each
- Total system: < 1GB RAM

## Future Enhancements

### 1. Scalability
- Horizontal service scaling
- Load balancing
- Service mesh integration

### 2. Features
- Real-time monitoring
- Advanced scheduling algorithms
- Distributed file system
- Network protocol simulation

### 3. Security
- Service authentication
- Encryption in transit
- Audit logging
- Compliance frameworks
