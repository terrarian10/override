#pragma once
#include "pros/misc.h"
#include <map>
#include <vector>
namespace amp {
	class virtualController {
	public:
		// virtualController();
		// Virtual controller shenanigans. Self explanitory
		std::map<pros::controller_digital_e_t, bool> buttons;
		std::map<pros::controller_analog_e_t, float> joysticks;
		std::vector<pros::controller_digital_e_t> newPress;
		void set_button(pros::controller_digital_e_t i, bool value) {
			buttons[i] = value;
		};
		void set_joystick(pros::controller_analog_e_t i, float value) {
			joysticks[i] = value;
		};
		bool get_button(pros::controller_digital_e_t i) const {
			auto it = buttons.find(i);
			return it != buttons.end() ? it->second : false;
		}
		float get_joystick(pros::controller_analog_e_t i) const {
			auto it = joysticks.find(i);
			return it != joysticks.end() ? it->second : 0;
		}

		// Artificially create new press
		void addNewPress(pros::controller_digital_e_t key) {
			newPress.emplace_back(key);
		}
		// Mess with newPress detection
		void clearNewPress() { newPress.clear(); }
		std::vector<pros::controller_digital_e_t> getNewPresses() {
			return newPress;
		}
		bool getNewPress(pros::controller_digital_e_t key) {
			return std::ranges::find(newPress, key) != newPress.end();
		}
	};

}