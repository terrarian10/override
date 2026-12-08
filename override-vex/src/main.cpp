#include "main.h"
#include "pros/distance.hpp"
#include "pros/imu.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "pros/rtos.hpp"
#include "states/liftState.cpp"
#include "zamp/chassis.hpp"
#include "zamp/motor.hpp"
#include "zamp/object.hpp"
#include "zamp/odometry.hpp"
#include "zamp/robot.hpp"
#include "zamp/virtualController.hpp"
#include "ztransistor/conditionals.hpp"
#include "ztransistor/controller.hpp"
#include "ztransistor/main.hpp"
#include "ztransistor/robot.hpp"
#include "ztransistor/standard.hpp"
#include <unordered_map>
#include <vector>
using mmg = std::unordered_map<std::string, std::vector<amp::motor>>;
using mag = std::unordered_map<std::string, std::vector<amp::airCylinder>>;

// Odom/ChassisSensors
amp::odometryWheel vert(1, amp::WHEELS::IN_2_OMNI, 0);
amp::odometryWheel horiz(1, amp::WHEELS::IN_2_OMNI, 0);
pros::Imu imu(1);
amp::chassisSensors chassisSensors{ .vertical = vert,
                                    .horizontal = horiz,
                                    .imu = imu };
// DT
std::vector<amp::motor> leftDT({ -10, -9 });
std::vector<amp::motor> rightDT({ 20, 19 });

// Motion Controller
amp::motionController moveCtrl{};

// Mechanisms
std::unordered_map<std::string, amp::object> mechanisms;
amp::chassis dt(leftDT, rightDT, chassisSensors, moveCtrl);
amp::robot bot(dt, mechanisms);

// CommandHandler
amp::Scheduler opCommands;

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
mmg liftMotors{ { "lift",
                  std::vector<amp::motor>{
	                  amp::motor(3, pros::MotorGears::blue),
	                  amp::motor(-13, pros::MotorGears::blue),
	                  amp::motor(12, pros::MotorGears::rpm_200),
	                  amp::motor(-2, pros::MotorGears::green) } } };
mag liftAirs{};
pros::Distance clawDistance(8);
float height = 30;
void mechInitialize() {
	auto lift = mechanisms.try_emplace("lift", liftMotors, liftAirs);
	lift.first->second.addState<amp::liftState>("lift", height, clawDistance);
}
/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	pros::lcd::initialize();
	mechInitialize();
}

/**
 * Runs the user autonomous code. This function will be started in its own
 * task with the default priority and stack size whenever the robot is
 * enabled via the Field Management System or the VEX Competition Switch in
 * the autonomous mode. Alternatively, this function may be called in
 * initialize or opcontrol for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not
 * re-start it from where it left off.
 */
void autonomous() {}

/**
 * Runs the operator control code. This function will be started in its own
 * task with the default priority and stack size whenever the robot is
 * enabled via the Field Management System or the VEX Competition Switch in
 * the operator control mode.
 *
 * If no competition control is connected, this function will run
 * immediately following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart
 * the task, not resume it from where it left off.
 */
void opcontrol() {
	pros::Controller initialMaster(pros::E_CONTROLLER_MASTER);
	amp::virtualController master;
	opCommands.enqueue<amp::initController>(master);
	opCommands.enqueue<amp::setState>("lift", "lift", bot);
	opCommands.enqueue<amp::group_repeat_cmd>(
	    amp::updateController(master, initialMaster),
	    amp::tankDrive(master, bot),
	    amp::conditional_cmd(amp::conditionals::getNewPress(
	                             master, pros::E_CONTROLLER_DIGITAL_L1),
		                     amp::standard::setV<float, float>(
	                             height, []() { return height + 10.0f; })),
	    amp::conditional_cmd(amp::conditionals::getNewPress(
	                             master, pros::E_CONTROLLER_DIGITAL_L2),
		                     amp::standard::setV<float, float>(
	                             height, []() { return height - 10.0f; })),
	    amp::runObjects(bot),
	    amp::updateBot(bot));
	while (true) {
		opCommands.tick();
		pros::delay(20);
	}
}