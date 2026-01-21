#include "vex.h"

using namespace vex;

// Pass in the devices we want to use
Assembly::Assembly(
    mik::motor lift_arm_motor,
    mik::motor intake_motor, 
    vex::rotation lift_arm_encoder,
    mik::piston long_piston,
    mik::piston match_piston
) :
    // Assign the ports to the devices
    lift_arm_motor(lift_arm_motor),
    intake_motor(intake_motor),
    lift_arm_encoder(lift_arm_encoder),
    long_piston(long_piston),
    match_piston(match_piston) // Make sure when using a 3 wire device that isnt mik::piston you convert the port. `to_triport(PORT_A)`.
{};

// You want to call this function once in the user control function in main.
//void Assembly::init() {
    // Create the task to move the lift arm. We only want one task to be created
    //lift_task = vex::task([](){
        //assembly.move_lift_arm();
       // return 0;
    //});
    // To stop the task do `assembly.lift_task.stop();`
//} 

// You want to put this function inside the user control loop in main.
void Assembly::control() {
    lift_arm_control();
    intake_motors_control();
    long_piston_control();
    match_piston_control();
}



void Assembly::lift_arm_control() {
    if (Controller.ButtonR1.pressing()) {
        lift_arm_motor.spin(fwd, 12, volt);
    } else if (Controller.ButtonR2.pressing()) {
        lift_arm_motor.spin(fwd, -12, volt);
    } else {
        lift_arm_motor.stop();
    }
}
// Spins intake forward if L1 is being held, reverse if L2 is being held; stops otherwise
void Assembly::intake_motors_control() {
    if (Controller.ButtonL2.pressing()) {
        intake_motor.spin(fwd, 12, volt);
    } else if (Controller.ButtonL1.pressing()) {
        intake_motor.spin(fwd, -12, volt);
    } else {
        intake_motor.stop();
    }
}


// Extends or retracts piston when button A is pressed, can only extend or retract again until button A is released and pressed again
void Assembly::long_piston_control() {
    if (btnA_new_press(Controller.ButtonA.pressing())) {
        long_piston.toggle();
    }
}
void Assembly::match_piston_control() {
    if (btnB_new_press(Controller.ButtonB.pressing())) {
        match_piston.toggle();
    }

}

   