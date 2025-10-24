# AtomOS API Reference

## Overview

AtomOS provides a comprehensive REST API for interacting with the microkernel system. All API endpoints are accessible through the API Gateway at `http://localhost:8080`.

## Base URL

```
http://localhost:8080/api/v1
```

## Authentication

Currently, no authentication is required for API access. In production environments, consider implementing API key or JWT-based authentication.

## Response Format

All API responses follow a consistent format:

```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Operation completed successfully"
  },
  "data": {
    // Response data
  }
}
```

## Status Codes

- `SUCCESS`: Operation completed successfully
- `ERROR`: General error occurred
- `NOT_FOUND`: Resource not found
- `INVALID_ARGUMENT`: Invalid request parameters
- `PERMISSION_DENIED`: Insufficient permissions
- `RESOURCE_EXHAUSTED`: System resource limits exceeded
- `ALREADY_EXISTS`: Resource already exists

## System Operations

### Boot System

Initialize the AtomOS system.

**Endpoint**: `POST /system/boot`

**Request**:
```json
{
  "initialize_services": true
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "System booted successfully"
  },
  "data": {
    "boot_time": "2024-01-01T00:00:00Z",
    "services_initialized": [
      "core",
      "memory-manager",
      "process-manager",
      "io-manager",
      "network-manager",
      "logger"
    ]
  }
}
```

### Get System Status

Get the current system status.

**Endpoint**: `GET /system/status`

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "System status retrieved"
  },
  "data": {
    "system_health": "healthy",
    "uptime": "1h30m45s",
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

## Process Management

### Create Process

Create a new process.

**Endpoint**: `POST /process/start`

**Request**:
```json
{
  "name": "calculator",
  "priority": 10,
  "executable_path": "/bin/calc",
  "arguments": ["--mode", "scientific"]
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Process created successfully"
  },
  "data": {
    "process_id": 123,
    "name": "calculator",
    "state": "RUNNING",
    "priority": 10,
    "created_at": "2024-01-01T00:00:00Z",
    "last_run": "2024-01-01T00:00:00Z",
    "memory_usage": 1024
  }
}
```

### Get Process Information

Get information about a specific process.

**Endpoint**: `GET /process/{id}`

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Process information retrieved"
  },
  "data": {
    "process_id": 123,
    "name": "calculator",
    "state": "RUNNING",
    "priority": 10,
    "created_at": "2024-01-01T00:00:00Z",
    "last_run": "2024-01-01T00:00:00Z",
    "memory_usage": 1024
  }
}
```

### List Processes

Get a list of all processes.

**Endpoint**: `GET /processes`

**Query Parameters**:
- `state` (optional): Filter by process state (RUNNING, BLOCKED, TERMINATED, SUSPENDED)

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Processes listed successfully"
  },
  "data": {
    "processes": [
      {
        "process_id": 123,
        "name": "calculator",
        "state": "RUNNING",
        "priority": 10,
        "created_at": "2024-01-01T00:00:00Z",
        "last_run": "2024-01-01T00:00:00Z",
        "memory_usage": 1024
      }
    ]
  }
}
```

### Kill Process

Terminate a process.

**Endpoint**: `DELETE /process/{id}`

**Request**:
```json
{
  "signal": 15
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Process terminated successfully"
  }
}
```

## Memory Management

### Allocate Memory

Allocate memory for a process.

**Endpoint**: `POST /memory/alloc`

**Request**:
```json
{
  "size": 4096,
  "process_id": 123
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Memory allocated successfully"
  },
  "data": {
    "address": "0x1000",
    "size": 4096
  }
}
```

### Free Memory

Free allocated memory.

**Endpoint**: `DELETE /memory/{address}`

**Request**:
```json
{
  "process_id": 123
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Memory freed successfully"
  }
}
```

### Get Memory Statistics

Get memory usage statistics.

**Endpoint**: `GET /memory/stats`

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Memory statistics retrieved"
  },
  "data": {
    "total_pages": 1024,
    "allocated_pages": 256,
    "free_pages": 768,
    "page_size": 4096,
    "total_bytes": 4194304,
    "allocated_bytes": 1048576,
    "free_bytes": 3145728
  }
}
```

## File System Operations

### Create File

Create a new file in the virtual filesystem.

**Endpoint**: `POST /file/create`

**Request**:
```json
{
  "path": "/home/user/document.txt",
  "data": "Hello, AtomOS!",
  "permissions": {
    "owner_read": true,
    "owner_write": true,
    "owner_execute": false,
    "group_read": true,
    "group_write": false,
    "group_execute": false,
    "other_read": true,
    "other_write": false,
    "other_execute": false
  },
  "process_id": 123
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "File created successfully"
  },
  "data": {
    "path": "/home/user/document.txt",
    "is_directory": false,
    "size": 14,
    "created_at": "2024-01-01T00:00:00Z",
    "modified_at": "2024-01-01T00:00:00Z",
    "permissions": {
      "owner_read": true,
      "owner_write": true,
      "owner_execute": false,
      "group_read": true,
      "group_write": false,
      "group_execute": false,
      "other_read": true,
      "other_write": false,
      "other_execute": false
    },
    "owner": "user",
    "group": "users"
  }
}
```

### Read File

Read the contents of a file.

**Endpoint**: `GET /file/{path}`

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "File read successfully"
  },
  "data": "Hello, AtomOS!"
}
```

### Write File

Write data to a file.

**Endpoint**: `PUT /file/{path}`

**Request**:
```json
{
  "data": "Updated content",
  "offset": 0
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "File written successfully"
  },
  "data": {
    "bytes_written": 15
  }
}
```

### Delete File

Delete a file.

**Endpoint**: `DELETE /file/{path}`

**Request**:
```json
{
  "process_id": 123
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "File deleted successfully"
  }
}
```

### List Files

List files in a directory.

**Endpoint**: `GET /files`

**Query Parameters**:
- `directory_path`: Directory path to list
- `recursive` (optional): List files recursively (default: false)

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Files listed successfully"
  },
  "data": {
    "files": [
      {
        "path": "/home/user/document.txt",
        "is_directory": false,
        "size": 14,
        "created_at": "2024-01-01T00:00:00Z",
        "modified_at": "2024-01-01T00:00:00Z",
        "permissions": {
          "owner_read": true,
          "owner_write": true,
          "owner_execute": false
        },
        "owner": "user",
        "group": "users"
      }
    ]
  }
}
```

## Network Operations

### Create Socket

Create a new network socket.

**Endpoint**: `POST /network/socket`

**Request**:
```json
{
  "type": "TCP",
  "process_id": 123
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Socket created successfully"
  },
  "data": {
    "socket_id": 456
  }
}
```

### Bind Socket

Bind a socket to an address.

**Endpoint**: `POST /network/bind`

**Request**:
```json
{
  "socket_id": 456,
  "address": {
    "ip": "127.0.0.1",
    "port": 8080
  }
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Socket bound successfully"
  }
}
```

### Listen Socket

Start listening on a socket.

**Endpoint**: `POST /network/listen`

**Request**:
```json
{
  "socket_id": 456,
  "backlog": 10
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Socket listening successfully"
  }
}
```

### Connect Socket

Connect a socket to an address.

**Endpoint**: `POST /network/connect`

**Request**:
```json
{
  "socket_id": 456,
  "address": {
    "ip": "127.0.0.1",
    "port": 8080
  }
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Socket connected successfully"
  }
}
```

### Send Data

Send data through a socket.

**Endpoint**: `POST /network/send`

**Request**:
```json
{
  "socket_id": 456,
  "data": "Hello, World!"
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Data sent successfully"
  },
  "data": {
    "bytes_sent": 13
  }
}
```

### Receive Data

Receive data from a socket.

**Endpoint**: `POST /network/receive`

**Request**:
```json
{
  "socket_id": 456,
  "max_size": 1024
}
```

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Data received successfully"
  },
  "data": {
    "data": "Hello, World!",
    "bytes_received": 13
  }
}
```

### Close Socket

Close a socket.

**Endpoint**: `DELETE /network/socket/{id}`

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Socket closed successfully"
  }
}
```

### List Sockets

List all sockets for a process.

**Endpoint**: `GET /network/sockets`

**Query Parameters**:
- `process_id` (optional): Filter by process ID

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Sockets listed successfully"
  },
  "data": {
    "sockets": [
      {
        "socket_id": 456,
        "type": "TCP",
        "state": "ESTABLISHED",
        "local_address": {
          "ip": "127.0.0.1",
          "port": 8080
        },
        "remote_address": {
          "ip": "127.0.0.1",
          "port": 8081
        },
        "owner_process": 123
      }
    ]
  }
}
```

## Logging Operations

### Get Logs

Retrieve system logs.

**Endpoint**: `GET /logs`

**Query Parameters**:
- `level` (optional): Filter by log level (DEBUG, INFO, WARN, ERROR, FATAL)
- `service` (optional): Filter by service name
- `process_id` (optional): Filter by process ID
- `limit` (optional): Maximum number of logs to return (default: 100)
- `since` (optional): Filter logs since timestamp

**Response**:
```json
{
  "status": {
    "code": "SUCCESS",
    "message": "Logs retrieved successfully"
  },
  "data": {
    "logs": [
      {
        "timestamp": "2024-01-01T00:00:00Z",
        "level": "INFO",
        "service": "process-manager",
        "message": "Process created successfully",
        "fields": {
          "process_id": "123",
          "process_name": "calculator"
        },
        "process_id": 123
      }
    ]
  }
}
```

### Stream Logs

Stream real-time logs.

**Endpoint**: `GET /logs/stream`

**Query Parameters**:
- `level` (optional): Filter by log level
- `service` (optional): Filter by service name
- `process_id` (optional): Filter by process ID

**Response**: Server-Sent Events (SSE) stream

```
data: {"timestamp":"2024-01-01T00:00:00Z","level":"INFO","service":"process-manager","message":"Process created","fields":{"process_id":"123"},"process_id":123}

data: {"timestamp":"2024-01-01T00:00:01Z","level":"INFO","service":"memory-manager","message":"Memory allocated","fields":{"address":"0x1000","size":"4096"},"process_id":123}
```

## Error Handling

### Error Response Format

```json
{
  "status": {
    "code": "ERROR",
    "message": "Detailed error message"
  },
  "error": {
    "type": "VALIDATION_ERROR",
    "details": "Additional error details",
    "timestamp": "2024-01-01T00:00:00Z"
  }
}
```

### Common Error Types

- `VALIDATION_ERROR`: Invalid request parameters
- `NOT_FOUND`: Resource not found
- `PERMISSION_DENIED`: Insufficient permissions
- `RESOURCE_EXHAUSTED`: System resource limits exceeded
- `SERVICE_UNAVAILABLE`: Service temporarily unavailable
- `INTERNAL_ERROR`: Internal system error

### HTTP Status Codes

- `200 OK`: Request successful
- `201 Created`: Resource created successfully
- `400 Bad Request`: Invalid request
- `404 Not Found`: Resource not found
- `500 Internal Server Error`: Internal system error

## Rate Limiting

API requests are rate-limited to prevent abuse:

- **Default**: 100 requests per minute per IP
- **Burst**: 200 requests per minute
- **Reset**: Every minute

Rate limit headers:
```
X-RateLimit-Limit: 100
X-RateLimit-Remaining: 95
X-RateLimit-Reset: 1640995200
```

## Examples

### Complete Workflow Example

```bash
# 1. Boot the system
curl -X POST http://localhost:8080/api/v1/system/boot \
  -H "Content-Type: application/json" \
  -d '{"initialize_services": true}'

# 2. Create a process
curl -X POST http://localhost:8080/api/v1/process/start \
  -H "Content-Type: application/json" \
  -d '{"name": "calculator", "priority": 10}'

# 3. Allocate memory
curl -X POST http://localhost:8080/api/v1/memory/alloc \
  -H "Content-Type: application/json" \
  -d '{"size": 4096, "process_id": 123}'

# 4. Create a file
curl -X POST http://localhost:8080/api/v1/file/create \
  -H "Content-Type: application/json" \
  -d '{"path": "/home/user/test.txt", "data": "Hello, AtomOS!", "process_id": 123}'

# 5. Read the file
curl http://localhost:8080/api/v1/file/home/user/test.txt

# 6. Get system status
curl http://localhost:8080/api/v1/system/status
```

## SDK and Libraries

### Go Client Library

```go
package main

import (
    "fmt"
    "github.com/atomos/client-go"
)

func main() {
    client := atomos.NewClient("http://localhost:8080")
    
    // Boot system
    err := client.System.Boot()
    if err != nil {
        panic(err)
    }
    
    // Create process
    process, err := client.Process.Create("calculator", 10)
    if err != nil {
        panic(err)
    }
    
    fmt.Printf("Created process: %+v\n", process)
}
```

### Python Client Library

```python
import atomos

client = atomos.Client("http://localhost:8080")

# Boot system
client.system.boot()

# Create process
process = client.process.create("calculator", priority=10)
print(f"Created process: {process}")

# Allocate memory
memory = client.memory.alloc(4096, process.id)
print(f"Allocated memory: {memory}")
```

## OpenAPI Specification

The complete OpenAPI 3.0 specification is available at:

```
http://localhost:8080/api/docs
```

This provides interactive API documentation and testing capabilities.
