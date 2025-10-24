# AtomOS Demo Workflow

## Overview

This document provides a comprehensive demo workflow for the AtomOS microkernel system, demonstrating all major features and capabilities.

## Prerequisites

- Docker and Docker Compose installed
- Go 1.22+ installed
- NASM and CMake installed
- Basic understanding of operating system concepts

## Demo Setup

### 1. Build and Start the System

```bash
# Clone the repository
git clone <repository-url>
cd AtomOS

# Build the system
make all

# Start all services
make up
```

### 2. Verify System Status

```bash
# Check all containers are running
docker-compose ps

# Check system health
curl http://localhost:8080/api/v1/system/status
```

Expected output:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "System status retrieved"
  },
  "data": {
    "system_health": "healthy",
    "uptime": "1m30s",
    "services": {
      "core": "running",
      "memory-manager": "running",
      "process-manager": "running",
      "io-manager": "running",
      "network-manager": "running",
      "logger": "running"
    }
  }
}
```

## Demo Scenarios

### Scenario 1: System Boot and Initialization

**Objective**: Demonstrate system boot process and service initialization.

**Steps**:

1. **Boot the System**:
```bash
curl -X POST http://localhost:8080/api/v1/system/boot \
  -H "Content-Type: application/json" \
  -d '{"initialize_services": true}'
```

2. **Verify Boot Status**:
```bash
curl http://localhost:8080/api/v1/system/status
```

3. **Check Service Health**:
```bash
# Check individual service metrics
curl http://localhost:8080/metrics
curl http://localhost:8081/metrics
curl http://localhost:8082/metrics
curl http://localhost:8083/metrics
curl http://localhost:8084/metrics
```

**Expected Results**:
- All services report healthy status
- Core microkernel is initialized
- ZeroMQ communication is established
- Prometheus metrics are being collected

### Scenario 2: Process Management

**Objective**: Demonstrate process creation, management, and lifecycle.

**Steps**:

1. **Create Multiple Processes**:
```bash
# Create a calculator process
curl -X POST http://localhost:8080/api/v1/process/start \
  -H "Content-Type: application/json" \
  -d '{"name": "calculator", "priority": 10, "executable_path": "/bin/calc"}'

# Create a text editor process
curl -X POST http://localhost:8080/api/v1/process/start \
  -H "Content-Type: application/json" \
  -d '{"name": "editor", "priority": 5, "executable_path": "/bin/nano"}'

# Create a system monitor process
curl -X POST http://localhost:8080/api/v1/process/start \
  -H "Content-Type: application/json" \
  -d '{"name": "monitor", "priority": 15, "executable_path": "/bin/htop"}'
```

2. **List All Processes**:
```bash
curl http://localhost:8080/api/v1/processes
```

3. **Get Process Information**:
```bash
# Get information about a specific process
curl http://localhost:8080/api/v1/process/1
```

4. **Suspend and Resume Process**:
```bash
# Suspend a process
curl -X POST http://localhost:8080/api/v1/process/1/suspend

# Resume the process
curl -X POST http://localhost:8080/api/v1/process/1/resume
```

5. **Terminate Process**:
```bash
# Terminate a process
curl -X DELETE http://localhost:8080/api/v1/process/2
```

**Expected Results**:
- Processes are created with unique PIDs
- Process states are properly managed
- Process information is accurately tracked
- Process lifecycle operations work correctly

### Scenario 3: Memory Management

**Objective**: Demonstrate memory allocation, deallocation, and tracking.

**Steps**:

1. **Allocate Memory for Processes**:
```bash
# Allocate memory for process 1
curl -X POST http://localhost:8080/api/v1/memory/alloc \
  -H "Content-Type: application/json" \
  -d '{"size": 4096, "process_id": 1}'

# Allocate more memory for process 1
curl -X POST http://localhost:8080/api/v1/memory/alloc \
  -H "Content-Type: application/json" \
  -d '{"size": 8192, "process_id": 1}'

# Allocate memory for process 3
curl -X POST http://localhost:8080/api/v1/memory/alloc \
  -H "Content-Type: application/json" \
  -d '{"size": 2048, "process_id": 3}'
```

2. **Get Memory Statistics**:
```bash
curl http://localhost:8080/api/v1/memory/stats
```

3. **Free Memory**:
```bash
# Free memory at a specific address
curl -X DELETE http://localhost:8080/api/v1/memory/0x1000 \
  -H "Content-Type: application/json" \
  -d '{"process_id": 1}'
```

4. **Check Memory Usage**:
```bash
curl http://localhost:8080/api/v1/memory/stats
```

**Expected Results**:
- Memory is allocated in 4KB pages
- Memory statistics are accurately tracked
- Memory can be freed and reused
- Memory usage is properly attributed to processes

### Scenario 4: File System Operations

**Objective**: Demonstrate virtual filesystem operations.

**Steps**:

1. **Create Directory Structure**:
```bash
# Create a home directory
curl -X POST http://localhost:8080/api/v1/file/create \
  -H "Content-Type: application/json" \
  -d '{"path": "/home/user", "data": "", "is_directory": true, "process_id": 1}'

# Create a documents directory
curl -X POST http://localhost:8080/api/v1/file/create \
  -H "Content-Type: application/json" \
  -d '{"path": "/home/user/documents", "data": "", "is_directory": true, "process_id": 1}'
```

2. **Create Files**:
```bash
# Create a text file
curl -X POST http://localhost:8080/api/v1/file/create \
  -H "Content-Type: application/json" \
  -d '{"path": "/home/user/documents/readme.txt", "data": "Welcome to AtomOS!\nThis is a demo file.", "process_id": 1}'

# Create a configuration file
curl -X POST http://localhost:8080/api/v1/file/create \
  -H "Content-Type: application/json" \
  -d '{"path": "/home/user/.config", "data": "theme=dark\nlanguage=en", "process_id": 1}'
```

3. **Read Files**:
```bash
# Read the text file
curl http://localhost:8080/api/v1/file/home/user/documents/readme.txt

# Read the configuration file
curl http://localhost:8080/api/v1/file/home/user/.config
```

4. **Write to Files**:
```bash
# Append to a file
curl -X PUT http://localhost:8080/api/v1/file/home/user/documents/readme.txt \
  -H "Content-Type: application/json" \
  -d '{"data": "\n\nUpdated content!", "offset": -1}'
```

5. **List Files**:
```bash
# List files in a directory
curl "http://localhost:8080/api/v1/files?directory_path=/home/user/documents"

# List files recursively
curl "http://localhost:8080/api/v1/files?directory_path=/home/user&recursive=true"
```

6. **Delete Files**:
```bash
# Delete a file
curl -X DELETE http://localhost:8080/api/v1/file/home/user/.config \
  -H "Content-Type: application/json" \
  -d '{"process_id": 1}'
```

**Expected Results**:
- Directory structure is created correctly
- Files can be created, read, and written
- File permissions are respected
- Directory listing works properly
- Files can be deleted safely

### Scenario 5: Network Operations

**Objective**: Demonstrate virtual network operations.

**Steps**:

1. **Create Network Sockets**:
```bash
# Create a TCP socket
curl -X POST http://localhost:8080/api/v1/network/socket \
  -H "Content-Type: application/json" \
  -d '{"type": "TCP", "process_id": 1}'

# Create a UDP socket
curl -X POST http://localhost:8080/api/v1/network/socket \
  -H "Content-Type: application/json" \
  -d '{"type": "UDP", "process_id": 3}'
```

2. **Bind Sockets**:
```bash
# Bind TCP socket to address
curl -X POST http://localhost:8080/api/v1/network/bind \
  -H "Content-Type: application/json" \
  -d '{"socket_id": 1, "address": {"ip": "127.0.0.1", "port": 8080}}'

# Bind UDP socket to address
curl -X POST http://localhost:8080/api/v1/network/bind \
  -H "Content-Type: application/json" \
  -d '{"socket_id": 2, "address": {"ip": "127.0.0.1", "port": 8081}}'
```

3. **Listen on Socket**:
```bash
# Start listening on TCP socket
curl -X POST http://localhost:8080/api/v1/network/listen \
  -H "Content-Type: application/json" \
  -d '{"socket_id": 1, "backlog": 10}'
```

4. **Connect Sockets**:
```bash
# Connect TCP socket
curl -X POST http://localhost:8080/api/v1/network/connect \
  -H "Content-Type: application/json" \
  -d '{"socket_id": 1, "address": {"ip": "127.0.0.1", "port": 8080}}'
```

5. **Send and Receive Data**:
```bash
# Send data through TCP socket
curl -X POST http://localhost:8080/api/v1/network/send \
  -H "Content-Type: application/json" \
  -d '{"socket_id": 1, "data": "Hello, Network!"}'

# Receive data from socket
curl -X POST http://localhost:8080/api/v1/network/receive \
  -H "Content-Type: application/json" \
  -d '{"socket_id": 1, "max_size": 1024}'
```

6. **List Sockets**:
```bash
# List all sockets
curl http://localhost:8080/api/v1/network/sockets

# List sockets for a specific process
curl "http://localhost:8080/api/v1/network/sockets?process_id=1"
```

7. **Close Sockets**:
```bash
# Close TCP socket
curl -X DELETE http://localhost:8080/api/v1/network/socket/1

# Close UDP socket
curl -X DELETE http://localhost:8080/api/v1/network/socket/2
```

**Expected Results**:
- Sockets are created with unique IDs
- Socket binding and listening work correctly
- Data can be sent and received
- Socket states are properly managed
- Sockets can be closed safely

### Scenario 6: Logging and Monitoring

**Objective**: Demonstrate centralized logging and system monitoring.

**Steps**:

1. **View System Logs**:
```bash
# Get recent logs
curl http://localhost:8080/api/v1/logs

# Get logs for a specific service
curl "http://localhost:8080/api/v1/logs?service=process-manager"

# Get logs for a specific process
curl "http://localhost:8080/api/v1/logs?process_id=1"

# Get error logs only
curl "http://localhost:8080/api/v1/logs?level=ERROR"
```

2. **Stream Real-time Logs**:
```bash
# Stream logs in real-time
curl -N http://localhost:8080/api/v1/logs/stream
```

3. **Access Monitoring Dashboards**:
```bash
# Open Grafana dashboard
open http://localhost:3000

# Open Prometheus metrics
open http://localhost:9090
```

4. **Check Service Metrics**:
```bash
# Check memory manager metrics
curl http://localhost:8080/metrics

# Check process manager metrics
curl http://localhost:8081/metrics

# Check I/O manager metrics
curl http://localhost:8082/metrics

# Check network manager metrics
curl http://localhost:8083/metrics

# Check logger metrics
curl http://localhost:8084/metrics
```

**Expected Results**:
- Logs are properly structured and timestamped
- Log filtering works correctly
- Real-time log streaming functions
- Monitoring dashboards show live data
- Metrics are collected and exposed

### Scenario 7: CLI Client Usage

**Objective**: Demonstrate the interactive CLI client.

**Steps**:

1. **Start CLI Client**:
```bash
./client/bin/atomos-cli
```

2. **Use CLI Commands**:
```bash
# Boot the system
atomos> sys boot

# Create a process
atomos> process start --name "demo" --priority 10

# List processes
atomos> process list

# Allocate memory
atomos> memory alloc --size 4096

# Create a file
atomos> file create /home/user/demo.txt "Hello from CLI!"

# Read the file
atomos> file read /home/user/demo.txt

# Get system status
atomos> sys status

# View logs
atomos> logs --service process-manager --level info

# Monitor system
atomos> monitor
```

**Expected Results**:
- CLI provides interactive shell
- Commands execute successfully
- Output is properly formatted
- Error handling works correctly
- Help system is available

### Scenario 8: Performance Testing

**Objective**: Demonstrate system performance and scalability.

**Steps**:

1. **Create Many Processes**:
```bash
# Create 100 processes
for i in {1..100}; do
  curl -X POST http://localhost:8080/api/v1/process/start \
    -H "Content-Type: application/json" \
    -d "{\"name\": \"worker-$i\", \"priority\": $((i % 10 + 1))}"
done
```

2. **Allocate Memory Intensively**:
```bash
# Allocate memory for each process
for i in {1..100}; do
  curl -X POST http://localhost:8080/api/v1/memory/alloc \
    -H "Content-Type: application/json" \
    -d "{\"size\": 4096, \"process_id\": $i}"
done
```

3. **Perform I/O Operations**:
```bash
# Create many files
for i in {1..1000}; do
  curl -X POST http://localhost:8080/api/v1/file/create \
    -H "Content-Type: application/json" \
    -d "{\"path\": \"/tmp/file-$i.txt\", \"data\": \"Content $i\", \"process_id\": 1}"
done
```

4. **Monitor Performance**:
```bash
# Check system metrics
curl http://localhost:8080/api/v1/system/status

# View performance graphs in Grafana
open http://localhost:3000
```

**Expected Results**:
- System handles high load gracefully
- Performance metrics show system behavior
- No memory leaks or resource exhaustion
- All operations complete successfully

## Demo Cleanup

### 1. Stop the System

```bash
# Stop all services
make down

# Clean up volumes
make clean
```

### 2. Verify Cleanup

```bash
# Check no containers are running
docker ps

# Check no volumes remain
docker volume ls
```

## Demo Troubleshooting

### Common Issues

1. **Services Not Starting**:
   - Check Docker is running
   - Verify ports are available
   - Check container logs

2. **API Requests Failing**:
   - Verify gateway is running
   - Check service dependencies
   - Verify network connectivity

3. **Performance Issues**:
   - Check system resources
   - Monitor container resource usage
   - Adjust resource limits

### Debug Commands

```bash
# Check container logs
docker-compose logs core
docker-compose logs memory-manager

# Check container status
docker-compose ps

# Check network connectivity
docker network inspect atomos_atomos-net

# Check resource usage
docker stats
```

## Demo Success Criteria

The demo is successful when:

1. ✅ All services start and report healthy status
2. ✅ Processes can be created, managed, and terminated
3. ✅ Memory can be allocated and freed correctly
4. ✅ File system operations work properly
5. ✅ Network operations function correctly
6. ✅ Logging and monitoring are operational
7. ✅ CLI client provides interactive experience
8. ✅ System handles performance testing
9. ✅ All components communicate properly
10. ✅ No system crashes or errors occur

## Next Steps

After completing the demo:

1. **Explore the Code**: Review the implementation details
2. **Modify Components**: Try adding new features
3. **Extend Services**: Create additional microservices
4. **Customize Monitoring**: Add new metrics and dashboards
5. **Scale the System**: Test with more containers
6. **Learn More**: Study operating system concepts
7. **Contribute**: Submit improvements and fixes

## Conclusion

The AtomOS demo demonstrates a complete microkernel simulation environment that combines low-level systems programming with modern microservice architecture. The system provides a safe, educational platform for learning about operating system concepts while showcasing advanced distributed systems design.
