
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "zamp/virtualController.hpp"
#include "ztransistor/consts.hpp"
#include "ztransistor/main.hpp"
// #include "consts.hpp"
// #include "pros/misc.h"
// #include "pros/misc.hpp"
// #include "virtualController.hpp"
namespace amp {

	class initController : public command {
	public:
		explicit initController(virtualController& vc)
		    : vc(vc) {};
		bool run() override {
			for (auto& i : digital_buttons) {
				vc.set_button(i, false);
			}
			return true;
		}

	private:
		virtualController& vc;
	};

	class updateController : public command {
	public:
		explicit updateController(virtualController& vc,
		                          pros::Controller& controller)
		    : vc(vc)
		    , controller(controller) {}

		bool run() override {
			vc.clearNewPress();
			//  digital buttons
			for (auto& i : digital_buttons) {
				if (!vc.get_button(i) && controller.get_digital(i)) {
					vc.addNewPress(i);
				}
				// std::cout << controller.get_digital_new_press(i);
				vc.set_button(i, controller.get_digital(i));
			}

			// joysticks
			vc.set_joystick(
			    pros::E_CONTROLLER_ANALOG_LEFT_Y,
			    controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y) /
			        127.0f);
			vc.set_joystick(
			    pros::E_CONTROLLER_ANALOG_RIGHT_Y,
			    controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y) /
			        127.0f);
			vc.set_joystick(
			    pros::E_CONTROLLER_ANALOG_LEFT_X,
			    controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_X) /
			        127.0f);
			vc.set_joystick(
			    pros::E_CONTROLLER_ANALOG_RIGHT_X,
			    controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X) /
			        127.0f);
			return true;
		}

	private:
		virtualController& vc;
		pros::Controller& controller;
	};

	class setControllerButton : public command {
	public:
		explicit setControllerButton(virtualController& vc,
		                             pros::controller_digital_e_t item,
		                             bool value)
		    : vc(vc)
		    , item(item)
		    , value(value) {};
		bool run() override {

			vc.set_button(item, value);

			return true;
		}

	private:
		virtualController& vc;
		bool value;
		pros::controller_digital_e_t item;
	};
	class setControllerJoystick : public command {
	public:
		explicit setControllerJoystick(virtualController& vc,
		                               pros::controller_analog_e_t item,
		                               float value)
		    : vc(vc)
		    , item(item)
		    , value(value) {};
		bool run() override {

			vc.set_joystick(item, value);

			return true;
		}

	private:
		virtualController& vc;
		float value;
		pros::controller_analog_e_t item;
	};
}