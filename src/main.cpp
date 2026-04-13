#include "controller.hpp"
#include <string>
#include <cstdlib>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <setpoint>\n";
        return 1;
    }

    double setpoint = std::stod(argv[1]);
    std::cout << "Starting Controller with Setpoint: " << setpoint << "\n";

    CanBus can;
    PidController pid(1.5, 0.1, 0.05); // Arbitrary tuning
    StateMachine fsm;

    // Simulate 5 cycles
    for (int i = 0; i < 5; ++i) {
        // Inject fake sensor data to simulate CAN traffic arriving
        can.simulate_receive(0x100, 20.0 + (i * 2.5)); // Process variable rising
        
        // Trigger a fault on the 4th cycle
        if (i == 3) can.simulate_receive(0x999, 1.0); 

        fsm.handle_state(can, pid, setpoint);
    }

    return 0;
}