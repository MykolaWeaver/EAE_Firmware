#pragma once
#include <iostream>
#include <cstdint>
#include <vector>
#include <queue>

// --- 1. CANBUS Simulation ---
struct CanMsg {
    uint32_t id;
    double payload; // Simplified payload for demonstration
};

class CanBus {
private:
    std::queue<CanMsg> rx_queue;
public:
    void send(uint32_t id, double data) {
        std::cout << "[CAN TX] ID: 0x" << std::hex << id << std::dec << " Data: " << data << "\n";
    }
    
    void simulate_receive(uint32_t id, double data) {
        rx_queue.push({id, data});
    }

    bool receive(CanMsg& msg) {
        if (rx_queue.empty()) return false;
        msg = rx_queue.front();
        rx_queue.pop();
        return true;
    }
};

// --- 2. PID Controller ---
class PidController {
private:
    double kp, ki, kd;
    double prev_error = 0.0;
    double integral = 0.0;
public:
    PidController(double p, double i, double d) : kp(p), ki(i), kd(d) {}

    double calculate(double setpoint, double pv, double dt) {
        double error = setpoint - pv;
        integral += error * dt;
        double derivative = (error - prev_error) / dt;
        prev_error = error;
        return (kp * error) + (ki * integral) + (kd * derivative);
    }
    
    void reset() {
        prev_error = 0;
        integral = 0;
    }
};

// --- 3. State Machine ---
enum class SystemState { INIT, RUNNING, FAULT };

class StateMachine {
private:
    SystemState current_state = SystemState::INIT;
public:
    SystemState get_state() const { return current_state; }
    
    void transition(SystemState new_state) {
        current_state = new_state;
    }

    void handle_state(CanBus& can, PidController& pid, double setpoint) {
        CanMsg msg;
        switch (current_state) {
            case SystemState::INIT:
                std::cout << "State: INIT. Initializing systems...\n";
                pid.reset();
                transition(SystemState::RUNNING);
                break;

            case SystemState::RUNNING:
                // Process all incoming CAN messages
                while (can.receive(msg)) {
                    if (msg.id == 0x100) { // Let's say 0x100 is sensor feedback
                        double process_variable = msg.payload;
                        double control_signal = pid.calculate(setpoint, process_variable, 0.1); // dt = 0.1s
                        
                        // Send control signal over CAN
                        can.send(0x200, control_signal);
                    } else if (msg.id == 0x999) { // 0x999 is a simulated fault code
                        std::cout << "State: RUNNING. Fault received!\n";
                        transition(SystemState::FAULT);
                    }
                }
                break;

            case SystemState::FAULT:
                std::cout << "State: FAULT. Safing system.\n";
                can.send(0x200, 0.0); // Send 0 control effort
                break;
        }
    }
};