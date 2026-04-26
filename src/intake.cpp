#include "main.h"
#include "pros/abstract_motor.hpp"

//intake flags

std::atomic<bool> intakeRunning{false};
std::atomic<bool> intakeSpitRunning{false};
std::atomic<bool> intakeFlag{false};
std::atomic<bool> outtakeRunning{false};

//instantiation of intake and outtake dual motors
pros::Motor intake(11, pros::MotorGearset::green);
pros::Motor leftLever(-12,pros::MotorGearset::red);
pros::Motor rightLever(13, pros::MotorGearset::red);

void runIntake(){
    intake.move_voltage(12000);
}

void runIntakeSpit(){
    intake.move_voltage(-12000);
}

void runOuttake(){
   leftLever.move_absolute(135, 127);
   rightLever.move_absolute(135, 127);
   leftLever.move_absolute(0,127);
   rightLever.move_absolute(0, 127);
}

void stopIndexer(){
    intake.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    intake.move_voltage(0);
    
}

void intakeCallback(void* param){
    leftLever.set_zero_position(0);
   rightLever.set_zero_position(0);
    while (true){
        if (intakeFlag.load()){
            if ((intakeRunning.load() && intakeSpitRunning.load()) || (intakeRunning.load() && outtakeRunning.load()) || (intakeSpitRunning.load() && outtakeRunning.load())){
                stopIndexer();
            }
            else if (intakeRunning.load()){
                runIntake();
            }
            else if (intakeSpitRunning.load()){
                runIntakeSpit();
            }
            else if (outtakeRunning.load()){
                runOuttake();
            }
            else {
                stopIndexer();
            }
        }
        pros::delay(25);
    }
}