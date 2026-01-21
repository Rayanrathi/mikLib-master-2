#include "vex.h"

using namespace vex;
using namespace mik;

void default_constants(void) {
    chassis.set_control_constants(5, 10, 1.019, 5, 10, 1.019);

    // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
   chassis.set_turn_constants(12, .437, 0.0235, 5.086, 15);
   chassis.set_drive_constants(10, 1.4, 0.02, 8.2, 3);
    chassis.set_heading_constants(6, .4, 0, 1, 0);
    chassis.set_swing_constants(12, .437, .0295, 3.486, 15);

    // Each exit condition set is in the form of (settle_error, settle_time, timeout).
    chassis.set_turn_exit_conditions(1.5, 75, 2000);
    chassis.set_drive_exit_conditions(1, 75, 3000);
    chassis.set_swing_exit_conditions(1.25, 75, 3000);
}

void odom_constants(void) {
    default_constants();
    chassis.heading_max_voltage = 10;
    chassis.drive_max_voltage = 12;
    chassis.drive_settle_error = 8;
    chassis.boomerang_lead = .5;
    chassis.boomerang_setback = 0;    
}

std::string template_auto(bool calibrate, auto_variation var, bool get_name) {
    /* The first variation will be this auto */
    if (var == one) {}

    /* We declare and allow a second variation of this auto; 
    You may want this if you want a different movements in the same starting configuration */
    if (var == two) { return template_auto_other_variation(calibrate, get_name); }

    if (get_name) { /* Give a desciption of your auto */ return "template auto 1 (3 objs)"; }
    if (calibrate) {
        /* Initialize robots starting position "https://path.jerryio.com/" and/or add extra movements to line up robots 
        starting position **IF MOVING DURING CALIBRATION DO BEFORE FIELD CONTROLLER PLUG IN** */
        chassis.set_coordinates(55, 23.5, 90);
    
        /* Example of turning before auto is ran */
        chassis.turn_max_voltage = 6; 
        chassis.turn_to_angle(45);

        return "";
    }
    
    /* We now run the auto */ 
    chassis.drive_distance(10);
    chassis.drive_distance(-10);

    return "";
}
std::string template_auto_other_variation(bool calibrate, bool get_name) {
    if (get_name) { return "template auto 2 (4 objs)"; }
    
    // Mirror template_auto() from the x-axis
    chassis.mirror_all_auton_y_pos();
    
    if (calibrate) {
        // Coordinates will be set to (55, -23.5) as y_pos is mirrored
        template_auto(calibrate, one, get_name);
        return "";
    }
    
    // Run auto, make sure to pass in one as var.
    template_auto(calibrate, one, get_name);

    return "";
}


std::string blue_left_winpoint(bool calibrate, auto_variation var, bool get_name) {
    if (get_name) { return "blue left winpoint"; }
    if (calibrate) {
        chassis.set_coordinates(-50, 0, 90);

        return "";
        odom_constants();
          assembly.match_piston.close();

         chassis.turn_to_point(-45.087, -46.588);
        chassis.drive_to_point(-45.087, -46.588);
        chassis.turn_to_point(-62.641, -46.588);
         assembly.match_piston.open();
          assembly.intake_motor.spin(fwd, -12, volt);
         chassis.drive_distance(30, {.max_voltage = 12, .timeout = 2000});
         wait(.5, sec);
         chassis.turn_to_point(-25.581,-46.588 , {.angle_offset = 180})
         chassis.drive_to_point(-25.581,-46.588 );
          assembly.lift_arm_motor.spin(fwd, 12, volt);
          wait(.5, sec);
           assembly.lift_arm_motor.stop
          chassis.turn_to_point(-23.875, -26.839);
          chassis.drive_to_point(-23.875, -26.839, {.max_voltage = 6});
          wait(.5, sec);
          chassis.turn_to_point(-22.655, 20.949);
          chassis.drive_to_point(-22.655, 20.949, {.max_voltage = 6});
          wait(.5, sec);
          chassis.turn_to_point(-44.843, 45.33);
          chassis.drive_distance(-30, {.max_voltage = 12, .timeout = 2000});
         assembly.lift_arm_motor.spin(fwd, 12, volt);
         wait(.3, sec);
         chassis.drive_to_point(-44.843, 45.33);
         chassis.turn_to_point(-61.178, 45.33);
          chassis.drive_distance(30, {.max_voltage = 12, .timeout = 2000});
          chassis.turn_to_point(-29.726, 45.33, {.angle_offset = 180});
          chassis.drive_to_point(-29.726, 45.33);
           assembly.lift_arm_motor.spin(fwd, 12, volt);

         

        
        




    }

    return "";
}
std::string blue_left_sawp(bool calibrate, auto_variation var, bool get_name) { 
    if (get_name) { return "blue left sawp"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);

        return "";
    }

    return "";
}
std::string blue_left_elim(bool calibrate, auto_variation var, bool get_name) {   
    if (get_name) { return "blue left elim"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);

        return "";
    }

    return "";
}
std::string blue_right_winpoint(bool calibrate, auto_variation var, bool get_name) {
    if (get_name) { return "blue right winpoint"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);

        return "";
    }

    return "";
}
std::string blue_right_sawp(bool calibrate, auto_variation var, bool get_name) { 
    if (get_name) { return "blue right sawp"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);

        return "";
    }

    return "";
}
std::string blue_right_elim(bool calibrate, auto_variation var, bool get_name) {
    if (get_name) { return "blue right elim"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);

        return "";
    }

    return "";
}

std::string red_left_winpoint(bool calibrate, auto_variation var, bool get_name) { 
    if (get_name) { return "red left winpoint"; }
    if (calibrate) {
        chassis.set_coordinates(-50, 0, 90);

        return "";
    }
    odom_constants();



    assembly.match_piston.close();
    chassis.turn_to_point(-21.399, -20.318);
    


    assembly.intake_motor.spin(fwd, -12, volt);
    chassis.drive_to_point(-21.399, -20.318, {.max_voltage = 4});
   chassis.turn_to_point(-14.609, -10.504);
    assembly.intake_motor.stop();
    chassis.drive_distance(20, {.max_voltage = 4, .timeout = 585});
    wait(.5, sec);
    assembly.intake_motor.spin(fwd, 12, volt);

     
    wait(.5, sec);
    chassis.turn_to_point(-45.574,-48.051, {.angle_offset = -180});
    assembly.intake_motor.spin(fwd, -12, volt);
    
     assembly.match_piston.open();
    chassis.drive_to_point(-45.574,-48.051);
    chassis.turn_to_point(-58.984, -48.051);
   
   chassis.drive_distance(30, {.max_voltage = 12, .timeout = 2000});
 
     chassis.drive_to_point(-21.924, -48.051);
    assembly.intake_motor.spin(fwd, -12, volt);


    assembly.lift_arm_motor.spin(fwd, 12, volt);
 
  








    return "";
}
std::string red_left_sawp(bool calibrate, auto_variation var, bool get_name) { 
    if (get_name) { return "red left sawp"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);

        return "";
    }
 assembly.intake_motor.spin(fwd, -12, volt);
    wait(.5, sec);
    assembly.intake_motor.spin(fwd, -12, volt);
    chassis.drive_to_point(-45.574,-48.051);
    assembly.match_piston.open();
   chassis.drive_distance(30, {.max_voltage = 12, .timeout = 2000});
 
     chassis.drive_to_point(-21.924, -48.051);
    assembly.intake_motor.spin(fwd, -12, volt);


    assembly.lift_arm_motor.spin(fwd, 12, volt);
    wait(2, sec);
    
    return "";
}
std::string red_left_elim(bool calibrate, auto_variation var, bool get_name) { 
    if (get_name) { return "red left elim"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);
        
        return "";
    
    }
    
    return "";
}
std::string red_right_winpoint(bool calibrate, auto_variation var, bool get_name) { 
    if (get_name) { return "red right winpoint"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);
        
        return "";
    }

    return "";
}
std::string red_right_sawp(bool calibrate, auto_variation var, bool get_name) {
    if (get_name) { return "red right sawp"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);
        
        return "";
    }

    return "";
}
std::string red_right_elim(bool calibrate, auto_variation var, bool get_name) {   
    if (get_name) { return "red right elim"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);

        return "";
    }

    return "";
}

std::string skills(bool calibrate, auto_variation var, bool get_name) {
    if (get_name) { return "skills"; }
    if (calibrate) {
        chassis.set_coordinates(0, 0, 0);

        return "";
    }

    return "";
}