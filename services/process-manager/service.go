package service

import (
	"fmt"
	"sync"
	"time"

	"atomos/services/process-manager/metrics"
)

// Process states
const (
	ProcessStateUnknown    = 0
	ProcessStateRunning    = 1
	ProcessStateBlocked    = 2
	ProcessStateTerminated = 3
	ProcessStateSuspended  = 4
)

// Process represents a process in the system
type Process struct {
	PID         uint64
	Name        string
	State       int32
	Priority    uint64
	CreatedAt   time.Time
	LastRun     time.Time
	MemoryUsage uint64
	ParentPID   uint64
	Children    []uint64
}

// ProcessService manages processes
type ProcessService struct {
	processes   map[uint64]*Process
	nextPID     uint64
	activeCount uint64
	mutex       sync.RWMutex
}

// NewProcessService creates a new process service
func NewProcessService() *ProcessService {
	return &ProcessService{
		processes:   make(map[uint64]*Process),
		nextPID:     1,
		activeCount: 0,
	}
}

// CreateProcess creates a new process
func (s *ProcessService) CreateProcess(name string, priority uint64, executablePath string, args []string) (*Process, error) {
	s.mutex.Lock()
	defer s.mutex.Unlock()

	// Create new process
	process := &Process{
		PID:         s.nextPID,
		Name:        name,
		State:       ProcessStateRunning,
		Priority:    priority,
		CreatedAt:   time.Now(),
		LastRun:     time.Now(),
		MemoryUsage: 0,
		ParentPID:   0, // Will be set by caller if needed
		Children:    make([]uint64, 0),
	}

	s.processes[s.nextPID] = process
	s.nextPID++
	s.activeCount++

	// Update metrics
	metrics.ActiveProcesses.Inc()
	metrics.ProcessCreationTime.Observe(float64(time.Since(process.CreatedAt).Nanoseconds()) / 1e9)

	return process, nil
}

// KillProcess terminates a process
func (s *ProcessService) KillProcess(pid uint64, signal int32) error {
	s.mutex.Lock()
	defer s.mutex.Unlock()

	process, exists := s.processes[pid]
	if !exists {
		return fmt.Errorf("process %d not found", pid)
	}

	if process.State == ProcessStateTerminated {
		return fmt.Errorf("process %d is already terminated", pid)
	}

	// Terminate the process
	process.State = ProcessStateTerminated
	s.activeCount--

	// Kill all children
	for _, childPID := range process.Children {
		if child, exists := s.processes[childPID]; exists {
			child.State = ProcessStateTerminated
		}
	}

	// Update metrics
	metrics.ActiveProcesses.Dec()
	metrics.ProcessTerminations.Inc()

	return nil
}

// ListProcesses returns a list of processes
func (s *ProcessService) ListProcesses(filterState int32) []*Process {
	s.mutex.RLock()
	defer s.mutex.RUnlock()

	var processes []*Process
	for _, process := range s.processes {
		if filterState == 0 || process.State == filterState {
			processes = append(processes, process)
		}
	}

	return processes
}

// GetProcessInfo returns information about a specific process
func (s *ProcessService) GetProcessInfo(pid uint64) (*Process, error) {
	s.mutex.RLock()
	defer s.mutex.RUnlock()

	process, exists := s.processes[pid]
	if !exists {
		return nil, fmt.Errorf("process %d not found", pid)
	}

	return process, nil
}

// SuspendProcess suspends a process
func (s *ProcessService) SuspendProcess(pid uint64) error {
	s.mutex.Lock()
	defer s.mutex.Unlock()

	process, exists := s.processes[pid]
	if !exists {
		return fmt.Errorf("process %d not found", pid)
	}

	if process.State != ProcessStateRunning {
		return fmt.Errorf("process %d is not running", pid)
	}

	process.State = ProcessStateSuspended
	process.LastRun = time.Now()

	// Update metrics
	metrics.ProcessSuspensions.Inc()

	return nil
}

// ResumeProcess resumes a suspended process
func (s *ProcessService) ResumeProcess(pid uint64) error {
	s.mutex.Lock()
	defer s.mutex.Unlock()

	process, exists := s.processes[pid]
	if !exists {
		return fmt.Errorf("process %d not found", pid)
	}

	if process.State != ProcessStateSuspended {
		return fmt.Errorf("process %d is not suspended", pid)
	}

	process.State = ProcessStateRunning
	process.LastRun = time.Now()

	// Update metrics
	metrics.ProcessResumptions.Inc()

	return nil
}

// UpdateProcessMemory updates memory usage for a process
func (s *ProcessService) UpdateProcessMemory(pid uint64, memoryUsage uint64) error {
	s.mutex.Lock()
	defer s.mutex.Unlock()

	process, exists := s.processes[pid]
	if !exists {
		return fmt.Errorf("process %d not found", pid)
	}

	process.MemoryUsage = memoryUsage
	process.LastRun = time.Now()

	return nil
}

// GetProcessStats returns process statistics
func (s *ProcessService) GetProcessStats() map[string]interface{} {
	s.mutex.RLock()
	defer s.mutex.RUnlock()

	stats := map[string]interface{}{
		"total_processes":  len(s.processes),
		"active_processes": s.activeCount,
		"next_pid":         s.nextPID,
	}

	// Count processes by state
	stateCounts := make(map[int32]int)
	for _, process := range s.processes {
		stateCounts[process.State]++
	}

	stats["state_counts"] = stateCounts

	return stats
}

// GetProcessesByState returns processes filtered by state
func (s *ProcessService) GetProcessesByState(state int32) []*Process {
	s.mutex.RLock()
	defer s.mutex.RUnlock()

	var processes []*Process
	for _, process := range s.processes {
		if process.State == state {
			processes = append(processes, process)
		}
	}

	return processes
}

// GetProcessesByParent returns child processes of a parent
func (s *ProcessService) GetProcessesByParent(parentPID uint64) []*Process {
	s.mutex.RLock()
	defer s.mutex.RUnlock()

	var processes []*Process
	for _, process := range s.processes {
		if process.ParentPID == parentPID {
			processes = append(processes, process)
		}
	}

	return processes
}

// CleanupTerminatedProcesses removes terminated processes from memory
func (s *ProcessService) CleanupTerminatedProcesses() int {
	s.mutex.Lock()
	defer s.mutex.Unlock()

	cleaned := 0
	for pid, process := range s.processes {
		if process.State == ProcessStateTerminated {
			delete(s.processes, pid)
			cleaned++
		}
	}

	return cleaned
}
