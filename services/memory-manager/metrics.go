package metrics

import (
	"github.com/prometheus/client_golang/prometheus"
	"github.com/prometheus/client_golang/prometheus/promauto"
)

// Prometheus metrics for memory manager
var (
	// Memory allocation metrics
	AllocatedPages = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_memory_allocated_pages_total",
			Help: "Total number of memory pages allocated",
		},
		[]string{"process_id"},
	)

	FreePages = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_memory_free_pages_total",
			Help: "Total number of memory pages freed",
		},
		[]string{"process_id"},
	)

	// Memory allocation request metrics
	AllocationRequests = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_memory_allocation_requests_total",
			Help: "Total number of memory allocation requests",
		},
		[]string{"status"},
	)

	AllocationErrors = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_memory_allocation_errors_total",
			Help: "Total number of memory allocation errors",
		},
		[]string{"error_type"},
	)

	// Memory usage metrics
	MemoryUsage = promauto.NewGaugeVec(
		prometheus.GaugeOpts{
			Name: "atomos_memory_usage_bytes",
			Help: "Current memory usage in bytes",
		},
		[]string{"type"},
	)

	MemoryPages = promauto.NewGaugeVec(
		prometheus.GaugeOpts{
			Name: "atomos_memory_pages_count",
			Help: "Current number of memory pages",
		},
		[]string{"status"},
	)

	// Memory fragmentation metrics
	MemoryFragmentation = promauto.NewGauge(
		prometheus.GaugeOpts{
			Name: "atomos_memory_fragmentation_ratio",
			Help: "Memory fragmentation ratio (0.0 to 1.0)",
		},
	)

	// Memory allocation latency
	AllocationLatency = promauto.NewHistogramVec(
		prometheus.HistogramOpts{
			Name:    "atomos_memory_allocation_duration_seconds",
			Help:    "Memory allocation latency in seconds",
			Buckets: prometheus.ExponentialBuckets(0.001, 2, 15),
		},
		[]string{"size_range"},
	)

	// Memory service health
	ServiceHealth = promauto.NewGauge(
		prometheus.GaugeOpts{
			Name: "atomos_memory_service_health",
			Help: "Memory service health status (1 = healthy, 0 = unhealthy)",
		},
	)

	// ZeroMQ communication metrics
	ZMQMessagesSent = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_memory_zmq_messages_sent_total",
			Help: "Total number of ZeroMQ messages sent to core",
		},
		[]string{"message_type"},
	)

	ZMQMessagesReceived = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_memory_zmq_messages_received_total",
			Help: "Total number of ZeroMQ messages received from core",
		},
		[]string{"message_type"},
	)

	ZMQErrors = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_memory_zmq_errors_total",
			Help: "Total number of ZeroMQ communication errors",
		},
		[]string{"error_type"},
	)
)

// Init initializes the metrics
func Init() {
	// Set initial values
	ServiceHealth.Set(1)
	MemoryFragmentation.Set(0.0)
}
