package service

import (
	"fmt"
	"sync"
	"time"

	"atomos/services/memory-manager/metrics"
)

// Memory page structure
type MemoryPage struct {
	Address     uint64
	Size        uint64
	Allocated   bool
	OwnerPID    uint64
	Permissions uint32
	CreatedAt   time.Time
}

// Memory service implementation
type MemoryService struct {
	pages      map[uint64]*MemoryPage
	nextAddr   uint64
	totalPages uint64
	pageSize   uint64
	mutex      sync.RWMutex
}

// NewMemoryService creates a new memory service
func NewMemoryService() *MemoryService {
	return &MemoryService{
		pages:      make(map[uint64]*MemoryPage),
		nextAddr:   0x1000, // Start at 4KB
		totalPages: 1024,   // 1024 pages
		pageSize:   4096,   // 4KB per page
	}
}

// AllocateMemory allocates memory for a process
func (s *MemoryService) AllocateMemory(size uint64, processID uint64) (uint64, error) {
	s.mutex.Lock()
	defer s.mutex.Unlock()

	// Calculate number of pages needed
	pagesNeeded := (size + s.pageSize - 1) / s.pageSize

	// Find contiguous free pages
	startPage := s.findContiguousPages(pagesNeeded)
	if startPage == 0 {
		return 0, fmt.Errorf("not enough memory available")
	}

	// Allocate pages
	for i := uint64(0); i < pagesNeeded; i++ {
		pageAddr := startPage + i*s.pageSize
		page := &MemoryPage{
			Address:     pageAddr,
			Size:        s.pageSize,
			Allocated:   true,
			OwnerPID:    processID,
			Permissions: 0x7, // Read, write, execute
			CreatedAt:   time.Now(),
		}
		s.pages[pageAddr] = page
	}

	// Update metrics
	metrics.AllocatedPages.Add(float64(pagesNeeded))
	metrics.AllocationRequests.Inc()

	return startPage, nil
}

// FreeMemory frees memory allocated to a process
func (s *MemoryService) FreeMemory(address uint64, processID uint64) error {
	s.mutex.Lock()
	defer s.mutex.Unlock()

	// Find the page
	page, exists := s.pages[address]
	if !exists {
		return fmt.Errorf("memory not found at address 0x%x", address)
	}

	if !page.Allocated {
		return fmt.Errorf("memory at address 0x%x is not allocated", address)
	}

	if page.OwnerPID != processID {
		return fmt.Errorf("process %d does not own memory at address 0x%x", processID, address)
	}

	// Free the page
	page.Allocated = false
	page.OwnerPID = 0

	// Update metrics
	metrics.FreePages.Inc()

	return nil
}

// GetMemoryStats returns memory statistics
func (s *MemoryService) GetMemoryStats() (uint64, uint64, uint64, uint64) {
	s.mutex.RLock()
	defer s.mutex.RUnlock()

	allocatedPages := uint64(0)
	allocatedBytes := uint64(0)

	for _, page := range s.pages {
		if page.Allocated {
			allocatedPages++
			allocatedBytes += page.Size
		}
	}

	freePages := s.totalPages - allocatedPages
	freeBytes := freePages * s.pageSize
	totalBytes := s.totalPages * s.pageSize

	return s.totalPages, allocatedPages, freePages, totalBytes
}

// findContiguousPages finds contiguous free pages
func (s *MemoryService) findContiguousPages(pagesNeeded uint64) uint64 {
	// Simple first-fit algorithm
	for addr := s.nextAddr; addr < s.nextAddr+s.totalPages*s.pageSize; addr += s.pageSize {
		if s.isContiguousFree(addr, pagesNeeded) {
			return addr
		}
	}

	// If not found from nextAddr, search from beginning
	for addr := uint64(0x1000); addr < s.nextAddr; addr += s.pageSize {
		if s.isContiguousFree(addr, pagesNeeded) {
			return addr
		}
	}

	return 0
}

// isContiguousFree checks if a range of pages is free
func (s *MemoryService) isContiguousFree(startAddr uint64, pagesNeeded uint64) bool {
	for i := uint64(0); i < pagesNeeded; i++ {
		addr := startAddr + i*s.pageSize
		if page, exists := s.pages[addr]; exists && page.Allocated {
			return false
		}
	}
	return true
}

// GetPageInfo returns information about a specific page
func (s *MemoryService) GetPageInfo(address uint64) (*MemoryPage, error) {
	s.mutex.RLock()
	defer s.mutex.RUnlock()

	page, exists := s.pages[address]
	if !exists {
		return nil, fmt.Errorf("page not found at address 0x%x", address)
	}

	return page, nil
}

// GetProcessMemory returns all memory allocated to a process
func (s *MemoryService) GetProcessMemory(processID uint64) []*MemoryPage {
	s.mutex.RLock()
	defer s.mutex.RUnlock()

	var processPages []*MemoryPage
	for _, page := range s.pages {
		if page.Allocated && page.OwnerPID == processID {
			processPages = append(processPages, page)
		}
	}

	return processPages
}

// DefragmentMemory defragments memory (simplified implementation)
func (s *MemoryService) DefragmentMemory() error {
	s.mutex.Lock()
	defer s.mutex.Unlock()

	// Simple defragmentation: move allocated pages to the beginning
	var allocatedPages []*MemoryPage
	var freePages []*MemoryPage

	// Separate allocated and free pages
	for _, page := range s.pages {
		if page.Allocated {
			allocatedPages = append(allocatedPages, page)
		} else {
			freePages = append(freePages, page)
		}
	}

	// Move allocated pages to the beginning
	newAddr := uint64(0x1000)
	for _, page := range allocatedPages {
		page.Address = newAddr
		newAddr += s.pageSize
	}

	// Move free pages to the end
	for _, page := range freePages {
		page.Address = newAddr
		newAddr += s.pageSize
	}

	// Update nextAddr
	s.nextAddr = newAddr

	return nil
}

// GetMemoryUsage returns memory usage statistics
func (s *MemoryService) GetMemoryUsage() map[string]interface{} {
	s.mutex.RLock()
	defer s.mutex.RUnlock()

	totalPages, allocatedPages, freePages, totalBytes := s.GetMemoryStats()
	allocatedBytes := allocatedPages * s.pageSize
	freeBytes := freePages * s.pageSize

	return map[string]interface{}{
		"total_pages":     totalPages,
		"allocated_pages": allocatedPages,
		"free_pages":      freePages,
		"total_bytes":     totalBytes,
		"allocated_bytes": allocatedBytes,
		"free_bytes":      freeBytes,
		"page_size":       s.pageSize,
		"utilization":     float64(allocatedPages) / float64(totalPages),
	}
}
