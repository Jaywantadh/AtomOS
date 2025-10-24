package zmq_client

import (
	"encoding/json"
	"fmt"
	"log"
	"time"

	"github.com/pebbe/zmq4"
)

// ZMQClient handles ZeroMQ communication with the core
type ZMQClient struct {
	context   *zmq4.Context
	socket    *zmq4.Socket
	address   string
	connected bool
}

// NewZMQClient creates a new ZeroMQ client
func NewZMQClient(address string) (*ZMQClient, error) {
	context, err := zmq4.NewContext()
	if err != nil {
		return nil, fmt.Errorf("failed to create ZeroMQ context: %v", err)
	}

	socket, err := context.NewSocket(zmq4.REQ)
	if err != nil {
		return nil, fmt.Errorf("failed to create ZeroMQ socket: %v", err)
	}

	return &ZMQClient{
		context:   context,
		socket:    socket,
		address:   address,
		connected: false,
	}, nil
}

// Start starts the ZeroMQ client
func (c *ZMQClient) Start() error {
	if c.connected {
		return nil
	}

	// Connect to core
	if err := c.socket.Connect(c.address); err != nil {
		return fmt.Errorf("failed to connect to core: %v", err)
	}

	c.connected = true
	log.Printf("Connected to core at %s", c.address)

	// Start message processing loop
	go c.messageLoop()

	return nil
}

// Close closes the ZeroMQ client
func (c *ZMQClient) Close() error {
	if !c.connected {
		return nil
	}

	if err := c.socket.Close(); err != nil {
		log.Printf("Error closing ZeroMQ socket: %v", err)
	}

	if err := c.context.Term(); err != nil {
		log.Printf("Error terminating ZeroMQ context: %v", err)
	}

	c.connected = false
	log.Println("ZeroMQ client closed")

	return nil
}

// SendMessage sends a message to the core
func (c *ZMQClient) SendMessage(messageType string, data map[string]interface{}) error {
	if !c.connected {
		return fmt.Errorf("ZeroMQ client not connected")
	}

	// Create message
	message := map[string]interface{}{
		"type":      messageType,
		"timestamp": time.Now().Unix(),
		"data":      data,
	}

	// Serialize message
	messageBytes, err := json.Marshal(message)
	if err != nil {
		return fmt.Errorf("failed to serialize message: %v", err)
	}

	// Send message
	if _, err := c.socket.SendBytes(messageBytes, 0); err != nil {
		return fmt.Errorf("failed to send message: %v", err)
	}

	// Wait for response
	responseBytes, err := c.socket.RecvBytes(0)
	if err != nil {
		return fmt.Errorf("failed to receive response: %v", err)
	}

	// Parse response
	var response map[string]interface{}
	if err := json.Unmarshal(responseBytes, &response); err != nil {
		return fmt.Errorf("failed to parse response: %v", err)
	}

	// Check response status
	if status, ok := response["status"].(string); ok && status != "ok" {
		return fmt.Errorf("core returned error: %s", status)
	}

	log.Printf("Sent message to core: %s", messageType)
	return nil
}

// messageLoop processes messages from the core
func (c *ZMQClient) messageLoop() {
	log.Println("ZeroMQ message loop started")

	for c.connected {
		// Check for messages (non-blocking)
		messageBytes, err := c.socket.RecvBytes(zmq4.DONTWAIT)
		if err != nil {
			// No message available, continue
			time.Sleep(10 * time.Millisecond)
			continue
		}

		// Process message
		if err := c.processMessage(messageBytes); err != nil {
			log.Printf("Error processing message: %v", err)
		}
	}

	log.Println("ZeroMQ message loop stopped")
}

// processMessage processes a message from the core
func (c *ZMQClient) processMessage(messageBytes []byte) error {
	// Parse message
	var message map[string]interface{}
	if err := json.Unmarshal(messageBytes, &message); err != nil {
		return fmt.Errorf("failed to parse message: %v", err)
	}

	// Handle different message types
	messageType, ok := message["type"].(string)
	if !ok {
		return fmt.Errorf("invalid message type")
	}

	switch messageType {
	case "process_request":
		return c.handleProcessRequest(message)
	case "process_response":
		return c.handleProcessResponse(message)
	case "context_switch":
		return c.handleContextSwitch(message)
	case "system_event":
		return c.handleSystemEvent(message)
	default:
		log.Printf("Unknown message type: %s", messageType)
		return nil
	}
}

// handleProcessRequest handles process requests from the core
func (c *ZMQClient) handleProcessRequest(message map[string]interface{}) error {
	log.Printf("Received process request from core: %v", message)
	// Implementation would handle the request
	return nil
}

// handleProcessResponse handles process responses from the core
func (c *ZMQClient) handleProcessResponse(message map[string]interface{}) error {
	log.Printf("Received process response from core: %v", message)
	// Implementation would handle the response
	return nil
}

// handleContextSwitch handles context switch events from the core
func (c *ZMQClient) handleContextSwitch(message map[string]interface{}) error {
	log.Printf("Received context switch event from core: %v", message)
	// Implementation would handle the context switch
	return nil
}

// handleSystemEvent handles system events from the core
func (c *ZMQClient) handleSystemEvent(message map[string]interface{}) error {
	log.Printf("Received system event from core: %v", message)
	// Implementation would handle the event
	return nil
}
