package handler

import (
	"context"
	"log"

	"atomos/proto/process"
	"atomos/services/process-manager/service"
	"atomos/services/process-manager/zmq_client"
)

// Handler implements the gRPC service
type Handler struct {
	process.UnimplementedProcessManagerServer
	service   *service.ProcessService
	zmqClient *zmq_client.ZMQClient
}

// NewHandler creates a new handler
func NewHandler(svc *service.ProcessService, zmqClient *zmq_client.ZMQClient) *Handler {
	return &Handler{
		service:   svc,
		zmqClient: zmqClient,
	}
}

// CreateProcess handles process creation requests
func (h *Handler) CreateProcess(ctx context.Context, req *process.CreateProcessRequest) (*process.CreateProcessResponse, error) {
	log.Printf("CreateProcess request: name=%s, priority=%d", req.Name, req.Priority)

	// Create process
	proc, err := h.service.CreateProcess(req.Name, req.Priority, req.ExecutablePath, req.Arguments)
	if err != nil {
		log.Printf("Failed to create process: %v", err)
		return &process.CreateProcessResponse{
			Status: &process.Status{
				Code:    process.StatusCode_STATUS_ERROR,
				Message: err.Error(),
			},
		}, nil
	}

	// Send message to core via ZeroMQ
	if err := h.zmqClient.SendMessage("process_create", map[string]interface{}{
		"pid":        proc.PID,
		"name":       proc.Name,
		"priority":   proc.Priority,
		"created_at": proc.CreatedAt.Unix(),
	}); err != nil {
		log.Printf("Failed to send message to core: %v", err)
	}

	// Convert to protobuf
	processInfo := &process.ProcessInfo{
		ProcessId: &process.ProcessID{Pid: proc.PID},
		Name:      proc.Name,
		State:     process.ProcessState(proc.State),
		Priority:  proc.Priority,
		CreatedAt: &process.Timestamp{
			Seconds: proc.CreatedAt.Unix(),
			Nanos:   int32(proc.CreatedAt.Nanosecond()),
		},
		LastRun: &process.Timestamp{
			Seconds: proc.LastRun.Unix(),
			Nanos:   int32(proc.LastRun.Nanosecond()),
		},
		MemoryUsage: proc.MemoryUsage,
	}

	return &process.CreateProcessResponse{
		Status: &process.Status{
			Code:    process.StatusCode_STATUS_SUCCESS,
			Message: "Process created successfully",
		},
		Process: processInfo,
	}, nil
}

// KillProcess handles process termination requests
func (h *Handler) KillProcess(ctx context.Context, req *process.KillProcessRequest) (*process.KillProcessResponse, error) {
	log.Printf("KillProcess request: pid=%d, signal=%d", req.ProcessId.Pid, req.Signal)

	// Kill process
	err := h.service.KillProcess(req.ProcessId.Pid, req.Signal)
	if err != nil {
		log.Printf("Failed to kill process: %v", err)
		return &process.KillProcessResponse{
			Status: &process.Status{
				Code:    process.StatusCode_STATUS_ERROR,
				Message: err.Error(),
			},
		}, nil
	}

	// Send message to core via ZeroMQ
	if err := h.zmqClient.SendMessage("process_kill", map[string]interface{}{
		"pid":    req.ProcessId.Pid,
		"signal": req.Signal,
	}); err != nil {
		log.Printf("Failed to send message to core: %v", err)
	}

	return &process.KillProcessResponse{
		Status: &process.Status{
			Code:    process.StatusCode_STATUS_SUCCESS,
			Message: "Process killed successfully",
		},
	}, nil
}

// ListProcesses handles process listing requests
func (h *Handler) ListProcesses(ctx context.Context, req *process.ListProcessesRequest) (*process.ListProcessesResponse, error) {
	log.Printf("ListProcesses request: filter_state=%d", req.FilterState)

	// Get processes
	processes := h.service.ListProcesses(int32(req.FilterState))

	// Convert to protobuf
	var processInfos []*process.ProcessInfo
	for _, proc := range processes {
		processInfo := &process.ProcessInfo{
			ProcessId: &process.ProcessID{Pid: proc.PID},
			Name:      proc.Name,
			State:     process.ProcessState(proc.State),
			Priority:  proc.Priority,
			CreatedAt: &process.Timestamp{
				Seconds: proc.CreatedAt.Unix(),
				Nanos:   int32(proc.CreatedAt.Nanosecond()),
			},
			LastRun: &process.Timestamp{
				Seconds: proc.LastRun.Unix(),
				Nanos:   int32(proc.LastRun.Nanosecond()),
			},
			MemoryUsage: proc.MemoryUsage,
		}
		processInfos = append(processInfos, processInfo)
	}

	return &process.ListProcessesResponse{
		Status: &process.Status{
			Code:    process.StatusCode_STATUS_SUCCESS,
			Message: "Processes listed successfully",
		},
		Processes: processInfos,
	}, nil
}

// GetProcessInfo handles process information requests
func (h *Handler) GetProcessInfo(ctx context.Context, req *process.GetProcessInfoRequest) (*process.GetProcessInfoResponse, error) {
	log.Printf("GetProcessInfo request: pid=%d", req.ProcessId.Pid)

	// Get process info
	proc, err := h.service.GetProcessInfo(req.ProcessId.Pid)
	if err != nil {
		log.Printf("Failed to get process info: %v", err)
		return &process.GetProcessInfoResponse{
			Status: &process.Status{
				Code:    process.StatusCode_STATUS_ERROR,
				Message: err.Error(),
			},
		}, nil
	}

	// Convert to protobuf
	processInfo := &process.ProcessInfo{
		ProcessId: &process.ProcessID{Pid: proc.PID},
		Name:      proc.Name,
		State:     process.ProcessState(proc.State),
		Priority:  proc.Priority,
		CreatedAt: &process.Timestamp{
			Seconds: proc.CreatedAt.Unix(),
			Nanos:   int32(proc.CreatedAt.Nanosecond()),
		},
		LastRun: &process.Timestamp{
			Seconds: proc.LastRun.Unix(),
			Nanos:   int32(proc.LastRun.Nanosecond()),
		},
		MemoryUsage: proc.MemoryUsage,
	}

	return &process.GetProcessInfoResponse{
		Status: &process.Status{
			Code:    process.StatusCode_STATUS_SUCCESS,
			Message: "Process info retrieved successfully",
		},
		Process: processInfo,
	}, nil
}
