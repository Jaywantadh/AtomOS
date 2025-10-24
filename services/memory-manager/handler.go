package handler

import (
	"context"
	"log"

	"atomos/proto/memory"
	"atomos/services/memory-manager/service"
	"atomos/services/memory-manager/zmq_client"
)

// Handler implements the gRPC service
type Handler struct {
	memory.UnimplementedMemoryManagerServer
	service   *service.MemoryService
	zmqClient *zmq_client.ZMQClient
}

// NewHandler creates a new handler
func NewHandler(svc *service.MemoryService, zmqClient *zmq_client.ZMQClient) *Handler {
	return &Handler{
		service:   svc,
		zmqClient: zmqClient,
	}
}

// AllocateMemory handles memory allocation requests
func (h *Handler) AllocateMemory(ctx context.Context, req *memory.AllocateMemoryRequest) (*memory.AllocateMemoryResponse, error) {
	log.Printf("AllocateMemory request: size=%d, process_id=%d", req.Size, req.ProcessId.Pid)

	// Allocate memory
	address, err := h.service.AllocateMemory(req.Size, req.ProcessId.Pid)
	if err != nil {
		log.Printf("Failed to allocate memory: %v", err)
		return &memory.AllocateMemoryResponse{
			Status: &memory.Status{
				Code:    memory.StatusCode_STATUS_ERROR,
				Message: err.Error(),
			},
		}, nil
	}

	// Send message to core via ZeroMQ
	if err := h.zmqClient.SendMessage("memory_alloc", map[string]interface{}{
		"address":    address,
		"size":       req.Size,
		"process_id": req.ProcessId.Pid,
	}); err != nil {
		log.Printf("Failed to send message to core: %v", err)
	}

	return &memory.AllocateMemoryResponse{
		Status: &memory.Status{
			Code:    memory.StatusCode_STATUS_SUCCESS,
			Message: "Memory allocated successfully",
		},
		Address: &memory.MemoryAddress{
			Address: address,
		},
		Size: req.Size,
	}, nil
}

// FreeMemory handles memory deallocation requests
func (h *Handler) FreeMemory(ctx context.Context, req *memory.FreeMemoryRequest) (*memory.FreeMemoryResponse, error) {
	log.Printf("FreeMemory request: address=0x%x, process_id=%d", req.Address.Address, req.ProcessId.Pid)

	// Free memory
	err := h.service.FreeMemory(req.Address.Address, req.ProcessId.Pid)
	if err != nil {
		log.Printf("Failed to free memory: %v", err)
		return &memory.FreeMemoryResponse{
			Status: &memory.Status{
				Code:    memory.StatusCode_STATUS_ERROR,
				Message: err.Error(),
			},
		}, nil
	}

	// Send message to core via ZeroMQ
	if err := h.zmqClient.SendMessage("memory_free", map[string]interface{}{
		"address":    req.Address.Address,
		"process_id": req.ProcessId.Pid,
	}); err != nil {
		log.Printf("Failed to send message to core: %v", err)
	}

	return &memory.FreeMemoryResponse{
		Status: &memory.Status{
			Code:    memory.StatusCode_STATUS_SUCCESS,
			Message: "Memory freed successfully",
		},
	}, nil
}

// GetMemoryStats handles memory statistics requests
func (h *Handler) GetMemoryStats(ctx context.Context, req *memory.GetMemoryStatsRequest) (*memory.GetMemoryStatsResponse, error) {
	log.Printf("GetMemoryStats request")

	// Get memory statistics
	totalPages, allocatedPages, freePages, totalBytes := h.service.GetMemoryStats()
	allocatedBytes := allocatedPages * 4096 // 4KB per page
	freeBytes := freePages * 4096

	stats := &memory.MemoryStats{
		TotalPages:     totalPages,
		AllocatedPages: allocatedPages,
		FreePages:      freePages,
		PageSize:       4096,
		TotalBytes:     totalBytes,
		AllocatedBytes: allocatedBytes,
		FreeBytes:      freeBytes,
	}

	return &memory.GetMemoryStatsResponse{
		Status: &memory.Status{
			Code:    memory.StatusCode_STATUS_SUCCESS,
			Message: "Memory statistics retrieved successfully",
		},
		Stats: stats,
	}, nil
}
