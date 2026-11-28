#include "zamp/consts.hpp"
#include "zamp/robot.hpp"
#include "zamp/virtualController.hpp"
#include "ztransistor/consts.hpp"
#include "ztransistor/main.hpp"
#include <cmath>
namespace amp {
	class moveToPose : public amp::command {
	public:
		moveToPose(amp::pose pose,
		           amp::robot& robot,
		           std::pair<double, double> threshold,
		           amp::motionSettings settings = { 12700, 300, 12000 })
		    : pose(pose)
		    , robot(robot)
		    , settings(settings) {}
		bool run() {
			robot.moveToPose(pose, { .maxVolt = settings.maxVolt });
			if (std::hypot(std::abs(pose.x - robot.getPose().x),
			               std::abs(pose.y - robot.getPose().y)) <
			    threshold.first)
				return true;
			return false;
		}

	private:
		amp::pose pose;
		amp::robot& robot;
		std::pair<double, double> threshold;
		amp::motionSettings settings;
	};
	class setState : public amp::command {
	public:
		setState(std::string state, std::string mech, amp::robot& robot)
		    : robot(robot)
		    , state(state)
		    , mech(mech) {}
		bool run() {
			robot.setState(mech, state);

			return true;
		}

	private:
		amp::robot& robot;
		std::string state;
		std::string mech;
	};
	class runObjects : public amp::command {
	public:
		runObjects(amp::robot& robot)
		    : robot(robot) {}
		bool run() {
			robot.updateMechs();
			return true;
		}

	private:
		amp::robot& robot;
	};

	class tankDrive : public amp::command {
	public:
		tankDrive(amp::virtualController& control, amp::robot& robot)
		    : robot(robot)
		    , control(control) {}

		bool run() {
			robot.tank_drive(
			    control.get_joystick(pros::E_CONTROLLER_ANALOG_LEFT_Y),
			    control.get_joystick(pros::E_CONTROLLER_ANALOG_RIGHT_Y));

			return true;
		}

	private:
		amp::robot& robot;
		amp::virtualController& control;
	};
	class updateBot : public amp::command {
	public:
		updateBot(amp::robot& robot)
		    : robot(robot) {}

		bool run() {
			robot.updateBot();
			return true;
		}

	private:
		amp::robot& robot;
	};
}