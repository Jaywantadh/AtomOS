package metrics

import (
	"github.com/prometheus/client_golang/prometheus"
	"github.com/prometheus/client_golang/prometheus/promauto"
)

// Prometheus metrics for process manager
var (
	// Process lifecycle metrics
	ActiveProcesses = promauto.NewGauge(
		prometheus.GaugeOpts{
			Name: "atomos_process_active_total",
			Help: "Number of active processes",
		},
	)

	ProcessCreations = promauto.NewCounter(
		prometheus.CounterOpts{
			Name: "atomos_process_creations_total",
			Help: "Total number of process creations",
		},
	)

	ProcessTerminations = promauto.NewCounter(
		prometheus.CounterOpts{
			Name: "atomos_process_terminations_total",
			Help: "Total number of process terminations",
		},
	)

	ProcessSuspensions = promauto.NewCounter(
		prometheus.CounterOpts{
			Name: "atomos_process_suspensions_total",
			Help: "Total number of process suspensions",
		},
	)

	ProcessResumptions = promauto.NewCounter(
		prometheus.CounterOpts{
			Name: "atomos_process_resumptions_total",
			Help: "Total number of process resumptions",
		},
	)

	// Process performance metrics
	ProcessCreationTime = promauto.NewHistogram(
		prometheus.HistogramOpts{
			Name:    "atomos_process_creation_duration_seconds",
			Help:    "Process creation time in seconds",
			Buckets: prometheus.ExponentialBuckets(0.001, 2, 15),
		},
	)

	ContextSwitches = promauto.NewCounter(
		prometheus.CounterOpts{
			Name: "atomos_process_context_switches_total",
			Help: "Total number of context switches",
		},
	)

	// Process state metrics
	ProcessesByState = promauto.NewGaugeVec(
		prometheus.GaugeOpts{
			Name: "atomos_process_count_by_state",
			Help: "Number of processes by state",
		},
		[]string{"state"},
	)

	// Process priority metrics
	ProcessesByPriority = promauto.NewGaugeVec(
		prometheus.GaugeOpts{
			Name: "atomos_process_count_by_priority",
			Help: "Number of processes by priority",
		},
		[]string{"priority"},
	)

	// Process memory metrics
	ProcessMemoryUsage = promauto.NewGaugeVec(
		prometheus.GaugeOpts{
			Name: "atomos_process_memory_usage_bytes",
			Help: "Memory usage per process in bytes",
		},
		[]string{"process_id", "process_name"},
	)

	// Process service health
	ServiceHealth = promauto.NewGauge(
		prometheus.GaugeOpts{
			Name: "atomos_process_service_health",
			Help: "Process service health status (1 = healthy, 0 = unhealthy)",
		},
	)

	// ZeroMQ communication metrics
	ZMQMessagesSent = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_process_zmq_messages_sent_total",
			Help: "Total number of ZeroMQ messages sent to core",
		},
		[]string{"message_type"},
	)

	ZMQMessagesReceived = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_process_zmq_messages_received_total",
			Help: "Total number of ZeroMQ messages received from core",
		},
		[]string{"message_type"},
	)

	ZMQErrors = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_process_zmq_errors_total",
			Help: "Total number of ZeroMQ communication errors",
		},
		[]string{"error_type"},
	)

	// Process request metrics
	ProcessRequests = promauto.NewCounterVec(
		prometheus.CounterOpts{
			Name: "atomos_process_requests_total",
			Help: "Total number of process requests",
		},
		[]string{"operation", "status"},
	)

	ProcessRequestDuration = promauto.NewHistogramVec(
		prometheus.HistogramOpts{
			Name:    "atomos_process_request_duration_seconds",
			Help:    "Process request duration in seconds",
			Buckets: prometheus.ExponentialBuckets(0.001, 2, 15),
		},
		[]string{"operation"},
	)
)

// Init initializes the metrics
func Init() {
	// Set initial values
	ServiceHealth.Set(1)
}
