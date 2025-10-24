# AtomOS Microkernel Framework

A hybrid microkernel simulation environment that demonstrates modular low-level operations written in Assembly and C/C++, managed and orchestrated via Go-based microservices.

## Architecture

- **Core**: x86-64 Assembly + C for syscall interface, context switching, and IPC
- **Services**: Go microservices for memory, process, I/O, and network management  
- **Communication**: gRPC for service-to-service, ZeroMQ for high-performance core-to-service IPC
- **Deployment**: Docker Compose with isolated containers
- **Monitoring**: Prometheus + Grafana for metrics and observability

## Quick Start

```bash
# Build and start the system
make up

# Access the CLI
./client/bin/atomos-cli

# View monitoring dashboard
open http://localhost:3000  # Grafana
open http://localhost:9090  # Prometheus
```

## Project Structure

```
AtomOS/
├── core/                  # Assembly + C microkernel
├── services/              # Go microservices
├── gateway/               # API Gateway
├── client/                # CLI tool
├── infra/                 # Docker & orchestration
├── proto/                 # gRPC protocol definitions
├── docs/                  # Documentation
└── Makefile
```

## Safety Guarantees

- All Assembly and C code runs in Docker containers without privileged access
- No direct hardware I/O instructions
- Simulated memory using userspace allocations
- Virtual interrupt handling via signals
- Safe execution environment prevents system-level access

## Development

See `docs/development.md` for detailed build instructions and development guidelines.
