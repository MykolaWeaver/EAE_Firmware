#include <gtest/gtest.h>
#include "controller.hpp"

TEST(PidTest, CalculateOutput) {
    PidController pid(1.0, 0.0, 0.0); // P-only controller
    double output = pid.calculate(50.0, 40.0, 0.1);
    EXPECT_DOUBLE_EQ(output, 10.0); // Error is 10, Kp is 1, so output is 10
}

TEST(StateMachineTest, Initialization) {
    StateMachine fsm;
    EXPECT_EQ(fsm.get_state(), SystemState::INIT);
}

TEST(StateMachineTest, TransitionToFault) {
    StateMachine fsm;
    CanBus can;
    PidController pid(1.0, 0.0, 0.0);
    
    fsm.transition(SystemState::RUNNING);
    
    // Inject fault message
    can.simulate_receive(0x999, 1.0);
    fsm.handle_state(can, pid, 50.0);
    
    EXPECT_EQ(fsm.get_state(), SystemState::FAULT);
}