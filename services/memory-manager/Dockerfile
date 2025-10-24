# Multi-stage Dockerfile for Memory Manager service
FROM golang:1.22-alpine AS builder

# Install build dependencies
RUN apk add --no-cache git

# Set working directory
WORKDIR /build

# Copy go mod files
COPY services/memory-manager/go.mod services/memory-manager/go.sum ./

# Download dependencies
RUN go mod download

# Copy source code
COPY services/memory-manager/ ./

# Build the service
RUN CGO_ENABLED=0 GOOS=linux go build -a -installsuffix cgo -o memory-manager .

# Runtime stage
FROM alpine:latest

# Install runtime dependencies
RUN apk --no-cache add ca-certificates

# Create non-root user
RUN adduser -D -s /bin/sh memory-manager

# Set working directory
WORKDIR /app

# Copy binary from builder stage
COPY --from=builder /build/memory-manager .

# Change ownership
RUN chown memory-manager:memory-manager /app/memory-manager

# Switch to non-root user
USER memory-manager

# Expose ports
EXPOSE 50051 8080

# Health check
HEALTHCHECK --interval=30s --timeout=10s --start-period=5s --retries=3 \
    CMD wget --no-verbose --tries=1 --spider http://localhost:8080/metrics || exit 1

# Run the service
CMD ["./memory-manager"]
