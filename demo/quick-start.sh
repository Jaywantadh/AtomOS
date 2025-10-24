#!/bin/bash

# AtomOS Quick Start Demo Script
# This script demonstrates the complete AtomOS system

set -e

echo "🚀 AtomOS Quick Start Demo"
echo "=========================="

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${GREEN}[INFO]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARN]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

print_step() {
    echo -e "${BLUE}[STEP]${NC} $1"
}

# Check prerequisites
check_prerequisites() {
    print_step "Checking prerequisites..."
    
    if ! command -v docker &> /dev/null; then
        print_error "Docker is not installed. Please install Docker first."
        exit 1
    fi
    
    if ! command -v docker-compose &> /dev/null; then
        print_error "Docker Compose is not installed. Please install Docker Compose first."
        exit 1
    fi
    
    if ! command -v go &> /dev/null; then
        print_error "Go is not installed. Please install Go 1.22+ first."
        exit 1
    fi
    
    print_status "Prerequisites check passed!"
}

# Build the system
build_system() {
    print_step "Building AtomOS system..."
    
    # Generate protocol buffers
    print_status "Generating gRPC code..."
    make proto
    
    # Build core
    print_status "Building core microkernel..."
    make core
    
    # Build services
    print_status "Building Go services..."
    make services
    
    # Build Docker images
    print_status "Building Docker images..."
    make docker
    
    print_status "Build completed successfully!"
}

# Start the system
start_system() {
    print_step "Starting AtomOS system..."
    
    # Start all services
    docker-compose -f infra/docker-compose.yml up -d
    
    # Wait for services to be ready
    print_status "Waiting for services to start..."
    sleep 30
    
    # Check service health
    print_status "Checking service health..."
    
    # Check if gateway is responding
    for i in {1..30}; do
        if curl -s http://localhost:8080/api/v1/system/status > /dev/null 2>&1; then
            print_status "Gateway is responding!"
            break
        fi
        if [ $i -eq 30 ]; then
            print_error "Gateway is not responding after 30 seconds"
            exit 1
        fi
        sleep 1
    done
    
    print_status "System started successfully!"
}

# Demo system boot
demo_boot() {
    print_step "Demonstrating system boot..."
    
    # Boot the system
    print_status "Booting AtomOS system..."
    curl -s -X POST http://localhost:8080/api/v1/system/boot \
        -H "Content-Type: application/json" \
        -d '{"initialize_services": true}' > /dev/null
    
    # Check system status
    print_status "Checking system status..."
    curl -s http://localhost:8080/api/v1/system/status | jq '.'
    
    print_status "System boot completed!"
}

# Demo process management
demo_processes() {
    print_step "Demonstrating process management..."
    
    # Create processes
    print_status "Creating processes..."
    curl -s -X POST http://localhost:8080/api/v1/process/start \
        -H "Content-Type: application/json" \
        -d '{"name": "calculator", "priority": 10}' > /dev/null
    
    curl -s -X POST http://localhost:8080/api/v1/process/start \
        -H "Content-Type: application/json" \
        -d '{"name": "editor", "priority": 5}' > /dev/null
    
    curl -s -X POST http://localhost:8080/api/v1/process/start \
        -H "Content-Type: application/json" \
        -d '{"name": "monitor", "priority": 15}' > /dev/null
    
    # List processes
    print_status "Listing processes..."
    curl -s http://localhost:8080/api/v1/processes | jq '.'
    
    print_status "Process management demo completed!"
}

# Demo memory management
demo_memory() {
    print_step "Demonstrating memory management..."
    
    # Allocate memory
    print_status "Allocating memory..."
    curl -s -X POST http://localhost:8080/api/v1/memory/alloc \
        -H "Content-Type: application/json" \
        -d '{"size": 4096, "process_id": 1}' > /dev/null
    
    curl -s -X POST http://localhost:8080/api/v1/memory/alloc \
        -H "Content-Type: application/json" \
        -d '{"size": 8192, "process_id": 2}' > /dev/null
    
    # Get memory statistics
    print_status "Getting memory statistics..."
    curl -s http://localhost:8080/api/v1/memory/stats | jq '.'
    
    print_status "Memory management demo completed!"
}

# Demo file system
demo_filesystem() {
    print_step "Demonstrating file system operations..."
    
    # Create files
    print_status "Creating files..."
    curl -s -X POST http://localhost:8080/api/v1/file/create \
        -H "Content-Type: application/json" \
        -d '{"path": "/home/user/demo.txt", "data": "Hello, AtomOS!", "process_id": 1}' > /dev/null
    
    curl -s -X POST http://localhost:8080/api/v1/file/create \
        -H "Content-Type: application/json" \
        -d '{"path": "/home/user/config.json", "data": "{\"theme\": \"dark\"}", "process_id": 2}' > /dev/null
    
    # Read files
    print_status "Reading files..."
    curl -s http://localhost:8080/api/v1/file/home/user/demo.txt | jq -r '.'
    
    # List files
    print_status "Listing files..."
    curl -s "http://localhost:8080/api/v1/files?directory_path=/home/user" | jq '.'
    
    print_status "File system demo completed!"
}

# Demo network operations
demo_network() {
    print_step "Demonstrating network operations..."
    
    # Create sockets
    print_status "Creating network sockets..."
    curl -s -X POST http://localhost:8080/api/v1/network/socket \
        -H "Content-Type: application/json" \
        -d '{"type": "TCP", "process_id": 1}' > /dev/null
    
    # Bind socket
    print_status "Binding socket..."
    curl -s -X POST http://localhost:8080/api/v1/network/bind \
        -H "Content-Type: application/json" \
        -d '{"socket_id": 1, "address": {"ip": "127.0.0.1", "port": 8080}}' > /dev/null
    
    # List sockets
    print_status "Listing sockets..."
    curl -s http://localhost:8080/api/v1/network/sockets | jq '.'
    
    print_status "Network operations demo completed!"
}

# Demo logging
demo_logging() {
    print_step "Demonstrating logging and monitoring..."
    
    # Get logs
    print_status "Getting system logs..."
    curl -s "http://localhost:8080/api/v1/logs?limit=5" | jq '.'
    
    # Check metrics
    print_status "Checking service metrics..."
    curl -s http://localhost:8080/metrics | head -20
    
    print_status "Logging and monitoring demo completed!"
}

# Show monitoring URLs
show_monitoring() {
    print_step "Monitoring and Observability"
    
    echo -e "${BLUE}Access the following URLs:${NC}"
    echo "  📊 Grafana Dashboard: http://localhost:3000 (admin/admin)"
    echo "  📈 Prometheus Metrics: http://localhost:9090"
    echo "  🔧 API Gateway: http://localhost:8080"
    echo "  📋 Service Metrics:"
    echo "    - Memory Manager: http://localhost:8080/metrics"
    echo "    - Process Manager: http://localhost:8081/metrics"
    echo "    - I/O Manager: http://localhost:8082/metrics"
    echo "    - Network Manager: http://localhost:8083/metrics"
    echo "    - Logger: http://localhost:8084/metrics"
}

# Cleanup function
cleanup() {
    print_step "Cleaning up..."
    
    # Stop services
    docker-compose -f infra/docker-compose.yml down
    
    # Clean volumes
    docker-compose -f infra/docker-compose.yml down -v
    
    print_status "Cleanup completed!"
}

# Main demo function
run_demo() {
    print_step "Starting AtomOS Demo..."
    
    # Check prerequisites
    check_prerequisites
    
    # Build system
    build_system
    
    # Start system
    start_system
    
    # Run demos
    demo_boot
    demo_processes
    demo_memory
    demo_filesystem
    demo_network
    demo_logging
    
    # Show monitoring
    show_monitoring
    
    print_status "Demo completed successfully!"
    echo -e "${GREEN}🎉 AtomOS is running! Check the monitoring URLs above.${NC}"
    echo -e "${YELLOW}Press Ctrl+C to stop the demo and cleanup.${NC}"
    
    # Wait for user to stop
    trap cleanup EXIT
    while true; do
        sleep 1
    done
}

# Handle script arguments
case "${1:-demo}" in
    "demo")
        run_demo
        ;;
    "build")
        check_prerequisites
        build_system
        ;;
    "start")
        start_system
        ;;
    "stop")
        cleanup
        ;;
    "status")
        curl -s http://localhost:8080/api/v1/system/status | jq '.'
        ;;
    "help")
        echo "Usage: $0 [demo|build|start|stop|status|help]"
        echo "  demo   - Run the complete demo (default)"
        echo "  build  - Build the system only"
        echo "  start  - Start the system only"
        echo "  stop   - Stop the system"
        echo "  status - Check system status"
        echo "  help   - Show this help"
        ;;
    *)
        echo "Unknown command: $1"
        echo "Use '$0 help' for usage information"
        exit 1
        ;;
esac
