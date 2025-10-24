.PHONY: all build proto core services docker up down test clean help

all: proto core services docker

help:
	@echo "AtomOS Microkernel Framework"
	@echo ""
	@echo "Available targets:"
	@echo "  all       - Build everything"
	@echo "  proto     - Generate gRPC code from .proto files"
	@echo "  core      - Build core microkernel (Assembly + C)"
	@echo "  services  - Build all Go microservices"
	@echo "  docker    - Build Docker images"
	@echo "  up        - Start the system with docker-compose"
	@echo "  down      - Stop the system"
	@echo "  test      - Run all tests"
	@echo "  clean     - Clean build artifacts"
	@echo ""

proto:
	@echo "Generating gRPC code..."
	protoc --go_out=. --go-grpc_out=. proto/*.proto

core:
	@echo "Building core microkernel..."
	cd core && cmake -B build && cmake --build build

services:
	@echo "Building Go services..."
	@for service in services/*/; do \
		echo "Building $$service..."; \
		cd $$service && go build -o bin/service . && cd ../..; \
	done
	@echo "Building gateway..."
	cd gateway && go build -o bin/gateway .
	@echo "Building CLI client..."
	cd client && go build -o bin/atomos-cli .

docker:
	@echo "Building Docker images..."
	docker-compose -f infra/docker-compose.yml build

up:
	@echo "Starting AtomOS system..."
	docker-compose -f infra/docker-compose.yml up -d
	@echo "System started! Access:"
	@echo "  CLI: ./client/bin/atomos-cli"
	@echo "  Grafana: http://localhost:3000"
	@echo "  Prometheus: http://localhost:9090"

down:
	@echo "Stopping AtomOS system..."
	docker-compose -f infra/docker-compose.yml down

test:
	@echo "Running core tests..."
	cd core && ctest --test-dir build
	@echo "Running service tests..."
	@for service in services/*/; do \
		echo "Testing $$service..."; \
		cd $$service && go test ./... && cd ../..; \
	done
	@echo "Running gateway tests..."
	cd gateway && go test ./...
	@echo "Running client tests..."
	cd client && go test ./...

clean:
	@echo "Cleaning build artifacts..."
	docker-compose -f infra/docker-compose.yml down -v
	rm -rf core/build
	rm -rf services/*/bin
	rm -rf gateway/bin
	rm -rf client/bin
	rm -rf proto/*.pb.go
