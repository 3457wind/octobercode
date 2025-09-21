#include "main.h"  // IWYU pragma: keep
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "autons.h"
#include <math.h> // IWYU pragma: keep
#include <stdbool.h> // IWYU pragma: keep
#include <stdio.h> // IWYU pragma: keep
#include <stdlib.h> // IWYU pragma: keep
#include <string.h> // IWYU pragma: keep
#include "pros/llemu.hpp" 
#include "pros/apix.h" // IWYU pragma: keep
#include "robodash/apix.h"
#include "pros/adi.hpp" 
pros::Controller master(pros::E_CONTROLLER_MASTER);
pros::MotorGroup left_motor_group({ -15, -13, -5}, pros::MotorGears::blue);
pros::MotorGroup right_motor_group({12,19,18}, pros::MotorGears::blue);
pros::MotorGroup highintake({21,-8}, pros::MotorGears::rpm_200);
pros::MotorGroup lowintake({9,-2}, pros::MotorGears::rpm_200);
pros::adi::Pneumatics loadmech('C',false);
pros::adi::Pneumatics colorsort('B',false);
pros::adi::Pneumatics jagdesh('A',false);
pros::Imu imu(16);
pros::Optical optical(10);
pros::Rotation horizontal_odom(7);
pros::Rotation vertical_odom(-17);
lemlib::TrackingWheel vertical_tracking_wheel(&vertical_odom,2,-2);
lemlib::TrackingWheel horizontal_tracking_wheel(&horizontal_odom,2,.75); 
lemlib::Drivetrain drivetrain
(
    &left_motor_group, 
    &right_motor_group,
    12, 
    lemlib::Omniwheel::NEW_325, 
    450, 
    2 
);
lemlib::OdomSensors sensors
(
    &vertical_tracking_wheel, // vertical tracking wheel 1, set to null
    nullptr, // vertical tracking wheel 2, set to nullptr as we are using IMEs
    &horizontal_tracking_wheel, // horizontal tracking wheel 1
    nullptr, // horizontal tracking wheel 2, set to nullptr as we don't have a second one
    &imu // inertial sensor
);

// lateral PID controller tune
lemlib::ControllerSettings lateral_controller
(
    10, // proportional gain (kP)
    0, // integral gain (kI)
    3, // derivative gain (kD)
    0, // anti windup
    0, // small error range, in inches
    0, // small error range timeout, in milliseconds
    0, // large error range, in inches
    0, // large error range timeout, in milliseconds
    0 // maximum acceleration (slew)
);

// angular PID controller tune
lemlib::ControllerSettings angular_controller//turning FINISHED
(
    4.3, // proportional gain (kP)
    0, // integral gain (kI)
    36, //derivative gain (kD) 
    0, // anti windup
    0, // small error range, in degrees
    0, // small error range timeout, in milliseconds
    0, // large error range, in degrees
    0, // large error range timeout, in milliseconds
    0 // maximum acceleration (slew)
);

// input curve for throttle input during driver control tune
lemlib::ExpoDriveCurve throttle_curve
(
    0, // joystick deadband out of 127
    0, // minimum output where drivetrain will move out of 127
    1 // expo curve gain
);
// input curve for steer input during driver control tune
lemlib::ExpoDriveCurve steer_curve
(
    0, // joystick deadband out of 127
    0, // minimum output where drivetrain will move out of 127
    1 // expo curve gain
);

// create the chassis
lemlib::Chassis chassis
(
    drivetrain,
    lateral_controller,
    angular_controller,
    sensors,
    &throttle_curve,
    &steer_curve
);
/*
rd::Selector selector
({
    {"Quals Red Negative", redNegQualsAuton},
    {"Quals Blue Negative", blueNegQualsAuton},
    {"Quals Red Positive", redPosQualsAuton},
	{"Quals Blue Positive", bluePosQualsAuton},
});
*/
bool seen = false;
void seeblue()
{
    while(1)
    {
        int hue = optical.get_hue();
        if(hue > 150  && hue < 220 && seen == false)
            { 
                seen = true;
            }
        else
        {
            pros::delay(5);
        }
    }
}
void seered()
{
    while(1)
    {
        int hue = optical.get_hue();
        if(hue < 10  && hue > 350  && seen == false)
            { 
                seen = true;
            }
        else
        {
            pros::delay(5);
        }
    }
}
void sortcolor()
{
    while(1)
    { 
    if(seen == true)
    {
        colorsort.extend();
        pros::delay(300);
        colorsort.retract();
        seen = false;
    }
    pros::delay(10);
    }
}
void autonseered()
{
    while(1)
    {
        int hue = optical.get_hue();
        if(hue < 10  && hue > 350)
        { 
            colorsort.retract();
        }
        else
        {
            pros::delay(5);
        }
    }
}
void autonseeblue()
{
    while(1)
    {
        int hue = optical.get_hue();
        if(hue > 150  && hue < 220)
        { 
            colorsort.retract();
        }
        else
        {
            pros::delay(5);
        }
    }
}
void printingtasks()
{
    while(true)
    {
        int hue = optical.get_hue();
        lemlib::Pose pose = chassis.getPose();
        master.print(0,0,"x:%d,y:%d,h:%d", (int)pose.x, (int)pose.y,(int)hue);
        pros::delay(10);
    }
}
void initialize() 
{
    chassis.calibrate();
    while (imu.is_calibrating()) pros::delay(10);
    pros::delay(250); 
    chassis.setPose(0,0,0);
    pros::delay(1000);
    optical.set_led_pwm(100);
    pros::Task print(printingtasks);
    pros::Task saw(seeblue);
    pros::Task sort(sortcolor);
    left_motor_group.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
    right_motor_group.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
}
void autonomous() 
{
    test();
}

void disabled() 
{}

void competition_initialize() 
{}

void opcontrol()
{
    colorsort.retract();
    while(true)
    {
        int leftY = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        chassis.arcade(leftY,rightX);
        if(master.get_digital(pros::E_CONTROLLER_DIGITAL_L2))
        {
            lowintake.move(-127);
        }
        else if(master.get_digital(pros::E_CONTROLLER_DIGITAL_L1))
        {
            lowintake.move(127);
        }
        else
        {
            lowintake.move(0);
        }
        if(master.get_digital(pros::E_CONTROLLER_DIGITAL_R1))
        {
            highintake.move(-127);
        }
        else if(master.get_digital(pros::E_CONTROLLER_DIGITAL_R2))
        {
            highintake.move(127);
        }
        else
        {
            highintake.move(0);
        }
        if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y))
        {
            loadmech.toggle();
        }
        if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A))
        {
            jagdesh.toggle();
        }          
    }
} 
