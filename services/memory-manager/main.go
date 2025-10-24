package main

import (
	"flag"
	"fmt"
	"log"
	"net"
	"net/http"
	"os"
	"os/signal"
	"syscall"

	"atomos/services/memory-manager/handler"
	"atomos/services/memory-manager/metrics"
	"atomos/services/memory-manager/service"
	"atomos/services/memory-manager/zmq_client"

	"github.com/prometheus/client_golang/prometheus/promhttp"
	"google.golang.org/grpc"
	"google.golang.org/grpc/reflection"
)

var (
	port        = flag.Int("port", 50051, "gRPC server port")
	metricsPort = flag.Int("metrics-port", 8080, "Metrics server port")
	coreAddress = flag.String("core-address", "core:5555", "Core ZeroMQ address")
	serviceName = "memory-manager"
)

func main() {
	flag.Parse()

	log.Printf("Starting %s service on port %d", serviceName, *port)

	// Initialize metrics
	metrics.Init()

	// Initialize service
	memService := service.NewMemoryService()

	// Initialize ZeroMQ client for core communication
	zmqClient, err := zmq_client.NewZMQClient(*coreAddress)
	if err != nil {
		log.Fatalf("Failed to create ZeroMQ client: %v", err)
	}
	defer zmqClient.Close()

	// Initialize handler
	h := handler.NewHandler(memService, zmqClient)

	// Start gRPC server
	lis, err := net.Listen("tcp", fmt.Sprintf(":%d", *port))
	if err != nil {
		log.Fatalf("Failed to listen: %v", err)
	}

	grpcServer := grpc.NewServer()
	handler.RegisterMemoryManagerServer(grpcServer, h)
	reflection.Register(grpcServer)

	// Start metrics server
	go func() {
		http.Handle("/metrics", promhttp.Handler())
		metricsAddr := fmt.Sprintf(":%d", *metricsPort)
		log.Printf("Starting metrics server on %s", metricsAddr)
		if err := http.ListenAndServe(metricsAddr, nil); err != nil {
			log.Fatalf("Failed to start metrics server: %v", err)
		}
	}()

	// Start ZeroMQ communication
	go func() {
		if err := zmqClient.Start(); err != nil {
			log.Fatalf("Failed to start ZeroMQ client: %v", err)
		}
	}()

	// Graceful shutdown
	c := make(chan os.Signal, 1)
	signal.Notify(c, os.Interrupt, syscall.SIGTERM)

	go func() {
		<-c
		log.Println("Shutting down gracefully...")
		grpcServer.GracefulStop()
		zmqClient.Close()
		os.Exit(0)
	}()

	log.Printf("Memory Manager service started successfully")
	log.Printf("gRPC server listening on port %d", *port)
	log.Printf("Metrics server listening on port %d", *metricsPort)

	// Start gRPC server
	if err := grpcServer.Serve(lis); err != nil {
		log.Fatalf("Failed to serve: %v", err)
	}
}
